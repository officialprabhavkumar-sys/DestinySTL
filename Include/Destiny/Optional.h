#pragma once

#include "Destiny/Utilities.h"
#include "Destiny/Memory.h"

namespace destiny
{
	template<typename T>
	class Optional
	{
		union
		{
			T pvt_Value;
		};

		bool pvt_Present;

	public:
		Optional() noexcept
			: pvt_Present(false)
		{}

		Optional(const destiny::Optional<T>& other)
			: pvt_Present(other.pvt_Present)
		{
			if (pvt_Present)
				memory::CopyConstructAt(&pvt_Value, other.pvt_Value);
		}

		Optional(destiny::Optional<T>&& other) noexcept
			: pvt_Present(other.pvt_Present)
		{
			if (pvt_Present)
			{
				memory::MoveConstructAt(&pvt_Value, other.pvt_Value);
				memory::DestroyAt<T>(&other.pvt_Value); // Safety.
				other.pvt_Present = false;
			}
		}

		Optional(const T& value)
			: pvt_Present(true)
		{
			memory::CopyConstructAt<T>(&pvt_Value, value);
		}

		Optional(T&& value) noexcept
			: pvt_Present(true)
		{
			memory::MoveConstructAt(&pvt_Value, value);
		}

		~Optional()
		{
			Reset();
		}

		explicit operator bool() const noexcept
		{
			return HasValue();
		}

		Optional<T>& operator=(const T& value)
		{
			if (pvt_Present)
			{
				if (&value == &pvt_Value) return *this;
				memory::DestroyAt<T>(&pvt_Value);
				pvt_Present = false; // Safety incase copy constructor throws.
			}

			memory::CopyConstructAt(&pvt_Value, value);
			pvt_Present = true;
			return *this;
		}

		Optional<T>& operator=(T&& value)
		{
			if (pvt_Present)
			{
				if (&value == &pvt_Value) return *this;
				memory::DestroyAt<T>(&pvt_Value);
				pvt_Present = false; // Safety incase move constructor throws.
			}

			memory::MoveConstructAt(&pvt_Value, value);
			pvt_Present = true;
			return *this;
		}

		Optional<T>& operator=(const Optional<T>& other)
		{
			if (&other == this) return *this;

			if (pvt_Present)
			{
				memory::DestroyAt<T>(&pvt_Value);
				pvt_Present = false; // Safety incase copy constructor throws.
			}

			if (other.pvt_Present)
			{
				memory::CopyConstructAt(&pvt_Value, other.pvt_Value);
				pvt_Present = true;
			}
			return *this;
		}

		Optional<T>& operator=(Optional<T>&& other) noexcept
		{
			if (&other == this) return *this;

			if (pvt_Present)
				memory::DestroyAt<T>(&pvt_Value);
			pvt_Present = other.pvt_Present;
			if (pvt_Present)
			{
				memory::MoveConstructAt(&pvt_Value, other.pvt_Value);
				memory::DestroyAt<T>(&other.pvt_Value); // Safety.
				other.pvt_Present = false;
			}
			return *this;
		}

		T& operator*() noexcept // Contract violation if value was not set.
		{
			return pvt_Value;
		}

		T* operator->() noexcept // Contract violation if value was not set.
		{
			return &pvt_Value;
		}
		
		bool HasValue() const noexcept
		{
			return pvt_Present;
		}

		T& Value() noexcept // Contract violation if value was not set.
		{
			return pvt_Value;
		}

		const T& Value() const noexcept // Contract violation if value was not set.
		{
			return pvt_Value;
		}

		[[nodiscard]] T Take() // Contract violation if value was not set.
		{
			T value(utilities::AsRValue(pvt_Value));
			memory::DestroyAt<T>(&pvt_Value);
			pvt_Present = false;
			return value;
		}

		[[nodiscard]] T TakeOrThrow() // Safe, throws if not present.
		{
			if (!pvt_Present) throw std::runtime_error("Value not present.");
			T value(utilities::AsRValue(pvt_Value));
			memory::DestroyAt<T>(&pvt_Value);
			pvt_Present = false;
			return value;
		}

		template<typename U>
		T ValueOr(U&& replacement) const
		{
			if (pvt_Present)
				return pvt_Value;
			return static_cast<T>(utilities::Forward<U>(replacement));
		}

		void Reset()
		{
			if (pvt_Present)
			{
				memory::DestroyAt<T>(&pvt_Value);
				pvt_Present = false;
			}
		}
	};
}