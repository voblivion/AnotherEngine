#pragma once

#include <vob/aoe/rendering/GraphicTypes.h>

#include <string>
#include <vector>


namespace vob::aoegl
{
	struct ProgramCreateInfo
	{
		struct Stage
		{
			GraphicEnum type = 0;
			std::string source;
		};

		std::vector<Stage> stages;
	};
}
