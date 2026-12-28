// Server implementation

#include "server.hpp"

#include <stdexcept>
#include <robotrix.hpp>
#include <iostream>

inline void log(std::string message, std::string details = "") {
	std::cout << "[Server] " << message << details << std::endl;
}

Server::Server() {
	// Initialize ENet
	if (enet_initialize() != 0)
		std::runtime_error("Failed to initialize ENet!");
	log("Initialized ENet");

	// Get address
	ENetAddress address;
	address.host = ENET_HOST_ANY;
	address.port = ROBOTRIX_PORT;
	char address_string[256];
	// Fallback to just the ip
	if (enet_address_get_host(&address, address_string, 256) < 0)
		enet_address_get_host_ip(&address, address_string, 256);
	log("Using address: ", address_string);

	// Create server
	server = enet_host_create(
		&address,
		16,
		ROBOTRIX_CHANNELS,
		0,
		0);
	if (server == nullptr)
	    throw std::runtime_error("An error occurred while trying to create an ENet server host.");
	log("Created ENet server");


	// Start server thread
	running = true;
	thread = std::thread([this](){
		log("Started server thread");

		// Receive events
		ENetEvent event;
		while (running) {
			if (enet_host_service(server, &event, SERVER_TIMEOUT) > 0) switch (event.type) {
				// New connection
				case ENET_EVENT_TYPE_CONNECT:
					// Construct a new robot
					log("New robot connected");
					event.peer->data = new Robot();
					robots.push_back(static_cast<Robot*>(event.peer->data));
					break;
				// Disconnection
				case ENET_EVENT_TYPE_DISCONNECT:
					// Reset inputs to zero on the robot
					log("Robot disconnected");
					static_cast<Robot*>(event.peer->data)->reset();
					event.peer->data = nullptr;
					break;
				// Receive packets
				case ENET_EVENT_TYPE_RECEIVE:
					// Process packet
					std::vector packet(
						event.packet->data,
						event.packet->data+event.packet->dataLength);
					packet = static_cast<Robot*>(event.peer->data)->network(packet);
					enet_packet_destroy(event.packet);
					// Send response packet
					enet_peer_send(event.peer, event.channelID,
						enet_packet_create(
							packet.data(), packet.size(),
							event.packet->flags));
					break;
			}
		}
		log("Thread finished");
	});
}

Server::~Server() {
	// Shutdown server thread
	log("Waiting for thread to shut down, max milliseconds: ", std::to_string(SERVER_TIMEOUT));
	running = false;
	thread.join();
	// Free robots
	for (Robot* robot : robots)
		delete robot;
	log("Freed robots from the robotrix");
}
