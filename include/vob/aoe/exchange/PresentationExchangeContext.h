#pragma once

#include <vob/aoe/exchange/EcsExchangeData.h>

#include <memory>


namespace vob::aoexc
{
	struct PresentationExchangeContext
	{
		std::shared_ptr<EcsExchangeData> data;
	};
}
