#pragma once

#include <type_traits>

namespace base
{
	/// <summary>
	/// Сравнивает тип на возможность копирования.
	/// </summary>
	template<typename T1>
	concept IsCopyable = std::is_copy_constructible<T1>().value;

	template<typename T1>
	concept IsMovable = std::is_move_constructible<T1>().value;

	namespace
	{
		template<typename Type1, typename Type2>
		struct IsComparableT
		{
		private:
			/*
			* ------------- <
			*/

			template<typename U1, typename U2>
			static auto GetLessStatus(int) -> decltype(std::declval<U1>() < std::declval<U2>(), std::true_type())
			{
				return std::true_type();
			}

			template<typename, typename>
			static std::false_type GetLessStatus(...) { return std::false_type(); }

			/*
			* ------------- >
			*/

			template<typename U1, typename U2>
			static auto GetGreaterStatus(int) -> decltype(std::declval<U1>() > std::declval<U2>(), std::true_type())
			{
				return std::true_type();
			}

			template<typename, typename>
			static std::false_type GetGreaterStatus(...) { return std::false_type(); }

			/*
			* ------------- ==
			*/

			template<typename U1, typename U2>
			static auto GetEqualStatus(int) -> decltype(std::declval<U1>() == std::declval<U2>(), std::true_type())
			{
				return std::true_type();
			}

			template<typename, typename>
			static std::false_type GetEqualStatus(...) { return std::false_type(); }

		public:
			static constexpr bool value = decltype(GetLessStatus<Type1, Type2>(0))::value && decltype(GetGreaterStatus<Type1, Type2>(0))::value &&
				decltype(GetEqualStatus<Type1, Type2>(0))::value;
		};
	}

	/// <summary>
	/// Сравнивает типы на возможность сравнения. true - если типы поддерживают между собой операции >, < и ==
	/// false - если одна из операций не реализована.
	/// </summary>
	template<typename Type1, typename Type2>
	concept IsComparable = IsComparableT<Type1, Type2>::value;
}
