// The robot descriptor is a TOML file which describes the physics of the robot and maps the controls and sensors into NetworkTables
#include <toml.hpp>

// Loads a user provided robot descriptor file
toml::value load_robot_descriptor(char* path);
