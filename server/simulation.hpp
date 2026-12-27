// MuJoCo simulation
#include <mujoco/mujoco.h>
#include <thread>

class Simulation {
private:
	// Thread control;
	bool running = true;
	bool pause_command = false;
	bool paused = false;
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
