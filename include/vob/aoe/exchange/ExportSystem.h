#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>
#include <vob/aoe/exchange/EventPool.h>

#include <tuple>


namespace vob::aoexc
{
	template <typename TExchangeContext, typename... TParts>
	class ExportSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_exchangeCtx.init(a_wdar);
			(std::get<TParts>(m_parts).init(a_wdar), ...);
		}

		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
		{
			auto& data = *m_exchangeCtx.get(a_wdap).data;
			auto& excRegistry = data.beginStore();
			(std::get<TParts>(m_parts).execute(a_wdap, excRegistry, m_excEvents), ...);
			data.endStore(m_excEvents);
		}

	private:
		aoeng::EcsWorldContextRef<TExchangeContext> m_exchangeCtx;
		std::tuple<TParts...> m_parts;

		mutable EventPool m_excEvents;
	};
}
