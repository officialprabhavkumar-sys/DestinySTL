#pragma once

#include "Destiny/Memory.h"
#include "Destiny/SharedDetail.h"
#include "Destiny/Slice.h"

#include <stdexcept>
#include <iostream>

namespace destiny
{
	template<typename T>
	class StaticArrayView;

	template<typename T>
	class ArrayView;

	template<typename T>
	class Array;

	template<typename T>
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

		template<typename T>
		[[nodiscard]] inline SliceResult<T> GetSlice(destiny::ResolvedSlice slice, T* source, destiny::Optional<size_t> additional_capacity_optional = {})
		{
			size_t slice_len = slice.Length();
			size_t new_string_len = slice_len + additional_capacity_optional.ValueOr(0);
			T* new_array = memory::AllocateUninitialized<T>(new_string_len);
			for (size_t i = 0; i < slice_len; i++)
			{
				memory::CopyConstructAt(new_array + i, source[slice.pub_Start + (slice.pub_Step * i)]);
			}

			return SliceResult<T>(new_array, slice_len, new_string_len);
		}

		template<typename T>
		void Insert(T* buffer, size_t index, const T& to_insert, size_t buffer_used)
		{
			memory::MakeSpaceAtIndex(buffer, index, buffer_used);
			memory::CopyConstructAt(buffer + index, to_insert);
		}

		template<typename T>
		void Insert(T* buffer, size_t index, utilities::remove_reference<T>&& to_insert, size_t buffer_used)
		{
			memory::MakeSpaceAtIndex(buffer, index, buffer_used);
			memory::MoveConstructAt(buffer + index, to_insert);
		}

		template<typename T>
		T Pop(T* buffer, size_t buffer_used, Optional<size_t> index_optional)
		{
			size_t index = index_optional.ValueOr(buffer_used - 1);
			if (index >= buffer_used)
				throw std::out_of_range("Index out of range.");

			T value(utilities::AsRValue(buffer[index])); // Moving the value.

			memory::DestroyAndPack(buffer, index, buffer_used);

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
		StaticArrayView(const Array<T>& array) noexcept;
		StaticArrayView(const DynamicArray<T>& array) noexcept;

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

		Array<T> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const;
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

		ArrayView(const Array<T>& array) noexcept;
		ArrayView(const DynamicArray<T>& array) noexcept;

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

		Array<T> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const;
	};

	template<typename T>
	class Array
	{
		T* pvt_Array;
		size_t pvt_Used;
		size_t pvt_Capacity;

		friend class destiny::DynamicArray<T>;

		void ReleaseArray()
		{
			memory::DestroyAndDeallocate<T>(pvt_Array, pvt_Used);
		}

		Array<T>& ClearAndCopy(const T* source, size_t to_copy)
		{
			if (pvt_Capacity < to_copy)
				throw std::out_of_range("Source exceeds target's capacity.");

			Clear();
			memory::CopyConstructRange<T>(pvt_Array, source, to_copy);
			pvt_Used = to_copy;

			return *this;
		}

	public:
		Array(size_t size)
			: pvt_Array(memory::AllocateUninitialized<T>(size)), pvt_Capacity(size), pvt_Used(0)
		{}

		Array(T* array, size_t used, size_t capacity) // Takes ownership of the buffer.
		{
			if (capacity < used)
				throw std::invalid_argument("Capacity cannot be less than used.");
			pvt_Array = array;
			pvt_Used = used;
			pvt_Capacity = capacity;
		}

		Array(const Array<T>& other)
			: pvt_Array(memory::AllocateUninitialized<T>(other.pvt_Capacity))
		{
			memory::CopyConstructRange(pvt_Array, other.pvt_Array, other.pvt_Used);
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		Array(Array<T>&& other) noexcept
			: pvt_Array(other.pvt_Array), pvt_Capacity(other.pvt_Capacity), pvt_Used(other.pvt_Used)
		{
			other.pvt_Array = nullptr;
			other.pvt_Capacity = 0;
			other.pvt_Used = 0;
		}

		Array(const DynamicArray<T>& other);
		Array(DynamicArray<T>&& other) noexcept;
			
		~Array() noexcept
		{
			ReleaseArray();
		}

		Array<T>& operator=(const StaticArrayView<T>& view)
		{
			return ClearAndCopy(view.GetStart(), view.GetLen());
		}

		Array<T>& operator=(const ArrayView<T>& view)
		{
			return ClearAndCopy(view.GetStart(), view.GetLen());
		}

		Array<T>& operator=(const Array<T>& other)
		{
			if (&other == this)
				return *this;

			return ClearAndCopy(other.GetCArray(), other.GetUsed());
		}

		Array<T>& operator=(Array<T>&& other)
		{
			if (&other == this)
				return *this;

			ReleaseArray();

			pvt_Array = other.pvt_Array;
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;

			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;

			return *this;
		}

		//Array<T>& operator=(const DynamicArray<T>& other)
		//Array<T>& operator=(DynamicArray<T>&& other) noexcept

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

		Array<T>& Clear()
		{
			memory::DestroyRange(pvt_Array, pvt_Array + pvt_Used);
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

		Array<T>& Append(const T& value)
		{
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			memory::CopyConstructAt(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		Array<T>& Append(utilities::remove_reference<T>&& value)
		{
			if (pvt_Used == pvt_Capacity)
				throw std::out_of_range("Array full.");

			memory::MoveConstructAt(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		Array<T>& Remove(size_t index)
		{
			if (index >= pvt_Used)
				throw std::out_of_range("Index out of range.");

			memory::DestroyAndPack(pvt_Array, index, pvt_Used);
			pvt_Used--;
			return *this;
		}

		Array<T>& Insert(size_t index, const T& value)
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

		Array<T>& Insert(size_t index, utilities::remove_reference<T>&& value)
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

		Array<T> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
			ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Array, additional_capacity_optional);
			return Array<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity);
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

	template<typename T>
	class DynamicArray
	{
		T* pvt_Array;
		size_t pvt_Used;
		size_t pvt_Capacity;

		friend class destiny::Array<T>;

		void ReleaseArray()
		{
			memory::DestroyAndDeallocate<T>(pvt_Array, pvt_Used);
		}

		void Resize(size_t new_capacity)
		{
			T* new_array = memory::AllocateUninitialized<T>(new_capacity);

			size_t to_move = new_capacity < pvt_Used ? new_capacity : pvt_Used;

			memory::MoveConstructRange(new_array, pvt_Array, to_move);
			memory::DestroyAndDeallocate(pvt_Array, pvt_Used);
			pvt_Array = new_array;
			pvt_Used = to_move;
			pvt_Capacity = new_capacity;
		}

		DynamicArray<T>& ClearAndCopy(T* other_buffer, size_t other_buffer_used)
		{
			if (pvt_Capacity < other_buffer_used)
			{
				T* new_array = memory::AllocateUninitialized<T>(other_buffer_used * 2);
				memory::CopyConstructRange<T>(new_array, other_buffer, other_buffer_used);
				memory::DestroyAndDeallocate<T>(pvt_Array, pvt_Used);
				pvt_Array = new_array;
				pvt_Used = other_buffer_used;
				pvt_Capacity = other_buffer_used * 2;
				return *this;
			}

			Clear();
			memory::CopyConstructRange(pvt_Array, other_buffer, other_buffer_used);
			pvt_Used = other_buffer_used;
			return *this;
		}

	public:
		DynamicArray(size_t size = 0)
			: pvt_Array(memory::AllocateUninitialized<T>(size)), pvt_Used(0), pvt_Capacity(size)
		{}

		DynamicArray(T* array, size_t used, size_t capacity)
		{
			if (capacity < used)
				throw std::invalid_argument("Capacity cannot be less than used.");
			pvt_Array = array;
			pvt_Used = used;
			pvt_Capacity = capacity;
		}

		DynamicArray(const Array<T>& other)
			: pvt_Array(memory::AllocateUninitialized<T>(other.GetCapacity()))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.GetCArray(), other.GetUsed());

			pvt_Used = other.GetUsed();
			pvt_Capacity = other.GetCapacity();
		}

		DynamicArray(Array<T>&& other) noexcept
			: pvt_Array(other.pvt_Array), pvt_Capacity(other.pvt_Capacity), pvt_Used(other.pvt_Used)
		{
			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;
		}

		DynamicArray(const DynamicArray<T>& other)
			: pvt_Array(memory::AllocateUninitialized<T>(other.pvt_Capacity))
		{
			memory::CopyConstructRange<T>(pvt_Array, other.pvt_Array, other.pvt_Used);

			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;
		}

		DynamicArray(DynamicArray<T>&& other) noexcept
			: pvt_Array(other.pvt_Array), pvt_Used(other.pvt_Used), pvt_Capacity(other.pvt_Capacity)
		{
			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;
		}

		~DynamicArray() noexcept
		{
			ReleaseArray();
		}

		DynamicArray<T>& operator=(const StaticArrayView<T>& view)
		{
			ClearAndCopy(view.GetStart(), view.GetLen());
		}

		DynamicArray<T>& operator=(const DynamicArray<T>& other)
		{
			if (&other == this)
				return *this;

			ClearAndCopy(other.pvt_Array, other.pvt_Used);
			return *this;
		}

		DynamicArray<T>& operator=(DynamicArray<T>&& other) noexcept
		{
			if (&other == this)
				return *this;

			memory::DestroyAndDeallocate<T>(pvt_Array, pvt_Used);
			pvt_Array = other.pvt_Array;
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;

			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;
			return *this;
		}

		DynamicArray<T>& operator=(const Array<T>& other)
		{
			if (&other == this)
				return *this;

			ClearAndCopy(other.pvt_Array, other.pvt_Used);
			return *this;
		}

		DynamicArray<T>& operator=(Array<T>&& other) noexcept
		{
			if (&other == this)
				return *this;

			memory::DestroyAndDeallocate<T>(pvt_Array, pvt_Used);
			pvt_Array = other.pvt_Array;
			pvt_Used = other.pvt_Used;
			pvt_Capacity = other.pvt_Capacity;

			other.pvt_Array = nullptr;
			other.pvt_Used = 0;
			other.pvt_Capacity = 0;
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

		DynamicArray<T>& Clear()
		{
			memory::DestroyRange(pvt_Array, pvt_Array + pvt_Used);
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

		DynamicArray<T>& Append(const T& value)
		{
			if (pvt_Used == pvt_Capacity)
			{
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);
			}

			memory::CopyConstructAt(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T>& Append(utilities::remove_reference<T>&& value)
		{
			if (pvt_Used == pvt_Capacity)
			{
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);
			}

			memory::MoveConstructAt(pvt_Array + pvt_Used, value);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T>& Remove(size_t index)
		{
			if (index >= pvt_Used)
				throw std::out_of_range("Index out of range.");

			memory::DestroyAndPack(pvt_Array, index, pvt_Used);
			pvt_Used--;
			return *this;
		}

		DynamicArray<T>& Insert(size_t index, const T& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");

			if (pvt_Used == pvt_Capacity)
			{
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);
			}

			ArrayDetail::Insert(pvt_Array, index, value, pvt_Used);
			pvt_Used++;
			return *this;
		}

		DynamicArray<T>& Insert(size_t index, utilities::remove_reference<T>&& value)
		{
			if (index == pvt_Used)
				return Append(value);
			if (index > pvt_Used)
				throw std::out_of_range("Index out of range.");

			if (pvt_Used == pvt_Capacity)
			{
				Resize(pvt_Capacity == 0 ? 2 : pvt_Capacity * 2);
			}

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

		DynamicArray<T>& Reserve(size_t amount)
		{
			if (pvt_Capacity >= amount)
				return *this;
			Resize(amount);
			return *this;
		}

		Array<T> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, destiny::Optional<size_t> additional_capacity_optional = {}) const
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Used);
			ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Array, additional_capacity_optional);
			return Array<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity);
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
	StaticArrayView<T>::StaticArrayView(const Array<T>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}
	
	template<typename T>
	StaticArrayView<T>::StaticArrayView(const DynamicArray<T>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	Array<T> StaticArrayView<T>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Start, additional_capacity_optional);
		return Array<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity);
	}

	// ArrayView Implementation.

	template<typename T>
	ArrayView<T>::ArrayView(const Array<T>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	ArrayView<T>::ArrayView(const DynamicArray<T>& array) noexcept
		: pvt_Start(array.GetCArray()), pvt_Length(array.GetUsed())
	{}

	template<typename T>
	Array<T> ArrayView<T>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, destiny::Optional<size_t> additional_capacity_optional) const
	{
		ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(pvt_Length);
		ArrayDetail::SliceResult<T> slice_result = ArrayDetail::GetSlice(resolved_slice, pvt_Start, additional_capacity_optional);
		return Array<T>(slice_result.pub_Array, slice_result.pub_ArrayUsed, slice_result.pub_ArrayCapacity);
	}

	// Array Implementation.

	template<typename T>
	Array<T>::Array(const DynamicArray<T>& other)
		: pvt_Array(memory::AllocateUninitialized<T>(other.GetCapacity()))
	{
		memory::CopyConstructRange(pvt_Array, other.GetCArray(), other.GetUsed());
		pvt_Used = other.GetUsed();
		pvt_Capacity = other.GetCapacity();
	}

	template<typename T>
	Array<T>::Array(DynamicArray<T>&& other) noexcept
		: pvt_Used(other.GetUsed()), pvt_Capacity(other.GetCapacity())
	{
		pvt_Array = other.ReleaseAndGetBuffer();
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

	template<typename T>
	inline void Print(const destiny::Array<T>& array) noexcept
	{
		std::cout << '[';
		for (size_t i = 0; i < array.GetUsed(); i++)
		{
			std::cout << array[i];
			if (i < (array.GetUsed() - 1)) std::cout << ", ";
		}
		std::cout << "]\n";
	}

	template<typename T>
	inline void Print(const destiny::DynamicArray<T>& array) noexcept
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