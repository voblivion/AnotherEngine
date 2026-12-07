#pragma once

#include <chrono>


namespace vob::aoelo
{
	struct WorldLoadBudgetContext
	{
		std::chrono::nanoseconds budget{ 0 };
	};
}
