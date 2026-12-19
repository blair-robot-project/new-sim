// Manage the connection to the simulation server
#include "connection.hpp"
#include <robotrix.hpp>
#include <tinyfiledialogs.h>
#include <stdexcept>

// Connect to server
Connection::Connection(char* ip) {
	try {
		// Initialize ENet
		if (enet_initialize() != 0)
			throw std::runtime_error("Failed to initialize ENet!");
		// Create ENet client with two channels
		// Channel 1 is the reliable channel, channel 0 is the fast channel
		client = enet_host_create(nullptr, 1, 2, 0, 0);
		if (client == nullptr)
			throw std::runtime_error("Failed to create ENet client!");
		// Ask for the ip / hostname if one wasn't provided
		while (true) {
			if (ip == nullptr) ip = tinyfd_inputBox(
				"Connect to the Robotrix",
				"Enter the IP / hostname of the simulation server",
				"127.0.0.1");
			// Throw an error if there is still no ip provided
			if (ip == nullptr) throw std::invalid_argument(
				"No server IP or hostname provided!");
			// Attempt to resolve address
			ENetAddress address;
			if (enet_address_set_host(&address, ip) != 0) {
				// Failed to resolve address
				ip = nullptr;
				tinyfd_messageBox(
					"Failed to Resolve Address",
					"Make sure you typed that right",
					"ok", "warning", 0);
				continue;
			}
			address.port = ROBOTRIX_PORT;
			// Attempt to connect to server
			server = enet_host_connect(client, &address, 2, 0);
			if (server == nullptr) throw std::runtime_error(
				"No ENet peers available!");
			// Wait for server to respond for up to 5 seconds
			ENetEvent event;
			if (enet_host_service(client, &event, 5000) > 0 &&
				event.type == ENET_EVENT_TYPE_CONNECT) {
				// Successfully connected
				tinyfd_notifyPopup(
					"Robotrix",
					"Sucessfully connected to server",
					"info");
				break;
			}
			else {
				// Failed to connect
				enet_peer_reset(server);
				ip = nullptr;
				tinyfd_messageBox(
					"Failed to Connect",
					"Make sure the server is online",
					"ok", "warning", 0);
				continue;
			}
		}
	}
	catch (std::runtime_error& e) {
		tinyfd_messageBox(
			"Error", e.what(),
			"ok", "error", 0);
		throw e;
	}
}

// Disconnect from server
Connection::~Connection() {
	ENetEvent event; 
	// Gently disconnect 
	enet_peer_disconnect(server, 0);
	while (enet_host_service (client, &event, 3000) > 0) {
	    switch (event.type) {
	    case ENET_EVENT_TYPE_RECEIVE:
		enet_packet_destroy(event.packet);
		break;
	    case ENET_EVENT_TYPE_DISCONNECT:
		goto destroy;
	    }
	}
	// Force disconnect
	enet_peer_reset(server);
destroy:
	// Destroy host
	enet_host_destroy(client);
	// Uninitialize ENet
	enet_deinitialize();
}

// Send packet
void Connection::send(std::vector<uint8_t> packet, bool reliable) {
	ENetPacket* enet_packet = enet_packet_create(packet.data(), packet.size(), reliable ? ENET_PACKET_FLAG_RELIABLE : 0);
	enet_peer_send(server, reliable ? 1 : 0, enet_packet);
}

// Receive packet and update connection, returns true if a packet was actually received
bool Connection::receive(std::vector<uint8_t>& packet_buffer) {
	ENetEvent event;
	// Wait up to 10 ms for a packet
	if (enet_host_service(client, &event, 10)) {
		switch (event.type) {
			// Copy packet data into buffer
			case ENET_EVENT_TYPE_RECEIVE:
				packet_buffer.assign(event.packet->data, event.packet->data+event.packet->dataLength);
				enet_packet_destroy(event.packet);
				return true;	// A packet was indeed received
			case ENET_EVENT_TYPE_DISCONNECT:
				throw std::runtime_error("Disconnected from simulation server!");
		}
	}
	// No new packets
	return false;
}
