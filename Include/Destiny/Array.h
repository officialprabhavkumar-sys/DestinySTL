#pragma once

#include "Destiny/Memory.h"
#include "Destiny/SharedDetail.h"
#include "Destiny/Slice.h"
#include "Destiny/Allocator.h"

#include <stdexcept>
#include <iostream>

namespace destiny
{
	template<typename T>
	class StaticArrayView;

	template<typename T>
	class ArrayView;

	template<typename T, destiny::Allocator Allocator = DefaultAllocator>
	class Array;

	template<typename T, destiny::Allocator Allocator = DefaultAllocator>
	class DynamicArray;

	namespace ArrayDetail
	{
		template<typename T>
		struct SliceResult
		{
			T* pub_Array;
			size_t pub_ArrayUsed;
			size_t pub_ArrayCapacity;

			SliceResult(T* array, size_t array_used, size_t array_capacity)
				: pub_Array(array), pub_ArrayUsed(array_used), pub_ArrayCapacity(array_capacity)
			{}
		};

		template<typename T, destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] inline SliceResult<T> GetSlice(destiny::ResolvedSlice slice, T* source, destiny::Optional<size_t> additional_capacity_optional = {}, Allocator allocator = {})
		{
			size_t slice_len = slice.Length();
			size_t new_string_len = slice_len + additional_capacity_optional.ValueOr(0);
			T* new_array = static_cast<T*>(allocator.Allocate(sizeof(T) * new_string_len));
			for (size_t i = 0; i < slice_len; i++)
			{
				memory::CopyConstructAt<T>(new_array + i, source[slice.pub_Start + (slice.pub_Step * i)]);
			}

			return SliceResult<T>(new_array, slice_len, new_string_len);
		}

		template<typename T>
		void Insert(T* buffer, size_t index, const T& to_insert, size_t buffer_used)
		{
			memory::MakeSpaceAtIndex<T>(buffer, index, buffer_used);
			memory::CopyConstructAt<T>(buffer + index, to_insert);
		}

		template<typename T>
		void Insert(T* buffer, size_t index, utilities::remove_reference<T>&& to_insert, size_t buffer_used)
		{
			memory::MakeSpaceAtIndex<T>(buffer, index, buffer_used);
			memory::MoveConstructAt<T>(buffer + index, to_insert);
		}

		template<typename T>
		T Pop(T* buffer, size_t buffer_used, Optional<size_t> index_optional)
		{
			size_t index = index_optional.ValueOr(buffer_used - 1);
			if (index >= buffer_used)
				throw std::out_of_range("Index out of range.");

			T value(utilities::AsRValue(buffer[index])); // Moving the value.

			memory::DestroyAndPack<T>(buffer, index, buffer_used);

			return value;
		}
	}

	template<typename T>
	class StaticArrayView
	{
		const T* pvt_Start;
		size_t pvt_Length;

	public:
		StaticArrayView(const T* start, size_t length) noexcept
			: pvt_Start(start), pvt_Length(length)
		{}

		StaticArrayView(const StaticArrayView<T>& other) noexcept
			: pvt_Start(other.pvt_Start), pvt_Length(other.pvt_Length)
		{}

		StaticArrayView(const ArrayView<T>& array_view) noexcept;

		template<destiny::Allocator Allocator>
		StaticArrayView(const Array<T, Allocator>& array) noexcept;

		template<destiny::Allocator Allocator>
		StaticArrayView(const DynamicArray<T, Allocator>& array) noexcept;

		StaticArrayView<T>& operator=(const StaticArrayView<T>& other) noexcept
		{
			pvt_Start = other.pvt_Start;
			pvt_Length = other.pvt_Length;
			return *this;
		}

		const T& operator[](size_t index) const noexcept
		{
			return pvt_Start[index];
		}

		const T& Get(long long index) const
		{
			return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
		}

		const T* GetStart() const noexcept
		{
			return pvt_Start;
		}

		size_t GetLen() const noexcept
		{
			return pvt_Length;
		}

		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<T, Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, Allocator allocator = {}) const;
		template<destiny::Allocator Allocator = DefaultAllocator>
		DynamicArray<T, Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, Allocator allocator = {}) const;
	};

	template<typename T>
	class ArrayView
	{
		T* pvt_Start;
		size_t pvt_Length;

	public:
		ArrayView(T* start, size_t length) noexcept
			: pvt_Start(start), pvt_Length(length)
		{}

		ArrayView(const ArrayView& other) noexcept
			: pvt_Start(other.pvt_Start), pvt_Length(other.pvt_Length)
		{}

		template<destiny::Allocator Allocator>
		ArrayView(const Array<T, Allocator>& array) noexcept;

		template<destiny::Allocator Allocator>
		ArrayView(const DynamicArray<T, Allocator>& array) noexcept;

		ArrayView<T>& operator=(const StaticArrayView<T>& array_view) noexcept
		{
			pvt_Start = array_view.GetStart();
			pvt_Length = array_view.GetLen();
			return *this;
		}

		const T& operator[](size_t index) const noexcept
		{
			return pvt_Start[index];
		}

		T& operator[](size_t index) noexcept
		{
			return pvt_Start[index];
		}

		const T& Get(long long index) const
		{
			return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
		}

		T& Get(long long index)
		{
			return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
		}

		const T* GetStart() const noexcept
		{
			return pvt_Start;
		}

		T* GetStart() noexcept
		{
			return pvt_Start;
		}

		size_t GetLen() const noexcept
		{
			return pvt_Length;
		}

		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<T, Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, Allocator allocator = {}) const;
		template<destiny::Allocator Allocator = DefaultAllocator>
		DynamicArray<T, Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, Allocator allocator = {}) const;
	};

	template<typename T, destiny::Allocator Allocator>
	class Array
	{
		union
		{
			[[no_unique_address]] Allocator pvt_Allocator;
		};

		T* pvt_Array;
		size_t pvt_Used;
		size_t pvt_Capacity;

		friend class destiny::DynamicArray<T, Allocator>;

		void ReleaseArray()
		{
			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Allocator.Deallocate(pvt_Array);
		}

		Array<T, Allocator>& ClearAndCopy(const T* source, size_t to_copy)
		{
			if (pvt_Capacity < to_copy)
				throw std::out_of_range("Source exceeds target's capacity.");

			Clear();
			memory::CopyConstructRange<T>(pvt_Array, source, to_copy);
			pvt_Used = to_copy;

			return *this;
		}

	public:
		Array(size_t size, Allocator allocator = {})
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * size))), pvt_Capacity(size), pvt_Used(0)
		{}

		Array(T* array, size_t used, size_t capacity, Allocator allocator = {}) // Takes ownership of the buffer.
		{
			if (capacity < used)
				throw std::invalid_argument("Capacity cannot be less than used.");
			pvt_Allocator = allocator;
			pvt_Array = array;
			pvt_Used = used;
			pvt_Capacity = capacity;
		}

		Array(const Array<T, Allocator>& other)
			: pvt_Allocator(other.pvt_Allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		Array(const Array<T, Allocator>& other, Allocator allocator)
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		template<typename OtherAllocator>
		Array(const Array<T, OtherAllocator>& other, Allocator allocator = {})
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		Array(Array<T, Allocator>&& other) noexcept
			: pvt_Allocator(other.pvt_Allocator), pvt_Array(other.pvt_Array), pvt_Capacity(other.pvt_Capacity), pvt_Used(other.pvt_Used)
		{
			other.pvt_Array = nullptr;
			other.pvt_Capacity = 0;
			other.pvt_Used = 0;
		}

		Array(const DynamicArray<T, Allocator>& other);
		Array(const DynamicArray<T, Allocator>& other, Allocator allocator);

		template<typename OtherAllocator>
		Array(const DynamicArray<T, OtherAllocator>& other, Allocator allocator = {});
		Array(DynamicArray<T, Allocator>&& other) noexcept;
			
		~Array() noexcept
		{
			ReleaseArray();
		}

		Array<T, Allocator>& operator=(const StaticArrayView<T>& view)
		{
			return ClearAndCopy(view.GetStart(), view.GetLen());
		}

		Array<T, Allocator>& operator=(const ArrayView<T>& view)
		{
			return ClearAndCopy(view.GetStart(), view.GetLen());
		}

		template<typename OtherAllocator>
		Array<T, Allocator>& operator=(const Array<T, OtherAllocator>& other)
		{
			if (&other == this)
				return *this;

			return ClearAndCopy(other.GetCArray(), other.GetUsed());
		}

		Array<T, Allocator>& operator=(Array<T, Allocator>&& other) noexcept
		{
			if (&other == this)
				return *this;

			ReleaseArray();

			pvt_Allocator = other.pvt_Allocator;
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
			pvt_Array = other.ReleaseAndGetBuffer();

			return *this;
		}

		template<typename OtherAllocator>
		Array<T, Allocator>& operator=(const DynamicArray<T, OtherAllocator>& other);

		Array<T, Allocator>& operator=(DynamicArray<T, Allocator>&& other) noexcept;

		T& operator[](size_t index) noexcept
		{
			return pvt_Array[index];
		}

		const T& operator[](size_t index) const noexcept
		{
			return pvt_Array[index];
		}

		T& Get(long long index) // safe and supports negative indexing.
		{
			return pvt_Array[shared_detail::VerifyAndNormalizeIndex(index, pvt_Used)];
		}

		const T& Get(long long index) const // safe and supports negative indexing.
		{
			return pvt_Array[shared_detail::VerifyAndNormalizeIndex(index, pvt_Used)];
		}

		size_t GetUsed() const noexcept
		{
			return pvt_Used;
		}

		size_t GetLen() const noexcept
		{
			return pvt_Used;
		}

		size_t GetCapacity() const noexcept
		{
			return pvt_Capacity;
		}

		const T* GetCArray() const noexcept // May be nullptr.
		{
			return pvt_Array;
		}

		T* GetCArray() noexcept // May be nullptr.
		{
			return pvt_Array;
		}

		Allocator GetAllocator() const
		{
			return pvt_Allocator;
		}

		Array<T, Allocator>& Clear()
		{
			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Used = 0;
			return *this;
		}

		[[nodiscard]] T* ReleaseAndGetBuffer() noexcept
		{
			T* buffer = pvt_Array;
			pvt_Array = nullptr;
			pvt_Used = 0;
			pvt_Capacity = 0;
			return buffer;
		}

		Array<T, Allocator>& Append(const T& value)
		{
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			memory::CopyConstructAt<T>(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		Array<T, Allocator>& Append(utilities::remove_reference<T>&& value)
		{
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			memory::MoveConstructAt<T>(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<T, Args...>
		Array<T, Allocator>& ConstructAppend(Args&&... args)
		{
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			memory::ConstructAt<T, Args...>(pvt_Array + pvt_Used, utilities::Forward<Args>(args)...);
			pvt_Used++;
			return *this;
		}

		Array<T, Allocator>& DefaultInitializeRest() // Default initializes objects in the space left.
		{
			for (; pvt_Used != pvt_Capacity; pvt_Used++)
				memory::ConstructAt<T>(pvt_Array + pvt_Used);

			return *this;
		}

		Array<T, Allocator>& Remove(size_t index)
		{
			if (index >= pvt_Used)
				throw std::out_of_range("Index out of range.");

			memory::DestroyAndPack<T>(pvt_Array, index, pvt_Used);
			pvt_Used--;
			return *this;
		}

		Array<T, Allocator>& Insert(size_t index, const T& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");
			if (pvt_Used == pvt_Capacity)
				throw std::runtime_error("Array full.");

			ArrayDetail::Insert(pvt_Array, index, value, pvt_Used);
			pvt_Used++;
			return *this;
		}

		Array<T, Allocator>& Insert(size_t index, utilities::remove_reference<T>&& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			ArrayDetail::Insert(pvt_Array, index, utilities::AsRValue(value), pvt_Used);
			pvt_Used++;
			return *this;
		}

		T Pop(destiny::Optional<size_t> index_optional = {})
		{
			if (pvt_Used == 0)
				throw std::runtime_error("Array is empty.");

			T value = ArrayDetail::Pop(pvt_Array, pvt_Used, index_optional);
			pvt_Used--;
			return value;
		}

		template<typename OtherAllocator>
		Array<T, OtherAllocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, OtherAllocator allocator = {}) const
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
			ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice<T, OtherAllocator>(resolved_slice, pvt_Array, additional_capacity_optional, allocator);
			return Array<T, OtherAllocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
		}

		Array<T, Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const
		{
			return GetSlice<Allocator>(start_optional, stop_optional, step_optional, additional_capacity_optional, pvt_Allocator);
		}

		template<typename OtherAllocator>
		DynamicArray<T, OtherAllocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, OtherAllocator allocator = {}) const;

		DynamicArray<T, Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const;

		T& Front() noexcept // Access violation is array is empty.
		{
			return pvt_Array[0];
		}

		T& Back() noexcept // Access violation is array is empty.
		{
			return pvt_Array[pvt_Used - 1];
		}

		const T& Front() const noexcept // Access violation is array is empty.
		{
			return pvt_Array[0];
		}

		const T& Back() const noexcept // Access violation is array is empty.
		{
			return pvt_Array[pvt_Used - 1];
		}

		T* begin()
		{
			return pvt_Array;
		}

		T* end()
		{
			return pvt_Array + pvt_Used;
		}

		const T* begin() const
		{
			return pvt_Array;
		}

		const T* end() const
		{
			return pvt_Array + pvt_Used;
		}

		size_t GetTotalMemoryUsed() const noexcept
		{
			size_t memory_used = 0;
			memory_used += sizeof(T*);
			memory_used += sizeof(T) * pvt_Capacity;
			memory_used += sizeof(size_t) * 2;
			return memory_used;
		}
	};

	template<typename T, destiny::Allocator Allocator>
	class DynamicArray
	{
		union
		{
			[[no_unique_address]] Allocator pvt_Allocator;
		};

		T* pvt_Array;
		size_t pvt_Used;
		size_t pvt_Capacity;

		friend class destiny::Array<T, Allocator>;

		void ReleaseArray()
		{
			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Allocator.Deallocate(pvt_Array);
		}

		void Resize(size_t new_capacity)
		{
			T* new_array = static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * new_capacity));

			size_t to_move = new_capacity < pvt_Used ? new_capacity : pvt_Used;

			memory::RelocateRange<T>(new_array, pvt_Array, to_move);
			memory::DestroyRange<T>(pvt_Array + to_move, pvt_Array + pvt_Used);
			pvt_Allocator.Deallocate(pvt_Array);

			pvt_Array = new_array;
			pvt_Used = to_move;
			pvt_Capacity = new_capacity;
		}

		DynamicArray<T, Allocator>& ClearAndCopy(const T* other_buffer, size_t other_buffer_used)
		{
			if (pvt_Capacity < other_buffer_used)
			{
				T* new_array = static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * (other_buffer_used * 2)));
				memory::CopyConstructRange<T>(new_array, other_buffer, other_buffer_used);
				memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
				pvt_Allocator.Deallocate(pvt_Array);
				pvt_Array = new_array;
				pvt_Used = other_buffer_used;
				pvt_Capacity = other_buffer_used * 2;
				return *this;
			}

			Clear();
			memory::CopyConstructRange<T>(pvt_Array, other_buffer, other_buffer_used);
			pvt_Used = other_buffer_used;
			return *this;
		}

	public:
		DynamicArray(size_t size = 0, Allocator allocator = {})
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * size))), pvt_Used(0), pvt_Capacity(size)
		{}

		DynamicArray(T* array, size_t used, size_t capacity, Allocator allocator = {}) // Takes ownership of buffer.
			: pvt_Allocator(allocator)
		{
			if (capacity < used)
				throw std::invalid_argument("Capacity cannot be less than used.");
			pvt_Array = array;
			pvt_Used = used;
			pvt_Capacity = capacity;
		}

		DynamicArray(const Array<T, Allocator>& other)
			: pvt_Allocator(other.GetAllocator()), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.GetCapacity())))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.GetCArray(), other.GetUsed());
			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
		}

		DynamicArray(const Array<T, Allocator>& other, Allocator allocator)
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.GetCapacity())))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.GetCArray(), other.GetUsed());
			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
		}

		template<typename OtherAllocator>
		DynamicArray(const Array<T, OtherAllocator>& other, Allocator allocator = {})
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * other.GetCapacity())))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.GetCArray(), other.GetUsed());
			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
		}

		DynamicArray(Array<T, Allocator>&& other) noexcept
			: pvt_Allocator(other.GetAllocator())
		{
			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
			pvt_Array = other.ReleaseAndGetBuffer();
		}

		DynamicArray(const DynamicArray<T, Allocator>& other)
			: pvt_Allocator(other.pvt_Allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		DynamicArray(const DynamicArray<T, Allocator>& other, Allocator allocator)
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		template<typename OtherAllocator>
		DynamicArray(const DynamicArray<T, OtherAllocator>& other, Allocator allocator = {})
			: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.pvt_Capacity)))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		DynamicArray(DynamicArray<T, Allocator>&& other) noexcept
			: pvt_Allocator(other.pvt_Allocator), pvt_Array(other.pvt_Array), pvt_Used(other.pvt_Used), pvt_Capacity(other.pvt_Capacity)
		{
			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;
		}

		~DynamicArray() noexcept
		{
			ReleaseArray();
		}

		DynamicArray<T, Allocator>& operator=(const StaticArrayView<T>& view)
		{
			return ClearAndCopy(view.GetStart(), view.GetLen());
		}

		DynamicArray<T, Allocator>& operator=(const DynamicArray<T, Allocator>& other)
		{
			if (&other == this)
				return *this;

			return ClearAndCopy(other.pvt_Array, other.pvt_Used);
		}

		template<typename OtherAllocator>
		DynamicArray<T, Allocator>& operator=(const DynamicArray<T, OtherAllocator>& other)
		{
			if (&other == this)
				return *this;

			return ClearAndCopy(other.pvt_Array, other.pvt_Used);
		}

		DynamicArray<T, Allocator>& operator=(DynamicArray<T, Allocator>&& other) noexcept
		{
			if (&other == this)
				return *this;

			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Allocator.Deallocate(pvt_Array);
			pvt_Allocator = other.pvt_Allocator;
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
			pvt_Array = other.ReleaseAndGetBuffer();
			return *this;
		}

		template<typename OtherAllocator>
		DynamicArray<T, Allocator>& operator=(const Array<T, OtherAllocator>& other)
		{
			ClearAndCopy(other.pvt_Array, other.pvt_Used);
			return *this;
		}

		DynamicArray<T, Allocator>& operator=(Array<T, Allocator>&& other) noexcept
		{
			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Allocator.Deallocate(pvt_Array);
			pvt_Allocator = other.GetAllocator();
			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
			pvt_Array = other.ReleaseAndGetBuffer();
			return *this;
		}

		T& operator[](size_t index) noexcept
		{
			return pvt_Array[index];
		}

		const T& operator[](size_t index) const noexcept
		{
			return pvt_Array[index];
		}

		T& Get(long long index) // safe and supports negative indexing.
		{
			return pvt_Array[shared_detail::VerifyAndNormalizeIndex(index, pvt_Used)];
		}

		const T& Get(long long index) const // safe and supports negative indexing.
		{
			return pvt_Array[shared_detail::VerifyAndNormalizeIndex(index, pvt_Used)];
		}

		size_t GetUsed() const noexcept
		{
			return pvt_Used;
		}

		size_t GetLen() const noexcept
		{
			return pvt_Used;
		}

		size_t GetCapacity() const noexcept
		{
			return pvt_Capacity;
		}

		const T* GetCArray() const noexcept // May be nullptr.
		{
			return pvt_Array;
		}

		T* GetCArray() noexcept // May be nullptr.
		{
			return pvt_Array;
		}

		Allocator GetAllocator() const noexcept
		{
			return pvt_Allocator;
		}

		DynamicArray<T, Allocator>& Clear()
		{
			memory::DestroyRange<T>(pvt_Array, pvt_Array + pvt_Used);
			pvt_Used = 0;
			return *this;
		}

		[[nodiscard]] T* ReleaseAndGetBuffer() noexcept
		{
			T* buffer = pvt_Array;
			pvt_Array = nullptr;
			pvt_Used = 0;
			pvt_Capacity = 0;
			return buffer;
		}
		
		DynamicArray<T, Allocator>& Flush() // Destroys all objects and frees buffer.
		{
			Resize(0);
			return *this;
		}

		DynamicArray<T, Allocator>& Append(const T& value)
		{
			if (pvt_Used == pvt_Capacity)
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);

			memory::CopyConstructAt<T>(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T, Allocator>& Append(utilities::remove_reference<T>&& value)
		{
			if (pvt_Used == pvt_Capacity)
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);

			memory::MoveConstructAt<T>(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<T, Args...>
		DynamicArray<T, Allocator>& ConstructAppend(Args&&... args)
		{
			if (pvt_Used == pvt_Capacity)
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);

			memory::ConstructAt<T, Args...>(pvt_Array + pvt_Used, utilities::Forward<Args>(args)...);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T, Allocator>& DefaultInitializeRest() // Default initializes objects in the space left.
		{
			for (; pvt_Used != pvt_Capacity; pvt_Used++)
				memory::ConstructAt<T>(pvt_Array + pvt_Used);

			return *this;
		}

		DynamicArray<T, Allocator>& Remove(size_t index)
		{
			if (index >= pvt_Used)
				throw std::out_of_range("Index out of range.");

			memory::DestroyAndPack<T>(pvt_Array, index, pvt_Used);
			pvt_Used--;
			return *this;
		}

		DynamicArray<T, Allocator>& Insert(size_t index, const T& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");

			if (pvt_Used == pvt_Capacity)
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);

			ArrayDetail::Insert(pvt_Array, index, value, pvt_Used);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T, Allocator>& Insert(size_t index, utilities::remove_reference<T>&& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");

			if (pvt_Used == pvt_Capacity)
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);

			ArrayDetail::Insert(pvt_Array, index, utilities::AsRValue(value), pvt_Used);
			pvt_Used++;
			return *this;
		}

		T Pop(destiny::Optional<size_t> index_optional = {})
		{
			if (pvt_Used == 0)
				throw std::out_of_range("Array is empty.");

			T value = ArrayDetail::Pop(pvt_Array, pvt_Used, index_optional);
			pvt_Used--;
			return value;
		}

		DynamicArray<T, Allocator>& Reserve(size_t amount)
		{
			if (pvt_Capacity >= amount)
				return *this;

			Resize(amount);
			return *this;
		}

		DynamicArray<T, Allocator>& ShrinkToFit()
		{
			if (pvt_Capacity == pvt_Used)
				return *this;

			Resize(pvt_Used);
			return *this;
		}

		template<typename OtherAllocator = Allocator>
		Array<T, OtherAllocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, OtherAllocator allocator = {}) const
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
			ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice<T, OtherAllocator>(resolved_slice, pvt_Array, additional_capacity_optional, allocator);
			return Array<T, OtherAllocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
		}

		Array<T, Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const
		{
			return GetSlice<Allocator>(start_optional, stop_optional, step_optional, additional_capacity_optional, pvt_Allocator);
		}

		template<typename OtherAllocator = Allocator>
		DynamicArray<T, OtherAllocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}, OtherAllocator allocator = {}) const
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
			ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Array, additional_capacity_optional, allocator);
			return DynamicArray<T, OtherAllocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
		}

		DynamicArray<T, Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const
		{
			return GetDynamicSlice<Allocator>(start_optional, stop_optional, step_optional, additional_capacity_optional, pvt_Allocator);
		}

		T& Front() noexcept // Access violation is array is empty.
		{
			return pvt_Array[0];
		}

		T& Back() noexcept // Access violation is array is empty.
		{
			return pvt_Array[pvt_Used - 1];
		}

		const T& Front() const noexcept // Access violation is array is empty.
		{
			return pvt_Array[0];
		}

		const T& Back() const noexcept // Access violation is array is empty.
		{
			return pvt_Array[pvt_Used - 1];
		}

		T* begin()
		{
			return pvt_Array;
		}

		T* end()
		{
			return pvt_Array + pvt_Used;
		}

		const T* begin() const
		{
			return pvt_Array;
		}

		const T* end() const
		{
			return pvt_Array + pvt_Used;
		}

		size_t GetTotalMemoryUsed() const noexcept
		{
			size_t memory_used = 0;
			memory_used += sizeof(T*);
			memory_used += sizeof(T) * pvt_Capacity;
			memory_used += sizeof(size_t) * 2;
			return memory_used;
		}
	};

	// StaticArrayView Implementation.

	template<typename T>
	StaticArrayView<T>::StaticArrayView(const ArrayView<T>& view) noexcept
		: pvt_Start(view.GetStart()), pvt_Length(view.GetLen())
	{}

	template<typename T>
	template<destiny::Allocator Allocator>
	StaticArrayView<T>::StaticArrayView(const Array<T, Allocator>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}
	
	template<typename T>
	template<destiny::Allocator Allocator>
	StaticArrayView<T>::StaticArrayView(const DynamicArray<T, Allocator>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	template<destiny::Allocator Allocator>
	Array<T, Allocator> StaticArrayView<T>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional, Allocator allocator) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Start, additional_capacity_optional, allocator);
		return Array<T, Allocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
	}

	template<typename T>
	template<destiny::Allocator Allocator>
	DynamicArray<T, Allocator> StaticArrayView<T>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional, Allocator allocator) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice<T, Allocator>(resolved_slice, pvt_Start, additional_capacity_optional, allocator);
		return DynamicArray<T, Allocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
	}

	// ArrayView Implementation.

	template<typename T>
	template<destiny::Allocator Allocator>
	ArrayView<T>::ArrayView(const Array<T, Allocator>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	template<destiny::Allocator Allocator>
	ArrayView<T>::ArrayView(const DynamicArray<T, Allocator>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	template<destiny::Allocator Allocator>
	Array<T, Allocator> ArrayView<T>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional, Allocator allocator) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Start, additional_capacity_optional, allocator);
		return Array<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
	}

	template<typename T>
	template<destiny::Allocator Allocator>
	DynamicArray<T, Allocator> ArrayView<T>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional, Allocator allocator) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Start, additional_capacity_optional, allocator);
		return DynamicArray<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
	}

	// Array Implementation.

	template<typename T, destiny::Allocator Allocator>
	Array<T, Allocator>::Array(const DynamicArray<T, Allocator>& other)
		: pvt_Allocator(other.GetAllocator()), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.GetCapacity())))
	{
		memory::CopyConstructRange(pvt_Array, other.GetCArray(), other.GetUsed());
		pvt_Used = other.GetUsed();
		pvt_Capacity = other.GetCapacity();
	}

	template<typename T, destiny::Allocator Allocator>
	Array<T, Allocator>::Array(const DynamicArray<T, Allocator>& other, Allocator allocator)
		: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T)* other.GetCapacity())))
	{
		memory::CopyConstructRange(pvt_Array, other.GetCArray(), other.GetUsed());
		pvt_Used = other.GetUsed();
		pvt_Capacity = other.GetCapacity();
	}

	template<typename T, destiny::Allocator Allocator>
	template<typename OtherAllocator>
	Array<T, Allocator>::Array(const DynamicArray<T, OtherAllocator>& other, Allocator allocator)
		: pvt_Allocator(allocator), pvt_Array(static_cast<T*>(pvt_Allocator.Allocate(sizeof(T) * other.GetCapacity())))
	{
		memory::CopyConstructRange(pvt_Array, other.GetCArray(), other.GetUsed());
		pvt_Used = other.GetUsed();
		pvt_Capacity = other.GetCapacity();
	}

	template<typename T, destiny::Allocator Allocator>
	Array<T, Allocator>::Array(DynamicArray<T, Allocator>&& other) noexcept
		: pvt_Allocator(other.GetAllocator()), pvt_Used(other.GetUsed()), pvt_Capacity(other.GetCapacity())
	{
		pvt_Array = other.ReleaseAndGetBuffer();
	}

	template<typename T, destiny::Allocator Allocator>
	template<typename OtherAllocator>
	Array<T, Allocator>& Array<T, Allocator>::operator=(const DynamicArray<T, OtherAllocator>& other)
	{
		return ClearAndCopy(other.GetCArray(), other.GetUsed());
	}

	template<typename T, destiny::Allocator Allocator>
	Array<T, Allocator>& Array<T, Allocator>::operator=(DynamicArray<T, Allocator>&& other) noexcept
	{
		ReleaseArray();
		pvt_Allocator = other.GetAllocator();
		pvt_Used = other.GetUsed();
		pvt_Capacity = other.GetCapacity();
		pvt_Array = other.ReleaseAndGetBuffer();
		return *this;
	}

	template<typename T, destiny::Allocator Allocator>
	template<typename OtherAllocator>
	DynamicArray<T, OtherAllocator> Array<T, Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional, OtherAllocator allocator) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Array, additional_capacity_optional, allocator);
		return DynamicArray<T, OtherAllocator>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity, allocator);
	}

	template<typename T, destiny::Allocator Allocator>
	DynamicArray<T, Allocator> Array<T, Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional) const
	{
		return GetDynamicSlice<Allocator>(start_optional, stop_optional, step_optional, additional_capacity_optional, pvt_Allocator);
	}

	// Print Implementation.

	template<typename T>
	inline void Print(const destiny::StaticArrayView<T>& array_view) noexcept
	{
		std::cout << '[';
		for (size_t i = 0; i < array_view.GetLen(); i++)
		{
			std::cout << array_view[i];
			if (i < (array_view.GetLen() - 1)) std::cout << ", ";
		}
		std::cout << "]\n";
	}

	template<typename T>
	inline void Print(const destiny::ArrayView<T>& array) noexcept
	{
		std::cout << '[';
		for (size_t i = 0; i < array.GetLen(); i++)
		{
			std::cout << array[i];
			if (i < (array.GetLen() - 1)) std::cout << ", ";
		}
		std::cout << "]\n";
	}

	template<typename T, destiny::Allocator Allocator>
	inline void Print(const destiny::Array<T, Allocator>& array) noexcept
	{
		std::cout << '[';
		for (size_t i = 0; i < array.GetUsed(); i++)
		{
			std::cout << array[i];
			if (i < (array.GetUsed() - 1)) std::cout << ", ";
		}
		std::cout << "]\n";
	}

	template<typename T, destiny::Allocator Allocator>
	inline void Print(const destiny::DynamicArray<T, Allocator>& array) noexcept
	{
		std::cout << '[';
		for (size_t i = 0; i < array.GetUsed(); i++)
		{
			std::cout << array[i];
			if (i < (array.GetUsed() - 1)) std::cout << ", ";
		}
		std::cout << "]\n";
	}
}