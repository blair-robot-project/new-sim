# server
The server is what runs the simulation of the field with all connected robots.

## The field
The field is a MuJoCo XML file which describes the shape of the field and all game pieces which are present

## Robot connection
The server connects to the robot links over UDP using ENet using the following protocol
1. The link sends over the robot descriptor file, as a single ENet packet
2. The server sends a list of all networktables inputs and outputs to establish, all types are doubles. The link then establishes these connections. The packet includes each of the networktables paths in order as two serialized vectors with big endian doubles.
3. Once the connection is fully established and the simulation model has been recompiled with the physics of the new robot added through the MuJoCo model editing API the protocol becomes very simple, the server sends the simulation outputs 100 times a second and the link relays the inputs 100 times a second. The format for this is all of the double values packed right next to each other in the order which was defined in the previous step. They are serialized as big endian using the bytepack library.
4. When the robot link disconnects, the robot stays in the simulation, but all of it's inputs are set to zero, until the field is reset
