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

		// Start protocol
		Protocol protocol;

		// Load configuration
		connection.send(
			protocol.configuration(
				argc > 2 ? argv[2] : nullptr
			)
		);

		// Reusable packet buffer
		std::vector<uint8_t> packet;

		// Wait for the server to accept the configuration
		bool configured = false;
		while (!configured) {
			if (connection.receive(packet)) {
				std::string error_message = protocol.networktables(packet);
				if (error_message.length() == 0) {
					configured = true;
					connection.send(protocol.input(), false);
				}
				else {	// Display error and ask for another configuration file
					tinyfd_messageBox(
						"Configuration Error",
						error_message.c_str(),
						"ok", "error", 0);
					connection.send(protocol.configuration(nullptr));
				}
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

