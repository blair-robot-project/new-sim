// Implements the client side of the protocol
#include "protocol.hpp"
#include <robotrix.hpp>
#include <bytepack/bytepack.hpp>
#include <wpi/nt/NetworkTableInstance.hpp>
#include <wpi/nt/NetworkTable.hpp>
#include <toml.hpp>
#include <tinyfiledialogs.h>
#include <iostream>

// Initialize NetworkTables
Protocol::Protocol(std::string name) {
	wpi::nt::NetworkTableInstance nt = wpi::nt::NetworkTableInstance::GetDefault();
	nt.StartClient(name);
	// Connect to the robot connected to driver station
	// Select "Use Driverstation" when simulating
	nt.StartDSClient();
}

// Serialize config file
std::vector<uint8_t> Protocol::configuration(char* path) {
	// Load config file
	toml::value config;
	bool loaded = false;
	while (!loaded) {
		// Get file path if one wasn't passed as an argument
		if (path == NULL) path = tinyfd_openFileDialog(
			"Select Robot Descriptor File", NULL,
			0, NULL, "TOML Files", 1);
		// Error if there's still no file path
		if (path == NULL)
			throw std::runtime_error("No robot descriptor file provided!");
		// Parse TOML
		try {
			// TOML parsing config to discard comments
			struct discard_toml_comments : toml::type_config {
				using comment_type = toml::discard_comments;
			};
			// Attempt to parse user provided toml file
			config = toml::parse<discard_toml_comments>(path);
			// Robot descriptor loaded!
			loaded = true; 
		}
		// Syntax error
		catch (toml::syntax_error& e) {
			tinyfd_messageBox(
				"Syntax Error", "Make sure the file has valid TOML syntax",
				"ok", "error", 0);
		}
		// Other exceptions
		catch (std::exception& e) {
			tinyfd_messageBox(
				"Failed to Open File", "Is it even real?",
				"ok", "error", 0);
		}
		// Reset file path
		path = nullptr;
	}
	// Serialize compactly with no comments
	std::string compact_config = toml::format(config, TOML_VERSION);
	std::vector<uint8_t> packet(compact_config.begin(), compact_config.end());
	// Return final packet
	return packet;
}

// Deserialize and interpret networktables paths if config was valid
// Returns the error message from the server, empty string on success
std::string Protocol::networktables(std::vector<uint8_t>& packet) {
	// Deserialization
	bytepack::binary_stream decoder{bytepack::buffer_view(packet.data(), packet.size())};
	bool config_accepted;
	decoder.read(config_accepted);
	// Config error
	if (!config_accepted) {
		std::string error_message;
		decoder.read(error_message);
		if (error_message.length() > 0)
			return error_message;
		return "Unknown Error";
	}
	// Decode inputs and outputs
	uint64_t input_count;
	decoder.read(input_count);
	std::cout << "Inputs: " << input_count << std::endl;
	for (int i = 0; i < input_count; i++) {
		std::string input_path;
		decoder.read(input_path);
		input_paths.push_back(input_path);
	}
	uint64_t output_count;
	decoder.read(output_count);
	std::cout << "Outputs: " << output_count << std::endl;
	for (int i = 0; i < output_count; i++) {
		std::string output_path;
		decoder.read(output_path);
		output_paths.push_back(output_path);
	}
	// Get default networktables
	wpi::nt::NetworkTableInstance nt = wpi::nt::NetworkTableInstance::GetDefault();
	// Open input subscribers
	input_values.clear();
	input_nt.clear();
	for (std::string input_path : input_paths) {
		input_values.push_back(0.0);
		input_nt.push_back(nt.GetDoubleTopic(input_path).Subscribe(0.0));
	}
	// Open output publishers
	output_values.clear();
	output_nt.clear();
	for (std::string output_path : output_paths) {
		output_values.push_back(0.0);
		output_nt.push_back(nt.GetDoubleTopic(output_path).Publish());
	}
	// Success
	return "";
}

// Read and serialize inputs
std::vector<uint8_t> Protocol::input() {
	// Update from networktables
	for (int i = 0; i < input_nt.size(); i++)
		input_values[i] = input_nt[i].Get();
	// Serialize values
	std::vector<uint8_t> packet(sizeof(double) * input_values.size());
	bytepack::binary_stream encoder{bytepack::buffer_view(packet.data(), packet.size())};
	encoder.write(input_values);
	// Return final packet
	return packet;
}

// Deserialize and update outputs
void Protocol::output(std::vector<uint8_t>& packet) {
	// Deserialize
	bytepack::binary_stream decoder{bytepack::buffer_view(packet.data(), packet.size())};
	decoder.read(output_values);
	// Update networktables
	for (int i = 0; i < output_nt.size(); i++)
		output_nt[i].Set(output_values[i]);
}
