#pragma once

#include <concepts>

namespace destiny
{
	namespace utilities
	{
		template<typename T>
		struct remove_reference_internal
		{
			using pub_Type = T;
		};

		template<typename T>
		struct remove_reference_internal<T&>
		{
			using pub_Type = T;
		};

		template<typename T>
		struct remove_reference_internal<T&&>
		{
			using pub_Type = T;
		};

		template<typename T>
		using remove_reference = typename destiny::utilities::remove_reference_internal<T>::pub_Type;

		template<typename T>
		struct is_lvalue_reference_internal
		{
			inline constexpr explicit operator bool() const noexcept
			{
				return false;
			}

			inline constexpr bool Result() const noexcept
			{
				return false;
			}
		};

		template<typename T>
		struct is_lvalue_reference_internal<T&>
		{
			inline constexpr explicit operator bool() const noexcept
			{
				return true;
			}

			inline constexpr bool Result() const noexcept
			{
				return true;
			}
		};

		template<typename T>
		inline constexpr bool is_lvalue_reference = static_cast<bool>(is_lvalue_reference_internal<T>{});

		template<typename T>
		struct is_rvalue_reference_internal
		{
			inline constexpr explicit operator bool() const noexcept
			{
				return false;
			}

			inline constexpr bool Result() const noexcept
			{
				return false;
			}
		};

		template<typename T>
		struct is_rvalue_reference_internal<T&&>
		{
			inline constexpr explicit operator bool() const noexcept
			{
				return true;
			}

			inline constexpr bool Result() const noexcept
			{
				return true;
			}
		};

		template<typename T>
		inline constexpr bool is_rvalue_reference = static_cast<bool>(is_rvalue_reference_internal<T>{});

		template<bool RESULT, typename T, typename U>
		struct conditional_internal
		{
			using pub_Type = U;
		};

		template<typename T, typename U>
		struct conditional_internal<true, T, U>
		{
			using pub_Type = T;
		};

		template<bool RESULT, typename T, typename U>
		using conditional = typename conditional_internal<RESULT, T, U>::pub_Type;

		template<typename T>
		inline constexpr T&& Forward(remove_reference<T>& value) noexcept
		{
			return static_cast<T&&>(value);
		}

		template<typename T>
		inline constexpr T&& Forward(remove_reference<T>&& value) noexcept
		{
			static_assert(!is_lvalue_reference<T>, "Forward argument is rvalue but attempted to convert to lvalue.");
			return static_cast<T&&>(value);
		}

		template<typename T>
		inline constexpr remove_reference<T>&& AsRValue(T&& value) noexcept
		{
			return static_cast<remove_reference<T>&&>(value);
		}
		
		template<typename T>
		constexpr T Clamp(const T& min, const T& max, const T& value)
		{
			if (value > max)
				return max;
			else if (value < min)
				return min;
			else
				return value;
		}

		template<typename T>
		constexpr T TwoMin(const T& first, const T& second)
		{
			if (first <= second)
				return first;
			return second;
		}

		template<typename T>
		constexpr T TwoMax(const T& first, const T& second)
		{
			if (first >= second)
				return first;
			return second;
		}
	}
}