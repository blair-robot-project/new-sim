// Represents a robot in the simulation, and it's connection
#pragma once
#include "protocol.hpp"
#include <vector>
#include <string>
#include <mujoco/mujoco.h>

class Robot {
private:
	// Protocol state
	bool configured = false;
	Protocol protocol;
public:
	// ID Prefix
	std::string prefix;
	// MuJoCo information
	bool built = false;	// Set when the robot config is accepted
	bool added = false;	// Set once the robot is added to the sim
	mjSpec* spec = nullptr;
	mjsBody* world = nullptr;
	mjsBody* body = nullptr;
	// MuJoCo inside sim spec
	mjsElement* sim_element = nullptr;
	mjsBody* sim_body = nullptr;
	std::vector<int> actuator_id;
	std::vector<int> sensor_id;
	// Chooses a prefix in the constructor
	Robot();
	// Destructor
	~Robot();
	// Receive a packet and send a packet
	// The server sends packets when it receives them
	// The link should always be sending packets
	std::vector<uint8_t> network(std::vector<uint8_t>& packet);
	// Reset robot inputs once the connection drops
	void reset();
	// Build MuJoCo physics model, returns error string
	std::string build();
};
