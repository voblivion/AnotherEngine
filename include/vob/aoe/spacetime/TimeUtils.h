#pragma once

#include <chrono>


namespace vob::aoest
{
	void sleepUntil(std::chrono::time_point<std::chrono::high_resolution_clock> a_deadline);
}
