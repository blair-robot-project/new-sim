#include <chrono>
#include <thread>
#include "robot_descriptor.hpp"
#include "robotrix_connection.hpp"
#include "nt_connection.hpp"

int main(int argc, char* argv[]) {
	// Load robot descriptor
	toml::value robot_descriptor = load_robot_descriptor(
		argc > 1 ? argv[1] : nullptr
	);

	// Connect to the simulation server
	RobotrixConnection robotrix(
		argc > 2 ? argv[2] : nullptr
	);

	// Connect to the robot code
	NTConnection robot("Robotrix Link");
	
	while (true) {
		using namespace std::chrono_literals;
		std::this_thread::sleep_for(1s);
	}
}

