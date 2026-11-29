#pragma once

#include <vob/aoe/input/GameInput.h>

#include <unordered_map>
#include <utility>
#include <vector>


namespace vob::aoein
{
	struct PresentationInputBindingContext
	{
		std::vector<std::pair<GameInputValueId, GameInputValueId>> inputValueIds;
		std::unordered_map<GameInputEventId, GameInputEventId> inputEventIds;
	};
}
