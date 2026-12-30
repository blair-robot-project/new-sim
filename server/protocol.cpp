// Protocol implementation
#include "protocol.hpp"
#include <robotrix.hpp>
#include <bytepack/bytepack.hpp>
#include <iostream>
#include <map>

inline void log(std::string message, std::string details = "") {
	std::cout << "[Protocol] " << message << details << std::endl;
}

// Parse robot configuration, return empty string if successful
// Otherwise return error message
std::string Protocol::configuration(std::vector<uint8_t>& packet) {
	// Attempt to parse configuration and establish inputs and outputs
	try {
		log("Parsing config");
		config = toml::parse(packet, "Robot Configuration File", TOML_VERSION);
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
			input_paths.push_back(input.second);
			input_values.push_back(0.0);
			log("Input: ", input.second);
		}
		log("Added inputs: ", std::to_string(inputs.size()));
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
			output_paths.push_back(output.second);
			output_values.push_back(0.0);
			log("Output: ", output.second);
		}
		log("Added outputs: ", std::to_string(outputs.size()));
		// Return an empty string since it was successful
		return "";
	}
	catch (toml::syntax_error& e) {
		log("Config parse error: ", e.what());
		return "Failed to parse TOML, double check the syntax";
	}
	catch (toml::type_error& e) {
		log("Config type error: ", e.what());
		return "Unexpected type, make sure [inputs] and [outputs] are tables";
	}
	catch (std::out_of_range& e) {
		log("Config range error: ", e.what());
		return "Missing either [inputs] or [outputs], or both";
	}
}

// Create packet of all the networktables paths of the inputs and outputs, or send an error message if provided
std::vector<uint8_t> Protocol::networktables(std::string& error_message) {
	// Determine and allocate the required packet size
	// Serialize error message
	if (error_message.length() > 0) {
		log("Configuration error: ", error_message);
		std::vector<uint8_t> packet(sizeof(bool) + sizeof(uint32_t) + error_message.length());
		bytepack::binary_stream encoder{bytepack::buffer_view(packet.data(), packet.size())};
		encoder.write(false);	// Config not accepted
		encoder.write(error_message);
		// Return final packet
		return packet;
	}
	// Serialize networktables paths
	else {
		log("Networktables path");
		size_t packet_size = sizeof(bool);
		// Input vector
		packet_size += sizeof(uint64_t);
		for (std::string input_path : input_paths)
			packet_size += sizeof(uint32_t) + input_path.length();
		// Output vector
		packet_size += sizeof(uint64_t);
		for (std::string output_path : output_paths)
			packet_size += sizeof(uint32_t) + output_path.length();
		std::vector<uint8_t> packet(packet_size);
		
		// Encode input and output path vectors
		bool pack_error = false;
		bytepack::binary_stream encoder{bytepack::buffer_view(packet.data(), packet.size())};
		pack_error |= !encoder.write(true);	// Config accepted
		uint64_t input_count = input_paths.size();
		log("Input Count: ", std::to_string(input_count));
		pack_error |= !encoder.write(input_count);
		for (std::string input_path : input_paths)
			pack_error |= !encoder.write(input_path);
		uint64_t output_count = output_paths.size();
		log("Output Count: ", std::to_string(output_count));
		pack_error |= !encoder.write(output_count);
		for (std::string output_path : output_paths)
			pack_error |= !encoder.write(output_path);
		// Log any pack errors
		if (pack_error)
			log("Pack error for nt paths");
		// Packet inspection
		log("NT Packet, length: ", std::to_string(packet.size()));
		for (uint8_t byte : packet)
			std::cout << byte << ":";
		std::cout << std::endl;
		// Return final packet
		return packet;
	}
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

// Reset all inputs to zero
void Protocol::reset() {
	log("Reset inputs to zero");
	for (double& input_value : input_values)
		input_value = 0.0;
}
