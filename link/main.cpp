#include <chrono>
#include <thread>
#include <stdexcept>
#include <tinyfiledialogs.h>
#include "protocol.hpp"
#include "connection.hpp"

// Load the user provided robot descriptor TOML file
toml::value load_configuration(char* path) {
	toml::value robot_descriptor;
	// Get file path if one wasn't passed as an argument
	if (path == NULL) path = tinyfd_openFileDialog(
		"Select Robot Descriptor File", NULL,
		0, NULL, "TOML Files", 0);
	// Error if there's still no file path
	if (path == NULL)
		throw std::runtime_error("No robot descriptor file provided!");
	// Parse TOML
	try {
		// Attempt to parse user provided toml file
		robot_descriptor = toml::parse(path);
		// Robot descriptor loaded!
		return robot_descriptor;
	}
	// Syntax error
	catch (toml::syntax_error& e) {
		tinyfd_messageBox(
			"Syntax Error", "Make sure the file has valid TOML syntax",
			"ok", "error", 0);
		throw e;
	}
	// Other exceptions
	catch (std::exception& e) {
		tinyfd_messageBox(
			"Failed to Open File", "Is it even real?",
			"ok", "error", 0);
		throw e;
	}
}

int main(int argc, char* argv[]) {
	// Connect to the simulation server
	Connection robotrix(
		argc > 1 ? argv[1] : nullptr
	);
	
	// Load configuration
	toml::value robot_descriptor = load_configuration(
		argc > 2 ? argv[2] : nullptr
	);
	
	while (true) {
		using namespace std::chrono_literals;
		std::this_thread::sleep_for(1s);
	}
}

