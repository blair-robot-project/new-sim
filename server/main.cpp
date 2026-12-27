#include <stdexcept>
#include <iostream>
#include <string>

#include "server.hpp"
#include "simulation.hpp"

int main() {
	try {
		// Start server
		Server server;

		// Start simulation
		Simulation simulation;

		// Start command loop
		while (true) {
			std::string command;
			std::cout << "> ";
			std::cin >> command;
			// Process command
			if (command == "quit")
				throw std::runtime_error("Server shutdown");
			else if (command == "pause")
				simulation.pause();
			else if (command == "resume")
				simulation.resume();
			else if (command == "recompile")
				simulation.recompile();
			else
				std::cout << "Unknown command" << std::endl;
		}
	}
	catch (std::exception& e) {
		std::cerr << e.what() << std::endl;
	}
}
