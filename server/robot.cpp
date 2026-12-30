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

	// Robot bumpers
	if (protocol.config.contains("bumper")) try {
		for (toml::value bumper : protocol.config.at("bumper").as_array()) {
			mjsGeom* geom = mjs_addGeom(body, nullptr);
			geom->type = mjGEOM_BOX;
			// Size
			std::vector<double> size = toml::get<std::vector<double>>(bumper.at("size"));
			geom->size[0] = size.at(0);
			geom->size[1] = size.at(1);
			geom->size[2] = size.at(2);
			// Position
			std::vector<double> pos = toml::get<std::vector<double>>(bumper.at("pos"));
			geom->pos[0] = pos.at(0);
			geom->pos[1] = pos.at(1);
			geom->pos[2] = pos.at(2);
			// Mass
			double mass = toml::get<double>(bumper.at("mass"));
			geom->mass = mass;
			// Done
			log("Added bumper with mass: ", std::to_string(mass));
		}
	} catch(toml::type_error& e) {
		log("Bumper type error: ", e.what());
		return "Bumper type error";
	} catch(std::range_error& e) {
		log("Bumper missing value: ", e.what());
		return "Bumper missing value";
	}

	// Mark robot as built successfully
	built = true;
	return "";
}
