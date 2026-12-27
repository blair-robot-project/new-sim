// Describes the client side of the protocol
#include <vector>
#include <string>
#include <cstdint>
#include <wpi/nt/DoubleTopic.hpp>

class Protocol {
private:
	// Networktables Inputs
	std::vector<double> input_values;
	std::vector<wpi::nt::DoubleSubscriber> input_nt;
	// Networktables Outputs
	std::vector<double> output_values;
	std::vector<wpi::nt::DoublePublisher> output_nt;
public:
	// Networktables paths
	std::vector<std::string> input_paths;
	std::vector<std::string> output_paths;
	// Constructor, starts networktables client with a name
	Protocol(std::string name);
	/* Packets */
	// Serialize the provided config file
	std::vector<uint8_t> configuration(char* path);
	// Deserialize and interpret the networktables paths, establishing connections. Returns an empty string
	// Returns the error message instead if the config wasn't accepted
	std::string networktables(std::vector<uint8_t>& packet);
	// Read and serialize inputs
	std::vector<uint8_t> input();
	// Deserialize and write outputs
	void output(std::vector<uint8_t>& packet);
};
