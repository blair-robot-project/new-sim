#include <enet/enet.h>
#include <robotrix.hpp>
#include <iostream>
#include "robot.hpp"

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
		ROBOTRIX_CHANNELS,
		0,
		0);
	if (server == nullptr) {
	    std::cerr << "An error occurred while trying to create an ENet server host." << std::endl;
	    return 1;
	}
	
	ENetEvent event;
	while (enet_host_service (server, &event, 60000) > 0) switch (event.type) {
		// Process connections
		case ENET_EVENT_TYPE_CONNECT:
			std::cout << "Robot connected from "
			<< event.peer->address.host << ":"
			<< event.peer->address.port << std::endl;
			// Peer data will be the reference to the robot in the sim
			event.peer->data = new Robot();
		break;
		
		// Process disconnections
		case ENET_EVENT_TYPE_DISCONNECT: {
			std::cout << "Robot disconnected." << std::endl;
			// Reset robot inputs
			static_cast<Robot*>(event.peer->data)->protocol.reset();
			// Reset peer
			event.peer->data = nullptr;
			break;
		}
	 
		// Packets incoming
		case ENET_EVENT_TYPE_RECEIVE: {
			std::cout << "Received packet" << std::endl;
			// Get robot
			Robot* robot = static_cast<Robot*>(event.peer->data);
			// Copy to a new buffer
			std::vector<uint8_t> packet(event.packet->data, event.packet->data+event.packet->dataLength);
			std::cout << "Copied packet" << std::endl;
			// Process the packet and send a response on the same channel with the same flags
			packet = robot->network(packet);
			std::cout << "Created response packet" << std::endl;
			ENetPacket* response = enet_packet_create(packet.data(), packet.size(), event.packet->flags);
			enet_peer_send(event.peer, event.channelID, response);
			std::cout << "Sent response packet" << std::endl;
			// Delete packet
			enet_packet_destroy (event.packet); 
			break;
		}
	       
	}
}
