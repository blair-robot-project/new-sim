// Protocol implementation
#include "protocol.hpp"
#include <bytepack/bytepack.hpp>
#include <iostream>
#include <map>

// Parse robot configuration, return true if successful
bool Protocol::configuration(std::vector<uint8_t>& packet) {
	// Attempt to parse configuration and establish inputs and outputs
	try {
		config = toml::parse(packet, "Robot Configuration File");
		// Find all inputs
		std::map<std::string, std::string> inputs =
			toml::get<std::map<std::string, std::string>>(config.at("inputs"));
		// Reset inputs
		input_map.clear();
		input_paths.clear();
		input_values.clear();
		// Add inputs
		for (std::pair<std::string, std::string> input : inputs) {
			input_map[input.first] = input_paths.size();
			input_paths.push_back(input.first);
			input_values.push_back(0.0);
		}
		// Find all outputs
		std::map<std::string, std::string> outputs =
			toml::get<std::map<std::string, std::string>>(config.at("outputs"));
		// Reset outputs
		output_map.clear();
		output_paths.clear();
		output_values.clear();
		// Add outputs
		for (std::pair<std::string, std::string> output : outputs) {
			output_map[output.first] = output_paths.size();
			output_paths.push_back(output.first);
			output_values.push_back(0.0);
		}
		// Return true since it was successful
		return true;
	}
	catch (toml::syntax_error& e) {
		std::cerr << "Failed to parse robot configuration as TOML!\n"
		<< e.what() << std::endl;
	}
	catch (toml::type_error& e) {
		std::cerr << "Invalid robot configuration structure!\n"
		<< e.what() << std::endl;
	}
	catch (std::out_of_range& e) {
		std::cerr << "Robot configuraion missing required table!\n"
		<< e.what() << std::endl;
	}
	// Return false since there was a failure
	return false;
}

// Create packet of all the networktables paths of the inputs and outputs
std::vector<uint8_t> Protocol::networktables() {
	// Determine and allocate the required packet size
	size_t packet_size = 0;
	// Input vector
	packet_size += sizeof(uint32_t);
	for (std::string input_path : input_paths)
		packet_size += sizeof(uint32_t) + input_path.length();
	// Output vector
	packet_size += sizeof(uint32_t);
	for (std::string output_path : output_paths)
		packet_size += sizeof(uint32_t) + output_path.length();
	std::vector<uint8_t> packet(packet_size);
	// Encode input and output path vectors
	bytepack::binary_stream encoder{bytepack::buffer_view(packet.data(), packet.size())};
	encoder.write(static_cast<uint32_t>(input_paths.size()));
	for (std::string input_path : input_paths)
		encoder.write(input_path);
	encoder.write(static_cast<uint32_t>(output_paths.size()));
	for (std::string output_path : output_paths)
		encoder.write(output_path);
	// Return final packet
	return packet;
}

// Read double inputs
void Protocol::input(std::vector<uint8_t>& packet) {
	// Deserialization
	bytepack::binary_stream decoder{bytepack::buffer_view(packet.data(), packet.size())};
	decoder.read(input_values);
}

// Write double outputs
std::vector<uint8_t> Protocol::output() {
	// Allocation of buffer of correct size
	std::vector<uint8_t> packet(sizeof(double) * output_values.size());
	// Serialization
	bytepack::binary_stream encoder{bytepack::buffer_view(packet.data(), packet.size())};
	encoder.write(output_values);
	// Return final packet
	return packet;
}
