// Robot connection and simulation

#include "robot.hpp"

#include <iostream>

inline void log(std::string message, std::string details = "") {
	std::cout << "[Robot] " << message << details << std::endl;
}

// Choose a prefix for the keys for this object
unsigned id = 0;
Robot::Robot() {
	// Sequential prefix
	prefix = std::to_string(++id) + "_";
	log("Prefix: ", prefix);
}

// Destructor
Robot::~Robot() {
}

// Manage the network connection
std::vector<uint8_t> Robot::network(std::vector<uint8_t>& packet) {
	// If configured, read the inputs and send the outputs
	if (configured) {
		protocol.input(packet);
		return protocol.output();
	}
	// Otherwise try to complete the configuration process
	else {
		std::string error_message = protocol.configuration(packet);
		// If successfully configured inputs and outputs, attempt to build physics body
		if (error_message.length() == 0) {
			log("I/O configured");
			error_message = build();
			if (error_message.length() == 0)
				log("Built physics model");
			else
				log("Failed to build physics model");
		}
		else
			log("I/O configuration failure");
		configured = error_message.length() == 0 ? true : false;
		return protocol.networktables(error_message);
	}
}

// Reset inputs to zero
void Robot::reset() {
	protocol.reset();
}

// Build MuJoCo physics body
std::string Robot::build() {
	log("Building physics model");
	// Free old specs
	if (spec != nullptr)
		mj_deleteSpec(spec);
	spec = nullptr;
	// Temporary Spec
	spec = mj_makeSpec();
	mjs_setString(spec->modelname, "tempspec");
	world = mjs_findBody(spec, "world");
	// Base robot body
	body = mjs_addBody(world, nullptr);
	mjs_setName(body->element, "robot");
	// Mark robot as built successfully
	built = true;
	return "";
}
