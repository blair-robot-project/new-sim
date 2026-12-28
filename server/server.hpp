// The server side of things
#pragma once
#include "robot.hpp"
#include <vector>
#include <enet/enet.h>
#include <thread>
#include <atomic>

// Timeout before the server considers the link to be offline
#define SERVER_TIMEOUT 60000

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
