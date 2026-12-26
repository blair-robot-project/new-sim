// Represents a robot in the simulation, and it's connection
#include "protocol.hpp"
#include <vector>
#include <string>
#include <mujoco/mujoco.h>

class Robot {
public:
	bool configured = false;
	Protocol protocol;
	std::string prefix;
	mjsBody* body = nullptr;
	std::vector<int> actuator_id;
	// Chooses a prefix in the constructor
	Robot();
	// Receive a packet and send a packet
	// The server sends packets when it receives them
	// The link should always be sending packets
	std::vector<uint8_t> network(std::vector<uint8_t>& packet);
	// Reset robot inputs once the connection drops
	inline void reset() { protocol.reset(); }
};
