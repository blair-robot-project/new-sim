#include "nt_connection.hpp"
#include <wpi/nt/NetworkTableInstance.hpp>
#include <wpi/nt/NetworkTable.hpp>
#include <wpi/nt/DoubleTopic.hpp>

// Default Instance
wpi::nt::NetworkTableInstance inst;

// Connect to NetworkTables
NTConnection::NTConnection(std::string name) {
	inst = wpi::nt::NetworkTableInstance::GetDefault();
	inst.StartClient(name);
	inst.StartDSClient();
}
