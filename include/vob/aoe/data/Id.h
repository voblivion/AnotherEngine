#pragma once

#include <cinttypes>
#include <limits>


namespace vob::aoedt
{
	using Id = std::uint64_t;

	inline constexpr Id k_invalidId = std::numeric_limits<Id>::max();
}