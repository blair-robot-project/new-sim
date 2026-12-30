// Renders the state of the simulation
#include <atomic>
#include <thread>

class Renderer {
private:
	std::atomic<bool> running = true;
	std::thread thread;
public:
	Renderer();
	~Renderer();
};
