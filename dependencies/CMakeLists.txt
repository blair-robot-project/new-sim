# Build dependencies and include headers

## Shared dependencies

# TOML11
set(TOML11_PRECOMPILE ON)
set(TOML11_INSTALL OFF)
add_subdirectory(toml11)

# ENet
add_subdirectory(enet)
target_include_directories(enet PUBLIC enet/include)

# BytePack
add_subdirectory(bytepack)

## Server Dependencies
if(SERVER)
	# MuJoCo
	set(MUJOCO_BUILD_EXAMPLES OFF)
	set(MUJOCO_BUILD_SIMULATE OFF)
	set(MUJOCO_BUILD_TESTS OFF)
	set(MUJOCO_TEST_PYTHON_UTIL OFF)
	# Enable / Disable AVX
	set(MUJOCO_ENABLE_AVX ${AVX})
	set(MUJOCO_ENABLE_AVX_INTRINSICS ${AVX})
	add_subdirectory(mujoco)
	include_directories(MUJOCO_HEADERS)
endif()

## Link Dependencies
if(LINK)
	# Build NetworkTables
	set(BUILD_SHARED_LIBS OFF)
	set(WPILIB_WITH_WPILIB OFF)
	set(WPILIB_WITH_TESTS OFF)
	set(WPILIB_WITH_BENCHMARK OFF)
	set(WPILIB_WITH_SIMULATION_MODULES OFF)
	set(WPILIB_WITH_CSCORE OFF)
	set(WPILIB_WITH_WPIMATH OFF)
	add_subdirectory(allwpilib)
	include_directories(allwpilib/ntcore/src/main/native/include)

	# TinyFileDialogs
	add_library(tinyfd tinyfiledialogs/tinyfiledialogs.c)
	target_include_directories(tinyfd PUBLIC tinyfiledialogs)
endif()
