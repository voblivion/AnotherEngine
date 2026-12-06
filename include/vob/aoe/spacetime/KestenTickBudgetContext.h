#pragma once

#include <chrono>
#include <cstdint>


namespace vob::aoest
{
	struct KestenTickBudgetContext
	{
		std::chrono::nanoseconds targetTickDuration = std::chrono::nanoseconds{ std::chrono::seconds{ 1 } } / 60;
		float targetOverrunRate = 0.01f;
		float overrunTolerance = 0.05f;
		std::chrono::nanoseconds initialStep = targetTickDuration / 20;
		std::chrono::nanoseconds minStep = targetTickDuration / 1000;

		std::chrono::nanoseconds budget = targetTickDuration / 2;
		int32_t flipCount = 0;
		bool wasOverrun = false;
		bool isInitialClimb = true;
	};
}
