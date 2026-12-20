// Manage the connection to the simulation server
#include <enet/enet.h>
#include <vector>
#include <cstdint>

class Connection {
	ENetHost* client;
	ENetPeer* server;
public:
	// Connection on construction
	Connection(char* ip);
	// Disconnection on destruction
	~Connection();
	// Send packet, reliably by default
	void send(std::vector<uint8_t> packet, bool reliable = true);
	// Receive packet, returns true if a new packet was received
	// Also serves as the function to keep the connection updated
	bool receive(std::vector<uint8_t>& packet_buffer, uint32_t timeout = 10);
};
