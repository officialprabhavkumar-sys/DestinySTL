#pragma once

#include "Destiny/Memory.h"

namespace destiny
{
	template<typename T>
	concept Allocator = requires(T allocator, size_t size, void* ptr)
	{
		allocator.Allocate(size);
		allocator.Deallocate(ptr);
	};

	class DefaultAllocator
	{
	public:
		[[nodiscard]] inline void* Allocate(size_t no_of_bytes)
		{
			return memory::AllocateRaw(no_of_bytes);
		}

		template<typename T>
		[[nodiscard]] inline T* AllocateUninitialized(size_t no_of_objects)
		{
			return memory::AllocateUninitialized<T>(no_of_objects);
		}

		inline void Deallocate(void* buffer) noexcept
		{
			memory::DeallocateRaw(buffer);
		}
	};
}