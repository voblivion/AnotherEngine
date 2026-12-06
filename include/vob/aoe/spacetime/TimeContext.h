#pragma once

#include <chrono>
#include <optional>


namespace vob::aoest
{
	struct TimeContext
	{
		// Runtime
		std::chrono::time_point<std::chrono::high_resolution_clock> worldStartTime = std::chrono::high_resolution_clock::now();
		std::optional<std::chrono::time_point<std::chrono::high_resolution_clock>> tickStartTime;
		std::chrono::nanoseconds elapsedTime{ 0 };
	};
}
