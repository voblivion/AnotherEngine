#pragma once

#include <vob/aoe/engine/EcsWorldDataAccess.h>

#include <optional>
#include <tuple>


namespace vob::aoexc
{
	template <typename TExchangeContext, typename... TParts>
	class ImportSystem
	{
	public:
		void init(aoeng::EcsWorldDataAccessRegistrar& a_wdar)
		{
			m_exchangeCtx.init(a_wdar);
			(std::get<TParts>(m_parts).init(a_wdar), ...);
		}

		void execute(aoeng::EcsWorldDataAccessProvider const& a_wdap) const
		{
			(clearTransients(a_wdap, std::get<TParts>(m_parts)), ...);

			auto& data = *m_exchangeCtx.get(a_wdap).data;
			auto const excData = data.tryBeginLoad();
			if (excData == std::nullopt)
			{
				return;
			}

			auto const& excRegistry = *excData->first;
			auto const& excEvents = *excData->second;
			(std::get<TParts>(m_parts).execute(a_wdap, excRegistry, excEvents), ...);
			data.endLoad();
		}

	private:
		template <typename TPart>
		static void clearTransients(
			[[maybe_unused]] aoeng::EcsWorldDataAccessProvider const& a_wdap, [[maybe_unused]] TPart const& a_part)
		{
			if constexpr (requires { a_part.clearTransients(a_wdap); })
			{
				a_part.clearTransients(a_wdap);
			}
		}

		aoeng::EcsWorldContextRef<TExchangeContext> m_exchangeCtx;
		std::tuple<TParts...> m_parts;
	};
}
