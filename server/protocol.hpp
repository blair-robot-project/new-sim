// Describes the server side of the protocol
#pragma once
#include <vector>
#include <map>
#include <string>
#include <cstdint>
#include <toml.hpp>

class Protocol {
public:
	// Configuration TOML
	toml::value config;
	// Inputs
	std::map<std::string, int> input_map;
	std::vector<std::string> input_paths;
	std::vector<double> input_values;
	// Outputs
	std::map<std::string, int> output_map;
	std::vector<std::string> output_paths;
	std::vector<double> output_values;
	/* Packets */
	// Deserialize the config file transmitted into a toml structure, returns an empty string if valid
	// Otherwise returns the error message
	std::string configuration(std::vector<uint8_t>& packet);
	// Serialize the Networktables paths of the inputs and outputs if error message is an empty string
	// Otherwise serializes the error message
	std::vector<uint8_t> networktables(std::string& error_message);
	// Deserialize big endian doubles
	void input(std::vector<uint8_t>& packet);
	// Serialize all output values as big endian
	std::vector<uint8_t> output();
	// Reset all inputs to zero when the robot disconnects
	void reset();
};
