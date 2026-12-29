#include <chrono>
#include <thread>
#include <stdexcept>
#include <tinyfiledialogs.h>
#include <thread>
#include <iostream>

#include "connection.hpp"
#include "protocol.hpp"

int main(int argc, char* argv[]) {
	try {

		// Connect to the simulation server
		Connection connection(
			argc > 1 ? argv[1] : nullptr
		);
		std::cout << "Connected to simulation server" << std::endl;

		// Start protocol networktables client
		Protocol protocol("Robotrix Link");
		std::cout << "Started networktables client" << std::endl;

		// Load configuration
		connection.send(
			protocol.configuration(
				argc > 2 ? argv[2] : nullptr
			)
		);
		std::cout << "Initial attempt at configuration" << std::endl;

		// Reusable packet buffer
		std::vector<uint8_t> packet;

		// Wait for the server to accept the configuration
		bool configured = false;
		while (!configured) {
			// Wait up to 3 seconds for a response
			if (connection.receive(packet, 3000)) {
				std::cout << "Received configuration response" << std::endl;
				for (uint8_t byte : packet)
					std::cout << byte << ":";
				std::cout << std::endl;
				std::string error_message = protocol.networktables(packet);
				if (error_message.length() == 0) {
					std::cout << "Successfully configured:";
					std::cout << "\n- NetworkTables Inputs: " << protocol.input_paths.size();
					for (std::string path : protocol.input_paths)
						std::cout << "\n  - " << path;
					std::cout << "\n- NetworkTables Outputs: " << protocol.output_paths.size();
					for (std::string path : protocol.output_paths)
						std::cout << "\n  - " << path;
					std::cout << std::endl;
					configured = true;
					connection.send(protocol.input(), false);
				}
				else {	// Display error and ask for another configuration file
					std::cerr << "Configuration error" << std::endl;
					tinyfd_messageBox(
						"Configuration Error",
						error_message.c_str(),
						"ok", "error", 0);
					std::cout << "New attempt at configuration" << std::endl;
					connection.send(protocol.configuration(nullptr));
				}
			}
			// The server isn't following the protocol
			else {
				tinyfd_messageBox(
					"Protocol Error",
					"Is this the right server?",
					"ok", "error", 0);
				throw std::runtime_error("Protocol error");
			}
		}
		
		// Keep updating the data until the user presses ok in the dialog
		bool running = true;
		std::thread shutdown_prompt([&running](){
			while (running) {
				int response = tinyfd_messageBox(
					"Connected to the Robotrix",
					"Press OK to disconnect",
					"ok", "info", 0);
				if (response == 1)
					running = false;
			}
		});
		while (running) {
			// Wait up to 10 ms for a packet
			if (connection.receive(packet))
				protocol.output(packet);
			// Server is slacking off
			else
				std::cout << "Didn't receive packet within 10 ms" << std::endl;
			// Send a packet every 10 ms
			connection.send(protocol.input(), false);
		}
		shutdown_prompt.join();

	// Print the error and exit
	} catch(std::exception& e) {
		std::cerr << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	// Shutdown gracefully
	return EXIT_SUCCESS;
}

