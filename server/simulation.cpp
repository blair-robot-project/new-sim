// Simulation implementation
#include "simulation.hpp"

#include <iostream>
#include <stdexcept>

void log(std::string message, std::string details = "") {
	std::cout << "[Simulation] " << message << details << std::endl;
}

// Start up the simulation
Simulation::Simulation() {
	// Setup MuJoCo
	log("Loading field.xml");
	char error_string[256];
	model = mj_loadXML("field.xml", nullptr, error_string, 256);
	if (model == nullptr)
		throw std::runtime_error(error_string);
	log("Making data");
	data = mj_makeData(model);
	// Start thread
	thread = std::thread([this](){
		log("Started simulation thread");
		// Thread loop
		while (running) {
			paused = pause_command;
			if (!paused) {
				// Update simulation
				mj_step(model, data);
				// log("Current time: ", std::to_string(data->time));
			}
		}
		paused = pause_command;
	});
}

// Shut down the thread
Simulation::~Simulation() {
	running = false;
	thread.join();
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
