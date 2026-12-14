// Manage the connection to the simulation server
#include <enet/enet.h>

class RobotrixConnection {
public:
	ENetHost* client;
	ENetPeer* server;
	// Connection on construction
	RobotrixConnection(char* ip);
	// Disconnection on destruction
	~RobotrixConnection();
};
