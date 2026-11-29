#pragma once

#include <vob/aoe/data/Table.h>

#include <typeindex>
#include <unordered_map>


namespace vob::aoedt
{
	namespace detail
	{
		struct TableHolderBase
		{
			virtual ~TableHolderBase() = default;
		};

		template <typename TData>
		struct TableHolder
			: public TableHolderBase
		{
			explicit TableHolder(Table<TData> const& a_table)
				: m_table{ a_table }
			{}

			Table<TData> const& m_table;
		};
	}

	class Database
	{
	public:

		template <typename TData>
		void registerTable(Table<TData> const& a_table)
		{
			m_tables.try_emplace(
				typeid(TData)
				, std::make_shared<detail::TableHolder<TData>>(a_table));
		}

		template <typename TData>
		std::shared_ptr<TData const> find(Id const& a_id) const
		{
			auto const it = m_tables.find(typeid(TData));
			if (it == m_tables.end())
			{
				return nullptr;
			}

			return static_cast<detail::TableHolder<TData>&>(*it->second).m_table.find(a_id);
		}

	private:
		std::pmr::unordered_map<std::type_index, std::shared_ptr<detail::TableHolderBase>>
			m_tables;
	};
}
