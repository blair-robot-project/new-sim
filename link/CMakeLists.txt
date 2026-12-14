# Robotrix Link
add_executable(robotrix-link
	main.cpp
	robot_descriptor.cpp
	robotrix_connection.cpp
	nt_connection.cpp
)
# Link Libraries
target_link_libraries(robotrix-link PRIVATE
	ntcore
	toml11
	tinyfd
	enet
)
