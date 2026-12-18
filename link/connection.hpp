// Manage the connection to the simulation server
#include <enet/enet.h>

class Connection {
public:
	ENetHost* client;
	ENetPeer* server;
	// Connection on construction
	Connection(char* ip);
	// Disconnection on destruction
	~Connection();
};
