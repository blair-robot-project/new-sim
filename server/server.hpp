// The server side of things
#include "robot.hpp"
#include <vector>
#include <enet/enet.h>
#include <thread>
#include <atomic>

class Server {
private:
	// ENet info
	ENetHost* server = nullptr;
	// Thread control
	std::atomic<bool> running = true;
	std::thread thread;
public:
	// Pointers to all robots which ever connected
	std::vector<Robot*> robots;
	// Starts server thread
	Server();
	// Stops server thread
	~Server();
};
