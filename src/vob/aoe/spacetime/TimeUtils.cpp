#include <vob/aoe/spacetime/TimeUtils.h>

#include <tracy/Tracy.hpp>

#include <thread>


namespace vob::aoest
{
	void sleepUntil(std::chrono::time_point<std::chrono::high_resolution_clock> a_deadline)
	{
		ZoneScoped;
		auto currentTime = std::chrono::high_resolution_clock::now();
		if (currentTime + std::chrono::milliseconds(1) < a_deadline)
		{
			std::this_thread::sleep_for(a_deadline - currentTime - std::chrono::milliseconds(1));
		}

		while (currentTime < a_deadline)
		{
			std::this_thread::yield();
			currentTime = std::chrono::high_resolution_clock::now();
		}
	}
}
