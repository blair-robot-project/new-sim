// MuJoCo simulation
#pragma once
#include <mujoco/mujoco.h>
#include <thread>
#include <atomic>

#include <vector>
#include "robot.hpp"

class Simulation {
private:
	// Thread control;
	std::atomic<bool> running = true;
	std::atomic<bool> pause_command = false;
	std::atomic<bool> paused = false;
	std::thread thread;
public:
	// MuJoCo info
	mjVFS vfs;
	mjSpec* spec;
	mjModel* model;
	mjData* data;
	// Reference to server robot list
	std::vector<Robot*>& robots;
	// Starts simulation thread
	Simulation(std::vector<Robot*>& robot_list);
	// Stops simulation thread
	~Simulation();
	// Simulation control
	void pause();
	void resume();
	// Recompile model
	void recompile();
};
