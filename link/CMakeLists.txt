# Robotrix Link
if (LINK)
	add_executable(robotrix-link
		main.cpp
		protocol.cpp
		connection.cpp
	)
	# Link Libraries
	target_link_libraries(robotrix-link PRIVATE
		ntcore
		toml11
		tinyfd
		enet
		bytepack
	)
endif()
