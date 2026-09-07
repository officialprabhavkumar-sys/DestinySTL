#pragma once

#include "Destiny/Memory.h"
#include "Destiny/Utilities.h"
#include "Destiny/Optional.h"
#include "Destiny/Array.h"
#include "Destiny/Allocator.h"

#include <stdexcept>
#include <cstdint>

namespace destiny
{
	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator = DefaultAllocator>
	requires (CHUNK_SIZE > 0)
	class ChunkArray;

	namespace chunk_array_detail
	{
		template<size_t CHUNK_SIZE>
		using CHUNK_SIZE_TYPE = destiny::utilities::conditional<(CHUNK_SIZE <= UINT8_MAX), uint8_t, destiny::utilities::conditional<(CHUNK_SIZE <= UINT16_MAX), uint16_t, destiny::utilities::conditional<(CHUNK_SIZE <= UINT32_MAX), uint32_t, size_t>>>;

		template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
		class ConstChunkArrayIterator
		{
			const ChunkArray<T, CHUNK_SIZE, Allocator>* pvt_ChunkArray;
			size_t pvt_CurrentChunkIndex;
			size_t pvt_CurrentChunkSize;
			size_t pvt_CurrentIndex;

		public:
			ConstChunkArrayIterator(const ChunkArray<T, CHUNK_SIZE, Allocator>* chunk_array, size_t current_chunk_index, size_t current_chunk_size, size_t current_index)
				: pvt_ChunkArray(chunk_array), pvt_CurrentChunkIndex(current_chunk_index), pvt_CurrentChunkSize(current_chunk_size), pvt_CurrentIndex(current_index)
			{}

			const T& operator*() const noexcept;
			const T* operator->() const noexcept;

			ConstChunkArrayIterator& operator++() noexcept;
			bool operator==(const ConstChunkArrayIterator& other) const noexcept;
			bool operator!=(const ConstChunkArrayIterator& other) const noexcept;

			const ChunkArray<T, CHUNK_SIZE>* GetTargetArray() const noexcept
			{
				return pvt_ChunkArray;
			}

			size_t GetCurrentChunkIndex() const noexcept
			{
				return pvt_CurrentChunkIndex;
			}

			size_t GetCurrentChunkSize() const noexcept
			{
				return pvt_CurrentChunkSize;
			}

			size_t GetCurrentIndex() const noexcept
			{
				return pvt_CurrentIndex;
			}
		};

		template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
		class ChunkArrayIterator
		{
			ChunkArray<T, CHUNK_SIZE, Allocator>* pvt_ChunkArray;
			size_t pvt_CurrentChunkIndex;
			size_t pvt_CurrentChunkSize;
			size_t pvt_CurrentIndex;

		public:
			ChunkArrayIterator(ChunkArray<T, CHUNK_SIZE, Allocator>* chunk_array, size_t current_chunk_index, size_t current_chunk_size, size_t current_index)
				: pvt_ChunkArray(chunk_array), pvt_CurrentChunkIndex(current_chunk_index), pvt_CurrentChunkSize(current_chunk_size), pvt_CurrentIndex(current_index)
			{}

			T& operator*() noexcept;
			T* operator->() noexcept;

			ChunkArrayIterator& operator++() noexcept;
			bool operator==(const ChunkArrayIterator& other) const noexcept;
			bool operator!=(const ChunkArrayIterator& other) const noexcept;

			ChunkArray<T, CHUNK_SIZE>* GetTargetArray() noexcept
			{
				return pvt_ChunkArray;
			}

			size_t GetCurrentChunkIndex() const noexcept
			{
				return pvt_CurrentChunkIndex;
			}

			size_t GetCurrentChunkSize() const noexcept
			{
				return pvt_CurrentChunkSize;
			}

			size_t GetCurrentIndex() const noexcept
			{
				return pvt_CurrentIndex;
			}
		};
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	requires (CHUNK_SIZE > 0)
	class ChunkArray
	{
		union
		{
			[[no_unique_address]] Allocator pvt_Allocator;
		};

		DynamicArray<T*> pvt_ChunkArray;
		DynamicArray<chunk_array_detail::CHUNK_SIZE_TYPE<CHUNK_SIZE>> pvt_SizeArray;
		size_t pvt_TotalUsed; // Fast safe indexing.

		struct ChunkInfo
		{
			size_t pub_ChunkIndex;
			size_t pub_ChunkUsed;
			size_t pub_TotalElementsBeforeChunk;

			ChunkInfo(size_t chunk_index, size_t chunk_used, size_t total_elements_before_chunk)
				: pub_ChunkIndex(chunk_index), pub_ChunkUsed(chunk_used), pub_TotalElementsBeforeChunk(total_elements_before_chunk)
			{}
		};

		destiny::Optional<ChunkInfo> GetChunkIndexContainingIndex(size_t index) const noexcept
		{
			size_t total_elements_before_chunk = 0;
			size_t counter = 0;
			for (size_t i = 0; i < pvt_SizeArray.GetLen(); i++)
			{
				counter += pvt_SizeArray[i];
				if (counter > index)
					return ChunkInfo{ i, pvt_SizeArray[i], total_elements_before_chunk };
				total_elements_before_chunk = counter;
			}

			return destiny::Optional<ChunkInfo>{};
		}

		struct InsertionInfo
		{
			T* pub_Chunk;
			size_t pub_LocalInsertionIndex;

			InsertionInfo(T* chunk, size_t local_insertion_index)
				: pub_Chunk(chunk), pub_LocalInsertionIndex(local_insertion_index)
			{}
		};

		InsertionInfo PrepareChunkForInsertion(size_t index)
		{
			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();

			T* chunk = pvt_ChunkArray[chunk_info.pub_ChunkIndex];
			size_t used = pvt_SizeArray[chunk_info.pub_ChunkIndex];
			size_t local_index = index - chunk_info.pub_TotalElementsBeforeChunk;

			if (pvt_SizeArray[chunk_info.pub_ChunkIndex] == CHUNK_SIZE)
			{
				if (!(chunk_info.pub_ChunkIndex < (pvt_ChunkArray.GetUsed() - 1)) || pvt_SizeArray[chunk_info.pub_ChunkIndex + 1] == CHUNK_SIZE) // If no next chunk after the calculated chunk or the next chunk is full.
					InsertNewChunk(chunk_info.pub_ChunkIndex + 1);

				T* other_chunk = pvt_ChunkArray[chunk_info.pub_ChunkIndex + 1];
				size_t other_chunk_used = pvt_SizeArray[chunk_info.pub_ChunkIndex + 1];
				memory::MakeSpaceAtIndex<T>(other_chunk, 0, other_chunk_used);
				memory::MoveConstructAt<T>(other_chunk, chunk[CHUNK_SIZE - 1]);
				memory::DestroyAt<T>(chunk + (CHUNK_SIZE - 1));
				memory::MakeSpaceAtIndex<T>(chunk, local_index, CHUNK_SIZE - 1);
			}
			else
				memory::MakeSpaceAtIndex(chunk, local_index, used);

			return InsertionInfo{ chunk, local_index };
		}

		inline void InsertNewChunk(size_t index)
		{
			if (index > pvt_ChunkArray.GetUsed())
				throw std::out_of_range("Index out of range.");

			T* chunk = static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * CHUNK_SIZE));
			pvt_ChunkArray.Insert(index, chunk);
			pvt_SizeArray.Insert(index, 0);
		}

		inline Optional<ChunkInfo> GetFirstNonFullChunk() const noexcept // returns the last chunk's info even if every single chunk is full, even the last one.
		{
			if (pvt_TotalUsed == 0)
				return {};
			size_t chunk_index = 0;
			size_t chunk_used;
			size_t total_elements_before_chunk = 0;

			for (size_t i = 0; i < pvt_ChunkArray.GetUsed(); i++)
			{
				chunk_used = GetChunkSizeFast(chunk_index);
				if (chunk_used == CHUNK_SIZE)
				{
					chunk_index++;
					total_elements_before_chunk += chunk_used;
					continue;
				}
				break;
			}

			return ChunkInfo{ chunk_index, chunk_used, total_elements_before_chunk };
		}

		ChunkArray<T, CHUNK_SIZE>& Remove(size_t index, ChunkInfo chunk_info)  // Internal Remove method for Pop method.
		{
			size_t local_index = index - chunk_info.pub_TotalElementsBeforeChunk;
			T* chunk = pvt_ChunkArray[chunk_info.pub_ChunkIndex];
			size_t used = pvt_SizeArray[chunk_info.pub_ChunkIndex];

			if (used == 1) // Deletes the whole chunk.
			{
				memory::DestroyAt<T>(chunk);
				pvt_Allocator.Deallocate(chunk);
				pvt_ChunkArray.Remove(chunk_info.pub_ChunkIndex);
				pvt_SizeArray.Remove(chunk_info.pub_ChunkIndex);
				pvt_TotalUsed--;
				return *this;
			}

			memory::DestroyAndPack(chunk, index - chunk_info.pub_TotalElementsBeforeChunk, used);
			pvt_TotalUsed--;
			return *this;
		}

	public:
		ChunkArray(Allocator allocator = {})
			: pvt_ChunkArray(DynamicArray<T*>{}), pvt_SizeArray(DynamicArray<chunk_array_detail::CHUNK_SIZE_TYPE<CHUNK_SIZE>>{}), pvt_TotalUsed(0)
		{}

		~ChunkArray()
		{
			for (; pvt_ChunkArray.GetUsed() > 0; )
			{
				T* chunk = pvt_ChunkArray.Pop();
				size_t used = pvt_SizeArray.Pop();
				memory::DestroyRange<T>(chunk, chunk + used);
				pvt_Allocator.Deallocate(chunk);
			}
		}

		inline const T& operator[](size_t index) const
		{
			return Get(index);
		}

		inline T& operator[](size_t index)
		{
			return Get(index);
		}

		const T* GetChunk(size_t index) const
		{
			return pvt_ChunkArray.Get(index);
		}

		const T* GetChunkFast(size_t index) const
		{
			return pvt_ChunkArray[index];
		}

		T* GetChunk(size_t index)
		{
			return pvt_ChunkArray.Get(index);
		}

		T* GetChunkFast(size_t index)
		{
			return pvt_ChunkArray[index];
		}

		size_t GetChunkSize(size_t index) const
		{
			return pvt_SizeArray.Get(index);
		}

		size_t GetChunkSizeFast(size_t index) const
		{
			return pvt_SizeArray[index];
		}

		inline const T& Get(size_t index) const
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");
			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return pvt_ChunkArray[chunk_info.pub_ChunkIndex][index - chunk_info.pub_TotalElementsBeforeChunk];
		}

		inline T& Get(size_t index)
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");
			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return pvt_ChunkArray[chunk_info.pub_ChunkIndex][index - chunk_info.pub_TotalElementsBeforeChunk];
		}

		inline ChunkArray<T, CHUNK_SIZE>& Append(const T& value) // May invalidate references, pointers and iterators.
		{
			if (pvt_TotalUsed == 0)
				InsertNewChunk(pvt_ChunkArray.GetUsed()); // If no chunks are present.
			size_t chunk_used = pvt_SizeArray.Back();

			if (chunk_used == CHUNK_SIZE)
				InsertNewChunk(pvt_ChunkArray.GetUsed());
			memory::CopyConstructAt<T>(pvt_ChunkArray.Back() + pvt_SizeArray.Back(), value);
			pvt_SizeArray.Back()++;
			pvt_TotalUsed++;
			return *this;
		}

		inline ChunkArray<T, CHUNK_SIZE>& Append(utilities::remove_reference<T>&& value)  // May invalidate references, pointers and iterators.
		{
			if (pvt_TotalUsed == 0)
				InsertNewChunk(pvt_ChunkArray.GetUsed()); // If no chunks are present.
			size_t chunk_used = pvt_SizeArray.Back();

			if (chunk_used == CHUNK_SIZE)
				InsertNewChunk(pvt_ChunkArray.GetUsed());
			memory::MoveConstructAt<T>(pvt_ChunkArray.Back() + pvt_SizeArray.Back(), value);
			pvt_SizeArray.Back()++;
			pvt_TotalUsed++;
			return *this;
		}

		ChunkArray<T, CHUNK_SIZE>& Remove(size_t index)  // May invalidate references, pointers and iterators.
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			size_t local_index = index - chunk_info.pub_TotalElementsBeforeChunk;
			T* chunk = pvt_ChunkArray[chunk_info.pub_ChunkIndex];
			size_t used = pvt_SizeArray[chunk_info.pub_ChunkIndex];
			
			if (used == 1) // Deletes the whole chunk.
			{
				memory::DestroyAt<T>(chunk);
				pvt_Allocator.Deallocate(chunk);
				pvt_ChunkArray.Remove(chunk_info.pub_ChunkIndex);
				pvt_SizeArray.Remove(chunk_info.pub_ChunkIndex);
				pvt_TotalUsed--;
				return *this;
			}

			memory::DestroyAndPack(chunk, index - chunk_info.pub_TotalElementsBeforeChunk, used);
			pvt_TotalUsed--;
			return *this;
		}

		inline ChunkArray<T, CHUNK_SIZE>& Insert(size_t index, T& value)  // May invalidate references, pointers and iterators.
		{
			if (index > pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");
			if (index == pvt_TotalUsed)
				return Append(value);

			InsertionInfo insertion_info = PrepareChunkForInsertion(index);
			memory::CopyConstructAt(insertion_info.pub_Chunk + insertion_info.pub_LocalInsertionIndex, value);
			pvt_TotalUsed++;
			return *this;
		}

		inline ChunkArray<T, CHUNK_SIZE>& Insert(size_t index, utilities::remove_reference<T>&& value)  // May invalidate references, pointers and iterators.
		{
			if (index > pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");
			if (index == pvt_TotalUsed)
				return Append(value);

			InsertionInfo insertion_info = PrepareChunkForInsertion(index);
			memory::MoveConstructAt(insertion_info.pub_Chunk + insertion_info.pub_LocalInsertionIndex, value);
			pvt_TotalUsed++;
			return *this;
		}

		inline T Pop(Optional<size_t> optional_index = {})
		{
			if (pvt_TotalUsed == 0)
				throw std::runtime_error("Chunk array empty.");
			size_t index = optional_index.ValueOr(pvt_TotalUsed - 1);
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();

			T value(utilities::AsRValue(pvt_ChunkArray[chunk_info.pub_ChunkIndex][index - chunk_info.pub_TotalElementsBeforeChunk]));
			
			Remove(index, chunk_info);

			return value;
		}

		ChunkArray<T, CHUNK_SIZE>& Defragment() noexcept // In progress.
		{
			if (pvt_TotalUsed == 0)
				return *this;

			ChunkInfo chunk_info = GetFirstNonFullChunk().Value(); // Is guaranteed to have value when pvt_TotalUsed > 0.

			if (chunk_info.pub_ChunkIndex == GetTotalChunkAmount() - 1) // No defragmentation needed.
				return *this;

			size_t destination_chunk_index = chunk_info.pub_ChunkIndex;
			size_t destination_chunk_used = chunk_info.pub_ChunkUsed;

			size_t target_chunk_index = chunk_info.pub_ChunkIndex + 1;
			size_t target_chunk_used = pvt_SizeArray[target_chunk_index];
			size_t target_chunk_moved = 0; // Number of elements from the chunk that have already been moved.

			// Defragmentation.

			for (size_t packed_elements = chunk_info.pub_TotalElementsBeforeChunk + chunk_info.pub_ChunkUsed; packed_elements < pvt_TotalUsed;)
			{
				if (target_chunk_used == 0) // If target chunk (to move from) is already empty, move to next chunk and run loop again.
				{
					target_chunk_index++;
					target_chunk_used = pvt_SizeArray[target_chunk_index];
					target_chunk_moved = 0;
				}
				
				size_t to_move = target_chunk_used - target_chunk_moved;
				size_t can_move = CHUNK_SIZE - destination_chunk_used;
				size_t final_number_to_move = utilities::TwoMin(can_move, to_move);

				if (destination_chunk_index != target_chunk_index)
					memory::RelocateRange(pvt_ChunkArray[destination_chunk_index] + destination_chunk_used, pvt_ChunkArray[target_chunk_index] + target_chunk_moved, final_number_to_move);
				else
					memory::RelocateOverlappingRange(pvt_ChunkArray[destination_chunk_index] + destination_chunk_used, pvt_ChunkArray[target_chunk_index] + target_chunk_moved, final_number_to_move);

				target_chunk_moved += final_number_to_move;
				destination_chunk_used += final_number_to_move;
				packed_elements += final_number_to_move;

				pvt_SizeArray[destination_chunk_index] += final_number_to_move;
				pvt_SizeArray[target_chunk_index] -= final_number_to_move;

				if (target_chunk_moved == target_chunk_used) // If target chunk (to move) is fully moved.
				{
					target_chunk_index++;
					if (target_chunk_index < pvt_ChunkArray.GetUsed())
						target_chunk_used = pvt_SizeArray[target_chunk_index];
					target_chunk_moved = 0;
				}
				
				if (destination_chunk_used == CHUNK_SIZE) // If destination chunk (to move to) is fully filled.
				{
					destination_chunk_index++;
					if (destination_chunk_index < pvt_SizeArray.GetUsed())
						destination_chunk_used = pvt_SizeArray[destination_chunk_index];
				}
			}

			// Cleanup.

			size_t chunks_in_use = destination_chunk_used == 0 ? destination_chunk_index : destination_chunk_index + 1;

			for (; pvt_ChunkArray.GetUsed() != chunks_in_use;)
			{
				pvt_Allocator.Deallocate(pvt_ChunkArray.Pop());
				pvt_SizeArray.Pop();
			}

			return *this;
		}

		inline ChunkArray<T, CHUNK_SIZE>& DefragmentIfAboveWastePercentage(float waste_percentage) noexcept // Waste percentage example : 11.5%.
		{
			size_t allocated_space = CHUNK_SIZE * pvt_ChunkArray.GetUsed();
			size_t wasted_space = allocated_space - pvt_TotalUsed;
			double wasted_percentage = (static_cast<double>(wasted_space) / static_cast<double>(allocated_space)) * 100.0f;

			if (wasted_percentage > waste_percentage)
				return Defragment();
			return *this;
		}

		inline ChunkArray<T, CHUNK_SIZE>& ReserveMetadataBuffers(size_t amount)
		{
			pvt_ChunkArray.Reserve(amount);
			pvt_SizeArray.Reserve(amount);
			return *this;
		}

		Array<T> GetCopiedAsArray() const
		{
			Array<T> array{ pvt_TotalUsed };
			for (const T& value : *this)
			{
				array.Append(value);
			}

			return array;
		}

		DynamicArray<T> GetCopiedAsDynamicArray() const
		{
			DynamicArray<T> array{pvt_TotalUsed};
			for (const T& value : *this)
			{
				array.Append(value);
			}

			return array;
		}

		inline size_t GetUsed() const noexcept
		{
			return pvt_TotalUsed;
		}

		inline size_t GetTotalChunkAmount() const noexcept
		{
			return pvt_ChunkArray.GetUsed();
		}

		inline chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator> GetIteratorAt(size_t index) const // UB if index not present in array.
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, chunk_info.pub_ChunkIndex, pvt_SizeArray[chunk_info.pub_ChunkIndex], index - chunk_info.pub_TotalElementsBeforeChunk};
		}

		inline chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator> GetIteratorAfter(size_t index) const // UB if index not present in array.
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, chunk_info.pub_ChunkIndex, pvt_SizeArray[chunk_info.pub_ChunkIndex], (index - chunk_info.pub_TotalElementsBeforeChunk) + 1};
		}

		inline chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator> GetIteratorAt(size_t index) // UB if index not present in array.
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, chunk_info.pub_ChunkIndex, pvt_SizeArray[chunk_info.pub_ChunkIndex], index - chunk_info.pub_TotalElementsBeforeChunk};
		}

		inline chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator> GetIteratorAfter(size_t index) // UB if index not present in array.
		{
			if (index >= pvt_TotalUsed)
				throw std::out_of_range("Index out of range.");

			ChunkInfo chunk_info = GetChunkIndexContainingIndex(index).Value();
			return chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, chunk_info.pub_ChunkIndex, pvt_SizeArray[chunk_info.pub_ChunkIndex], (index - chunk_info.pub_TotalElementsBeforeChunk) + 1};
		}

		inline chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator> begin() const noexcept
		{
			return chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, static_cast<size_t>(0), pvt_ChunkArray.GetUsed() > 0 ? pvt_SizeArray[0] : static_cast<size_t>(0), static_cast<size_t>(0)};
		}

		inline chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator> end() const noexcept
		{
			return chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, pvt_ChunkArray.GetUsed() > 0 ? pvt_ChunkArray.GetUsed() - 1 : static_cast<size_t>(0), pvt_SizeArray.GetUsed() > 0 ? pvt_SizeArray.Back() : static_cast<size_t>(0), pvt_SizeArray.Back()};
		}

		inline chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator> begin() noexcept
		{
			return chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, static_cast<size_t>(0), pvt_ChunkArray.GetUsed() > 0 ? pvt_SizeArray[0] : static_cast<size_t>(0), static_cast<size_t>(0)};
		}

		inline chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator> end() noexcept
		{
			return chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>{this, pvt_ChunkArray.GetUsed() > 0 ? pvt_ChunkArray.GetUsed() - 1 : static_cast<size_t>(0), pvt_SizeArray.GetUsed() > 0 ? pvt_SizeArray.Back() : static_cast<size_t>(0), pvt_SizeArray.Back()};
		}

		size_t GetTotalMemoryUsed() const noexcept
		{
			size_t memory_used = 0;
			memory_used += sizeof(pvt_Allocator);
			memory_used += pvt_ChunkArray.GetTotalMemoryUsed();
			memory_used += pvt_SizeArray.GetTotalMemoryUsed();
			memory_used += sizeof(T) * CHUNK_SIZE * pvt_ChunkArray.GetUsed();
			memory_used += sizeof(size_t);
			return memory_used;
		}
	};

	// ConstChunkArrayIterator Implementation.

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	const T& chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator*() const noexcept
	{
		return pvt_ChunkArray->GetChunkFast(pvt_CurrentChunkIndex)[pvt_CurrentIndex];
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	const T* chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator->() const noexcept
	{
		return pvt_ChunkArray->GetChunkFast(pvt_CurrentChunkIndex) + pvt_CurrentIndex;
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>& chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator++() noexcept
	{
		pvt_CurrentIndex++;

		if (pvt_CurrentIndex >= pvt_CurrentChunkSize) // Shouldn't enter the > case but just for safety.
		{
			while (true)
			{
				if (pvt_CurrentChunkIndex < (pvt_ChunkArray->GetTotalChunkAmount() - 1))
				{
					pvt_CurrentChunkIndex++;
					pvt_CurrentIndex = 0;
					pvt_CurrentChunkSize = pvt_ChunkArray->GetChunkSizeFast(pvt_CurrentChunkIndex);
					if (pvt_CurrentChunkSize > 0)
						return *this;
				}
				else
					return *this;
			}
		}
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	bool chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator==(const ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>& other) const noexcept
	{
		return (pvt_CurrentChunkIndex == other.pvt_CurrentChunkIndex && pvt_CurrentIndex == other.pvt_CurrentIndex && pvt_ChunkArray == other.pvt_ChunkArray);
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	bool chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator!=(const ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>& other) const noexcept
	{
		return (pvt_CurrentChunkIndex != other.pvt_CurrentChunkIndex || pvt_CurrentIndex != other.pvt_CurrentIndex || pvt_ChunkArray != other.pvt_ChunkArray);
	}

	// ChunkArrayIterator Implementation.

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	T& chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator*() noexcept
	{
		return pvt_ChunkArray->GetChunkFast(pvt_CurrentChunkIndex)[pvt_CurrentIndex];
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	T* chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator->() noexcept
	{
		return pvt_ChunkArray->GetChunkFast(pvt_CurrentChunkIndex) + pvt_CurrentIndex;
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>& chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator++() noexcept
	{
		pvt_CurrentIndex++;

		if (pvt_CurrentIndex >= pvt_CurrentChunkSize) // Shouldn't enter the > case but just for safety.
		{
			while (true)
			{
				if (pvt_CurrentChunkIndex < (pvt_ChunkArray->GetTotalChunkAmount() - 1))
				{
					pvt_CurrentChunkIndex++;
					pvt_CurrentChunkSize = pvt_ChunkArray->GetChunkSizeFast(pvt_CurrentChunkIndex);
					if (pvt_CurrentChunkSize > 0)
					{
						pvt_CurrentIndex = 0;
						return *this;
					}
				}
				else
					return *this;
			}
		}

		return *this;
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	bool chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator==(const ChunkArrayIterator<T, CHUNK_SIZE, Allocator>& other) const noexcept
	{
		return (pvt_CurrentChunkIndex == other.pvt_CurrentChunkIndex && pvt_CurrentIndex == other.pvt_CurrentIndex && pvt_ChunkArray == other.pvt_ChunkArray);
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	bool chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>::operator!=(const ChunkArrayIterator<T, CHUNK_SIZE, Allocator>& other) const noexcept
	{
		return (pvt_CurrentChunkIndex != other.pvt_CurrentChunkIndex || pvt_CurrentIndex != other.pvt_CurrentIndex || pvt_ChunkArray != other.pvt_ChunkArray);
	}

	// Print Implementations.

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	inline void Print(const destiny::ChunkArray<T, CHUNK_SIZE, Allocator>& chunk_array)
	{
		std::cout << '[';
		for (auto value : chunk_array)
		{
			std::cout << value << ", ";
		}
		std::cout << "]\n";
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	inline void Print(const destiny::chunk_array_detail::ConstChunkArrayIterator<T, CHUNK_SIZE, Allocator>& iterator)
	{
		std::cout << "Current chunk index :" << iterator.GetCurrentChunkIndex() << ", " << "Current chunk size :" << static_cast<uint16_t>(iterator.GetCurrentChunkSize()) << ", " << "Current Index :" << iterator.GetCurrentIndex() << '\n';
	}

	template<typename T, size_t CHUNK_SIZE, destiny::Allocator Allocator>
	inline void Print(const destiny::chunk_array_detail::ChunkArrayIterator<T, CHUNK_SIZE, Allocator>& iterator)
	{
		std::cout << "Current chunk index :" << iterator.GetCurrentChunkIndex() << ", " << "Current chunk size :" << static_cast<uint16_t>(iterator.GetCurrentChunkSize()) << ", " << "Current Index :" << iterator.GetCurrentIndex() << '\n';
	}
}