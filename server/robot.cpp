// Robot connection and simulation

#include "robot.hpp"

#include <iostream>

inline void log(std::string message, std::string details = "") {
	std::cout << "[Robot] " << message << details << std::endl;
}

// Choose a prefix for the keys for this object
Robot::Robot() {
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
		configured = error_message.length() == 0 ? true : false;
		return protocol.networktables(error_message);
	}
}
