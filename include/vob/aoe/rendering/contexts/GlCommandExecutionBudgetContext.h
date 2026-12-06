#pragma once

#include <chrono>


namespace vob::aoegl
{
	struct GlCommandExecutionBudgetContext
	{
		std::chrono::nanoseconds budget{ 0 };
	};
}
