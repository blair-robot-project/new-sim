# Robotrix Server
add_executable(robotrix-server
	main.cpp
)
target_link_libraries(robotrix-server PRIVATE
	mujoco
	toml11
	enet
)
