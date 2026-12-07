#include "vob/aoe/rendering/systems/ApplyGlCommandResultsSystem.h"

#include "vob/aoe/rendering/async/GlCommandAsyncUtils.h"

#include <cstdint>
#include <vector>


namespace vob::aoegl
{
	void ApplyGlCommandResultsSystem::init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
	{
		m_glCommandResultsCtx.init(a_wdar);
		m_glCommandAsyncResultsCtx.init(a_wdar);
		m_glCommandPostingCtx.init(a_wdar);
	}

	void ApplyGlCommandResultsSystem::execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
	{
		auto const& glCommandResultsCtx = m_glCommandResultsCtx.get(a_wdap);
		auto& glCommandAsyncResultsCtx = m_glCommandAsyncResultsCtx.get(a_wdap);

		auto const firstId = static_cast<int64_t>(glCommandResultsCtx.firstId);
		auto const endId = firstId + static_cast<int64_t>(glCommandResultsCtx.results.size());
		// TODO: some day, either reuse memory or use a custom allocator
		auto appliedIds = std::vector<GlCommandId>{};
		while (static_cast<int64_t>(glCommandAsyncResultsCtx.nextAppliedId) < endId)
		{
			auto const id = static_cast<int64_t>(glCommandAsyncResultsCtx.nextAppliedId);
			auto const pendingResult = std::move(glCommandAsyncResultsCtx.pendingResults.front());
			glCommandAsyncResultsCtx.pendingResults.pop_front();
			glCommandAsyncResultsCtx.nextAppliedId = GlCommandId{ id + 1 };

			if (id < firstId)
			{
				continue;
			}

			auto const& result = glCommandResultsCtx.results[static_cast<std::size_t>(id - firstId)];
			if (!result.has_value())
			{
				continue;
			}

			pendingResult->set(*result);
			appliedIds.push_back(GlCommandId{ id });
		}

		if (!appliedIds.empty())
		{
			[[maybe_unused]] auto const releaseReceipt = postGlCommand(
				m_glCommandPostingCtx.get(a_wdap),
				glCommandAsyncResultsCtx,
				ReleaseResultsCommand{ std::move(appliedIds) });
		}
	}
}
