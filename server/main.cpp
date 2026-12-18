#include <enet/enet.h>
#include <robotrix.hpp>
#include <iostream>
#include "protocol.hpp"

int main() {
	if (enet_initialize() != 0) {
		std::cerr << "Failed to initialize ENet!" << std::endl;
		return 1;
	}
	
	ENetAddress address;
	address.host = ENET_HOST_ANY;
	address.port = ROBOTRIX_PORT;
	 
	ENetHost* server = enet_host_create (
		&address,
		16,
		2,
		0,
		0);
	if (server == nullptr) {
	    std::cerr << "An error occurred while trying to create an ENet server host." << std::endl;
	    return 1;
	}
	
	ENetEvent event;
	while (enet_host_service (server, &event, 60000) > 0) switch (event.type) {
	case ENET_EVENT_TYPE_CONNECT:
		std::cout << "A new client connected from "
                << event.peer->address.host << ":"
                << event.peer->address.port << std::endl;
 		// Peer data will be the reference to the robot in the sim
		event.peer->data = nullptr;
        break;
 
	case ENET_EVENT_TYPE_RECEIVE:
		std::cout
		<< "A packet of length " <<  event.packet -> dataLength
		<< "containing " << event.packet -> data
		<< " was received from " << event.peer -> data
		<< " on channel" << event.channelID << std::endl;
 
		// Clean up
		enet_packet_destroy (event.packet); 
	break;
       
	case ENET_EVENT_TYPE_DISCONNECT:
		std::cout << event.peer->data << "disconnected." << std::endl;
 
		// Reset and free data
		event.peer->data = nullptr;
	}
}
