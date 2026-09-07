#pragma once

#include "Destiny/Utilities.h"

#include <concepts>
#include <stdexcept>
#include <cstring>

namespace destiny
{
	namespace memory
	{
		inline bool AddressInRange(void* point, void* inclusive_min, void* exclusive_max) noexcept // All addresses must be of the same main allocated space.
		{
			return point >= inclusive_min && point < exclusive_max;
		}

		[[nodiscard]] inline void* AllocateRaw(size_t no_of_bytes)
		{
			return ::operator new(no_of_bytes);
		}

		inline void DeallocateRaw(void* buffer) noexcept // Deallocate memory allocated using destiny::memory::AllocateRaw.
		{
			::operator delete(buffer);
		}

		template<typename T>
		[[nodiscard]] inline T* AllocateUninitialized(size_t no_of_objects) // Allocates raw memory for the given no_of_objects but doesn't construct them.
		{
			return static_cast<T*>(AllocateRaw(sizeof(T) * no_of_objects));
		}

		template<typename T, typename... Args>
		requires std::constructible_from<T, Args...>
		inline constexpr void ConstructAt(void* buffer, Args&&... args)
		{
			new(buffer) T(destiny::utilities::Forward<Args>(args)...);
		}

		template<typename T>
		inline void DestroyAt(T* object_ptr) // Destroys object constructed at given pointer using destiny::memory::ConstructAt. Must point to live object. UB if not live.
		{
			object_ptr->~T();
		}

		template<typename T>
		inline void DestroyRange(T* start, T* end) // Destroys objects constructed at buffer from start to end using destiny::memory::ConstructAt. Must contain live objects. UB if not live.
		{
			if constexpr (std::is_trivially_destructible_v<T>) return;

			while (start != end)
			{
				DestroyAt<T>(start);
				start++;
			}
		}

		template<typename T>
		inline void DestroyAndDeallocate(T* buffer, size_t no_of_objects)
		{
			DestroyRange<T>(buffer, buffer + no_of_objects);
			DeallocateRaw(buffer);
		}

		template<typename T>
		inline void CopyConstructAt(T* buffer, const T& to_copy) // Object type must have copy constructor.
		{
			new(buffer) T(to_copy);
		}

		template<typename T>
		inline void MoveConstructAt(T* buffer, T& to_move) // Object type must have move construct or copy constructor.
		{
			new(buffer) T(static_cast<T&&>(to_move));
		}

		template<typename T>
		inline void CopyConstructRange(T* target, const T* source, size_t no_of_objects)
		{
			if constexpr (std::is_trivially_copyable_v<T>)
			{
				std::memcpy(target, source, sizeof(T) * no_of_objects);
			}
			else
			{
				for (size_t i = 0; i < no_of_objects; i++)
				{
					CopyConstructAt<T>(target + i, source[i]);
				}
			}
		}

		template<typename T>
		inline void MoveConstructRange(T* target, T* source, size_t no_of_objects)
		{
			for (size_t i = 0; i < no_of_objects; i++)
			{
				MoveConstructAt<T>(target + i, source[i]);
			}
		}

		template<typename T>
		inline void RelocateRange(T* target, T* source, size_t no_of_objects) // Ranges must not overlap.
		{
			if constexpr (std::is_trivially_copyable_v<T>)
			{
				std::memcpy(target, source, sizeof(T) * no_of_objects);
			}
			else
			{
				for (size_t i = 0; i < no_of_objects; i++)
				{
					MoveConstructAt(target + i, source[i]);
					DestroyAt(source + i);
				}
			}
		}

		template<typename T>
		inline void RelocateOverlappingRange(T* target, T* source, size_t no_of_objects) // target and source must refer into the same allocated array.
		{
			if (target == source)
				return;
			if constexpr (std::is_trivially_copyable_v<T>)
			{
				std::memmove(target, source, sizeof(T) * no_of_objects);
			}
			else
			{
				if (target < source) // if : buffer = [_, _, 0, 1, 2, 3, 4, _, _, _], target = buffer start, source = buffer start + 2, no_of_objects = 5.
				{
					for (size_t i = 0; i < no_of_objects; i++)
					{
						MoveConstructAt(target + i, source[i]);
						DestroyAt<T>(source + i);
					}
					return;
				}
				//if : buffer = [0, 1, 2, 3, 4, _, _, _], target = buffer start + 1, source = buffer start, no_of_objects = 5.
				for (size_t i = 0; i < no_of_objects; i++)
				{
					size_t to_move_index_offset = no_of_objects - (i + 1);
					MoveConstructAt(target + to_move_index_offset, source[to_move_index_offset]);
					DestroyAt<T>(source + to_move_index_offset);
				}
			}
		}

		template<typename T>
		inline void MakeSpaceAtIndex(T* buffer, size_t index, size_t buffer_used)
		{
			size_t to_move = buffer_used - index;
			if constexpr (std::is_trivially_copyable_v<T>)
			{
				std::memmove(buffer + index + 1, buffer + index, sizeof(T) * to_move);
			}
			else
			{
				for (size_t i = 0; i < to_move; i++)
				{
					size_t to_move_index = (buffer_used - (i + 1));
					memory::MoveConstructAt(buffer + (buffer_used - i), buffer[to_move_index]);
					memory::DestroyAt<T>(buffer + to_move_index); // Safety in case of object being unsafe to use after moving.
				}
			}
		}

		template<typename T>
		inline void DestroyAndPack(T* buffer, size_t index, size_t buffer_used)
		{
			if (index >= buffer_used) throw std::out_of_range("Index out of range.");

			DestroyAt(buffer + index);

			if constexpr (std::is_trivially_copyable_v<T>)
			{
				std::memmove(buffer + index, buffer + index + 1, sizeof(T) * (buffer_used - index - 1));
			}
			else
			{
				buffer_used--; // Lowers buffer_used to the index of the last active object.
				for (; index < buffer_used; index++)
				{
					MoveConstructAt<T>(buffer + index, buffer[index + 1]);
					DestroyAt<T>(buffer + index + 1); // Safety in case of object being unsafe to use after moving.
				}
			}
		}
	}
}