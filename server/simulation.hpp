// MuJoCo simulation
#include <mujoco/mujoco.h>
#include <thread>
#include <atomic>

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
	// Starts simulation thread
	Simulation();
	// Stops simulation thread
	~Simulation();
	// Simulation control
	void pause();
	void resume();
	// Recompile model
	void recompile();
};
