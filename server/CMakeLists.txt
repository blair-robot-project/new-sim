# Robotrix Server
if(SERVER)
	add_executable(robotrix-server
		main.cpp
		protocol.cpp
		robot.cpp
		server.cpp
		simulation.cpp
	)
	target_link_libraries(robotrix-server PRIVATE
		mujoco
		toml11
		enet
		bytepack
	)
endif()
