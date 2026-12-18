// Describes the client side of the protocol
#include <vector>
#include <string>
#include <cstdint>
#include <toml.hpp>
#include <wpi/nt/DoubleTopic.hpp>

class Protocol {
private:
	// Inputs
	std::vector<std::string> input_paths;
	std::vector<double> input_values;
	std::vector<wpi::nt::DoubleSubscriber> input_nt;
	// Outputs
	std::vector<std::string> output_paths;
	std::vector<double> output_values;
	std::vector<wpi::nt::DoublePublisher> output_nt;
public:
	/* Packets */
	// Serialize the provided config toml
	std::vector<uint8_t> configuration(toml::value config);
	// Deserialize and interpret the networktables paths, establishing connections. Returns an empty string
	// Returns the error message instead if the config wasn't accepted
	std::string networktables(std::vector<uint8_t>& packet);
	// Read and serialize inputs
	std::vector<uint8_t> input();
	// Deserialize and write outputs
	void output(std::vector<uint8_t>& packet);
};
