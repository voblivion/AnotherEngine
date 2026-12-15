#pragma once

#include <entt/entt.hpp>


namespace vob::aoecs
{
	struct OwnerComponent
	{
		entt::entity owner = entt::null;
	};
}
