#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>


namespace vob::aoexc
{
	class AssignmentCopier
	{
	public:
		void init([[maybe_unused]] aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
		}

		template <typename TData>
		void operator()(
			[[maybe_unused]] aoeng::EcsWorldDataAccessProvider const& a_wdap,
			TData const& a_source,
			TData& a_target) const
		{
			a_target = a_source;
		}
	};
}
