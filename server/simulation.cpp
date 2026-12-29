// Simulation implementation
#include "simulation.hpp"

#include <iostream>
#include <stdexcept>

inline void log(std::string message, std::string details = "") {
	std::cout << "[Simulation] " << message << details << std::endl;
}

// Start up the simulation
Simulation::Simulation(std::vector<Robot*>& robot_list) : robots{robot_list} {
	// Setup MuJoCo
	log("Setting up VFS");
	mj_defaultVFS(&vfs);
	if (mj_addFileVFS(&vfs, "", "field.xml") != 0)
		throw std::runtime_error("Failed to add field.xml to VFS!");
	log("Parsing field");
	char error_string[256];
	spec = mj_parseXML("field.xml", &vfs, error_string, 256);
	if (spec == nullptr)
		throw std::runtime_error(error_string);
	log("Compiling field");
	model = mj_compile(spec, &vfs);
	log("Getting field data");
	data = mj_makeData(model);
	
	// Start thread
	running = true;
	pause_command = false;
	thread = std::thread([this](){
		log("Started simulation thread");
		// Thread loop
		while (running) {
			// Check pause flag and step
			if (!pause_command) {
				paused = false;
				// Update simulation
				mj_step(model, data);
			}
			else
				paused = true;
			// Attempt to add robots
			bool recompile_needed = false;
			for (Robot* robot : robots) {
				if (robot->built && !robot->added) {
					// Get frame ready
					mjsBody* world = mjs_findBody(spec, "world");
					mjsFrame* frame = mjs_addFrame(world, nullptr);
					// Attach robot body
					robot->sim_element = mjs_attach(
						frame->element,
						robot->body->element,
						robot->prefix.c_str(), "");
					robot->sim_body = mjs_asBody(robot->sim_element);
					// Mark as added
					robot->added = true;
					// Mark for recompilation
					recompile_needed = true;
				}
			}
			// Recompile
			if (recompile_needed)
				recompile();
			// Yield for a bit
			std::this_thread::yield();
		}
		log("Thread finished");
	});
}

// Shut down the thread
Simulation::~Simulation() {
	// Shutdown
	log("Shutting down thread");
	running = false;
	thread.join();
	// Free everything
	mj_deleteVFS(&vfs);
	mj_deleteSpec(spec);
	mj_deleteModel(model);
	mj_deleteData(data);
}

/* Thread control */

// Pause
void Simulation::pause() {
	// Send the command
	pause_command = true;
	// Wait for the response
	while (paused != true) {}
	log("Paused simulation");
}

// Resume
void Simulation::resume() {
	// Send the command
	pause_command = false;
	// Wait for the response
	while (paused != false) {}
	log("Resumed simulation");
}

// Recompile
void Simulation::recompile() {
	// Make sure the simulation is paused
	bool was_paused = paused;
	if (!paused && std::this_thread::get_id() != thread.get_id())
		pause();
	// Recompile
	log("Recompiling model");
	if (mj_recompile(spec, &vfs, model, data))
		log("Failed to recompile model!");
	else {
		log("Sucessfully recompiled");
		// Unpause if it wasn't paused before and it suceeded
		if (!was_paused)
			resume();
	}
}
