#pragma once

#include "Destiny/Optional.h"
#include "Destiny/Utilities.h"
#include "Destiny/Slice.h"
#include "Destiny/Array.h"
#include "Destiny/Allocator.h"

#include <cstring>
#include <iostream>
#include <stdexcept>

namespace destiny
{
	static char NULL_STRING[] = "";

	class StaticStringView;

	class StringView;

	template<destiny::Allocator Allocator = destiny::DefaultAllocator>
	class String;

	template<destiny::Allocator Allocator = destiny::DefaultAllocator>
	class DynamicString;

	void Print(const StaticStringView& view) noexcept;

	namespace string_detail
	{
		bool Equals(const char* first, size_t first_len, const char* second, size_t second_len) noexcept;
		bool LessThan(const char* first, size_t first_len, const char* second, size_t second_len) noexcept;
		bool MoreThan(const char* first, size_t first_len, const char* second, size_t second_len) noexcept;
		bool LessThanOrEqual(const char* first, size_t first_len, const char* second, size_t second_len) noexcept;
		bool MoreThanOrEqual(const char* first, size_t first_len, const char* second, size_t second_len) noexcept;

		size_t FindStringLen(const char* string) noexcept;

		struct CopyResult
		{
			char* pub_String;
			size_t pub_StringLen;

			CopyResult(char* string, size_t length) noexcept
				: pub_String(string), pub_StringLen(length)
			{}
		};

		template<destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] CopyResult CopyAndGetLen(const char* string, Allocator allocator = {});

		template<destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] char* CopyAndGet(const char* string, size_t string_len, Allocator allocator = {});

		template<destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] const char* MakeCopyOf(const char* string, Allocator allocator = {});

		template<destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] char* Concatenate(const char* first, size_t first_len, const char* second, size_t second_len, Allocator allocator = {}, Optional<size_t> extra = {});

		Optional<size_t> Find(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> FindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len, Allocator allocator = {}) noexcept;

		Optional<size_t> ReverseFind(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> RFindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len, Allocator allocator = {}) noexcept;

		size_t Count(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		bool StartsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		bool EndsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		struct SliceResult
		{
			char* pub_String;
			size_t pub_StringLen;

			SliceResult(char* string, size_t string_len)
				: pub_String(string), pub_StringLen(string_len)
			{}
		};

		template<destiny::Allocator Allocator = DefaultAllocator>
		[[nodiscard]] SliceResult GetSlice(const char* string, size_t string_len, destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator = {});

		struct SliceViewResult
		{
			const char* pub_Start;
			size_t pub_AccessLimit;

			SliceViewResult(const char* start, size_t access_limit)
				: pub_Start(start), pub_AccessLimit(access_limit)
			{}
		};

		SliceViewResult GetAccessAndStartFor(const char* string, size_t string_len, destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) noexcept;

		SliceViewResult GetAccessAndStartForTrimmedView(const char* string, size_t string_len) noexcept;
		SliceViewResult GetAccessAndStartForLTrimmedView(const char* string, size_t string_len) noexcept;
		SliceViewResult GetAccessAndStartForRTrimmedView(const char* string, size_t string_len) noexcept;

		SliceViewResult GetAccessAndStartAfterFirstMatch(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;
		SliceViewResult GetAccessAndStartAfterLastMatch(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;
	}

	class StaticStringView
	{
		const char* pvt_Start;
		size_t pvt_Length;

	public:
		StaticStringView(const char* start) noexcept;
		StaticStringView(const char* string, size_t length) noexcept;
		StaticStringView(const StaticStringView& other) noexcept;
		StaticStringView(const StringView& string_view) noexcept;

		template<destiny::Allocator Allocator>
		StaticStringView(const String<Allocator>& string) noexcept;
		template<destiny::Allocator Allocator>
		StaticStringView(const DynamicString<Allocator>& string) noexcept;

		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		Optional<size_t> Find(const StaticStringView& string_view) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;

		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> FindAll(const StaticStringView& string_view, Allocator allocator = {}) const noexcept;
		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> RFindAll(const StaticStringView& string_view, Allocator allocator = {}) const noexcept;

		size_t Count(const StaticStringView& string_view) const noexcept;

		bool StartsWith(const StaticStringView& string_view) const noexcept;

		bool EndsWith(const StaticStringView& string_view) const noexcept;

		bool Contains(const StaticStringView& string_view) const noexcept;

		explicit  operator bool() const noexcept;

		bool IsEmpty() const noexcept;

		const char* GetStart() const noexcept;
		const char* GetCString() const noexcept;

		size_t GetLen() const noexcept;

		const char& Get(long long index) const; // safe and supports negative indexing.

		template<destiny::Allocator Allocator = DefaultAllocator>
		String<Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, Allocator allocator = {}) const;
		template<destiny::Allocator Allocator = DefaultAllocator>
		DynamicString<Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, Allocator allocator = {}) const;

		StaticStringView GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetBeforeLastStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterLastStatic(const StaticStringView& string_view) const noexcept;

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		StaticStringView GetStaticTrimmedView() const noexcept;
		StaticStringView GetStaticLTrimmedView() const noexcept;
		StaticStringView GetStaticRTrimmedView() const noexcept;

		const char& Front() const noexcept;
		const char& Back() const noexcept;

		const char* begin() const noexcept;
		const char* end() const noexcept;
	};

	class StringView
	{
		char* pvt_Start;
		size_t pvt_Length;

	public:
		StringView(char* start) noexcept;
		StringView(char* start, size_t length) noexcept;
		
		template<destiny::Allocator Allocator>
		StringView(const String<Allocator>& string) noexcept;
		template<destiny::Allocator Allocator>
		StringView(const DynamicString<Allocator>& string) noexcept;

		char& operator[](size_t index) noexcept; //fast.
		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		Optional<size_t> Find(const StaticStringView& string_view) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;
		
		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> FindAll(const StaticStringView& string_view, Allocator allocator = {}) const noexcept;
		template<destiny::Allocator Allocator = DefaultAllocator>
		Array<size_t, Allocator> RFindAll(const StaticStringView& string_view, Allocator allocator = {}) const noexcept;

		size_t Count(const StaticStringView& string_view) const noexcept;

		bool StartsWith(const StaticStringView& string_view) const noexcept;
		bool EndsWith(const StaticStringView& string_view) const noexcept;

		bool Contains(const StaticStringView& string_view) const noexcept;

		explicit operator bool() const noexcept;

		bool IsEmpty() const noexcept;

		const char* GetStart() const noexcept;
		const char* GetCString() const noexcept;

		char* GetString() noexcept;
		size_t GetLen() const noexcept;

		char& Get(long long index); // safe and supports negative indexing.
		const char& Get(long long index) const; // safe and supports negative indexing.

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;
		StringView GetStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		template<destiny::Allocator Allocator = DefaultAllocator>
		String<Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, Allocator allocator = {}) const;
		template<destiny::Allocator Allocator = DefaultAllocator>
		DynamicString<Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}, Allocator allocator = {}) const;

		StaticStringView GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetBeforeLastStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterLastStatic(const StaticStringView& string_view) const noexcept;

		StringView GetBeforeFirst(const StaticStringView& string_view) noexcept;
		StringView GetAfterFirst(const StaticStringView& string_view) noexcept;
		StringView GetBeforeLast(const StaticStringView& string_view) noexcept;
		StringView GetAfterLast(const StaticStringView& string_view) noexcept;

		StaticStringView GetStaticTrimmedView() const noexcept;
		StaticStringView GetStaticLTrimmedView() const noexcept;
		StaticStringView GetStaticRTrimmedView() const noexcept;
		StringView GetTrimmedView() noexcept;
		StringView GetLTrimmedView() noexcept;
		StringView GetRTrimmedView() noexcept;

		char& Front() noexcept;
		char& Back() noexcept;
		const char& Front() const noexcept;
		const char& Back() const noexcept;

		char* begin() noexcept;
		char* end() noexcept;
		const char* begin() const noexcept;
		const char* end() const noexcept;
	};

	template<destiny::Allocator Allocator>
	class String
	{
		[[no_unique_address]] Allocator pvt_Allocator;

		char* pvt_String;
		size_t pvt_StringLen;

		friend class destiny::StringView;
		friend class destiny::StaticStringView;
		friend class destiny::DynamicString<Allocator>;

		void ReleaseString() noexcept; // Deletes pvt_String as long as pvt_String is not destiny::NULL_STRING.

		String(char* string, size_t string_len, Allocator allocator = {}) noexcept; // Takes ownership of the buffer.

		String<Allocator>& CopyAndSet(const char* start, size_t length, bool release_string);

	public:
		String(Allocator allocator = {});
		String(const char* string, Allocator allocator = {});
		String(const StaticStringView& view, Allocator allocator = {});

		template<destiny::Allocator OtherAllocator>
		String(const String<OtherAllocator>& other, Allocator allocator);

		String(const String<Allocator>& other);
		String(String<Allocator>&& other) noexcept;

		String(const DynamicString<Allocator>& other);
		String(const DynamicString<Allocator>& other, Allocator allocator);

		template<destiny::Allocator OtherAllocator>
		String(const DynamicString<OtherAllocator>& other, Allocator allocator);

		~String() noexcept;

		String<Allocator>& operator=(const char* string);
		String<Allocator>& operator=(const StaticStringView& view);
		String<Allocator>& operator=(const String& other);
		String<Allocator>& operator=(String&& other) noexcept;

		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		String operator+(const StaticStringView& other) const;

		explicit operator bool() const noexcept;

		const char* GetCString() const noexcept;

		size_t GetLen() const noexcept;

		const char& Get(long long index) const; // safe, supports negative indexing.

		Allocator GetAllocator() const noexcept;

		void TakeOwnershipOf(char* string, Allocator allocator) noexcept;

		template<destiny::Allocator OtherAllocator>
		[[nodiscard]] static const char* MakeCopyOf(const char* string, OtherAllocator allocator);

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const;
		
		String<Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

		template<destiny::Allocator OtherAllocator>
		DynamicString<OtherAllocator> GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const;

		DynamicString<Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

		StaticStringView GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetBeforeLastStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterLastStatic(const StaticStringView& string_view) const noexcept;

		StaticStringView GetStaticTrimmedView() const noexcept;
		StaticStringView GetStaticLTrimmedView() const noexcept;
		StaticStringView GetStaticRTrimmedView() const noexcept;

		Optional<size_t> Find(const StaticStringView& sequence) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;

		template<destiny::Allocator OtherAllocator>
		Array<size_t, OtherAllocator> FindAll(const StaticStringView& string_view, OtherAllocator allocator) const;

		Array<size_t, Allocator> FindAll(const StaticStringView& string_view) const;

		template<destiny::Allocator OtherAllocator>
		Array<size_t, OtherAllocator> RFindAll(const StaticStringView& string_view, OtherAllocator allocator) const;

		Array<size_t, Allocator> RFindAll(const StaticStringView& string_view) const;

		size_t Count(const StaticStringView& sequence) const noexcept;

		bool StartsWith(const StaticStringView& string_view) const noexcept;
		bool EndsWith(const StaticStringView& string_view) const noexcept;

		bool Contains(const StaticStringView& string_view) const noexcept;

		void Reset() noexcept;

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Trim(OtherAllocator allocator);

		String<Allocator> Trim();

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> LTrim(OtherAllocator allocator);

		String<Allocator> LTrim();

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> RTrim(OtherAllocator allocator);

		String<Allocator> RTrim();

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Append(const StaticStringView& string_view, OtherAllocator allocator);

		String<Allocator> Append(const StaticStringView& string_view);

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Replace(const StaticStringView& to_replace, const StaticStringView& with_replace, OtherAllocator allocator); //No allocation if to_replace length == with_replace length.

		String<Allocator> Replace(const StaticStringView& to_replace, const StaticStringView& with_replace); //No allocation if to_replace length == with_replace length.

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Insert(size_t index, const StaticStringView& string_view, OtherAllocator allocator);

		String<Allocator> Insert(size_t index, const StaticStringView& string_view);

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Erase(const StaticStringView& string_view, OtherAllocator allocator);

		String<Allocator> Erase(const StaticStringView& string_view);

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Erase(size_t start_index, size_t end_index, OtherAllocator allocator);

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> Erase(size_t start_index, OtherAllocator allocator);

		String<Allocator> Erase(size_t start_index);

		String<Allocator> Erase(size_t start_index, size_t end_index);

		bool IsEmpty() const noexcept;

		const char& Front() const noexcept; // Contract violation if string is empty. Will return null terminator '\0'. In that case modifying it will cause all empty strings to have UB.
		const char& Back() const noexcept; // Access Violation if string is empty.

		const char* begin() const noexcept;
		const char* end() const noexcept;
	};

	template<destiny::Allocator Allocator>
	class DynamicString
	{
		[[no_unique_address]] Allocator pvt_Allocator;

		union
		{
			struct
			{
				char* pvt_Buffer;
				size_t pvt_Used;
				size_t pvt_Capacity;
				char padding[7]; // Some wasted space in heap allocation case.
				uint8_t pvt_Metadata; // 8th bit is used for flag, is set to 0 if it's local, else set to 1.
			} Heap;

			struct
			{
				char pvt_SSOBuffer[31];
				uint8_t pvt_Metadata;
			} SSO;
		};

		void SetToLocal() noexcept; // Remove later if not in use.
		void SetToHeap() noexcept;

		void SetUsed(size_t new_used) noexcept;

		void ReleaseString() noexcept;

		void ToSSO(const char* string, size_t string_len) noexcept; // Fast, max string_len = 30. No checking of bounds.

		void CopyAndSetNew(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional = {}); // To be used while constructing new DynamicString objects. Release not called. If desired_capacity is less than string_len, desired_capacity is set to string_len. Checks for SSO based on desired_capacity.
		void CopyAndSet(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional = {});

		void HeapResizeNoNewCompute(size_t new_capacity, size_t new_used, const char* copy_src);
		void HeapResize(size_t new_capacity); // Fast, No checking for SSO. Heap allocation only.

		void SetToTrimmedView(string_detail::SliceViewResult slice_view_result, char* buffer, size_t used);

		template<destiny::Allocator OtherAllocator>
		static DynamicString<OtherAllocator> FromOwnedBuffer(char* buffer, size_t used, size_t capacity, OtherAllocator allocator) noexcept; // Fast. No checking for SSO. Directly takes ownership of the buffer provided and sets mode to heap. No checking of used and capacity or actual buffer size. Provided buffer must have null terminator character in the correct place.

		template<destiny::Allocator OtherAllocator>
		static DynamicString<OtherAllocator> ConcatenateAndCreateNew(const char* first, size_t first_len, const char* second, size_t second_len, OtherAllocator allocator);

		friend class destiny::String<Allocator>;

	public:
		DynamicString(Allocator allocator = {});
		DynamicString(destiny::Optional<size_t> desired_capacity = {}, Allocator allocator = {});
		DynamicString(const char* string, Allocator allocator = {});
		DynamicString(const char* string, destiny::Optional<size_t> desired_capacity, Allocator allocator = {});
		DynamicString(const char* string, destiny::Optional<size_t> desired_capacity, destiny::Optional<size_t> string_len_optional = {}, Allocator allocator = {});
		DynamicString(const StaticStringView& string, destiny::Optional<size_t> desired_capacity = {}, Allocator allocator = {});
		
		template<destiny::Allocator OtherAllocator>
		DynamicString(const DynamicString<OtherAllocator>& other, destiny::Optional<size_t> desired_capacity = {}, Allocator allocator = {});
		
		DynamicString(const DynamicString<Allocator>& other);
		DynamicString(DynamicString<Allocator>&& other) noexcept;

		DynamicString(const String<Allocator>& other);
		DynamicString(const String<Allocator>& other, Allocator Allocator);

		template<destiny::Allocator OtherAllocator>
		DynamicString(const String<OtherAllocator>& other, Allocator allocator);

		~DynamicString() noexcept;

		DynamicString<Allocator>& operator=(const StaticStringView& string_view);

		template<destiny::Allocator OtherAllocator>
		DynamicString<Allocator>& operator=(const DynamicString<OtherAllocator>& other);

		DynamicString<Allocator>& operator=(DynamicString<Allocator>&& other) noexcept;

		char& operator[](size_t index) noexcept; //fast.
		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		DynamicString<Allocator> operator+(const StaticStringView& string_view) const;
		DynamicString<Allocator>& operator+=(const StaticStringView& string);

		explicit operator bool() const noexcept;

		bool IsLocal() const noexcept;

		DynamicString<Allocator>& Append(const StaticStringView& string_view);

		DynamicString<Allocator>& ShrinkToFit();

		DynamicString<Allocator>& Resize(size_t new_capacity);

		DynamicString<Allocator>& Reserve(size_t amount);

		DynamicString<Allocator>& Reset() noexcept;

		DynamicString<Allocator>& Clear() noexcept;

		DynamicString<Allocator>& Trim() noexcept; // Inplace, no allocation.

		DynamicString<Allocator>& LTrim() noexcept; // Inplace, no allocation.

		DynamicString<Allocator>& RTrim() noexcept; // Inplace, no allocation.

		DynamicString<Allocator>& Replace(const StaticStringView& to_replace, const StaticStringView& with_replace);

		DynamicString<Allocator>& Insert(size_t index, const StaticStringView& string_view);

		DynamicString<Allocator>& Erase(const StaticStringView& string_view);

		DynamicString<Allocator>& Erase(size_t start_index, Optional<size_t> end_index = {});

		const char* GetCString() const noexcept;

		char* GetString() noexcept;

		size_t GetUsed() const noexcept;
		size_t GetLen() const noexcept; // Same as GetUsed. Convenience method.
		size_t GetCapacity() const noexcept;

		Allocator GetAllocator() const noexcept;

		bool IsEmpty() const noexcept;

		template<destiny::Allocator OtherAllocator>
		[[nodiscard]] static const char* MakeCopyOf(const char* string, OtherAllocator allocator);

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;
		StringView GetStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		template<destiny::Allocator OtherAllocator>
		String<OtherAllocator> GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const;
		
		String<Allocator> GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

		template<destiny::Allocator OtherAllocator>
		DynamicString<OtherAllocator> GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const;

		DynamicString<Allocator> GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

		StaticStringView GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetBeforeLastStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterLastStatic(const StaticStringView& string_view) const noexcept;

		StringView GetBeforeFirst(const StaticStringView& string_view) noexcept;
		StringView GetAfterFirst(const StaticStringView& string_view) noexcept;
		StringView GetBeforeLast(const StaticStringView& string_view) noexcept;
		StringView GetAfterLast(const StaticStringView& string_view) noexcept;

		StaticStringView GetStaticTrimmedView() const noexcept;
		StaticStringView GetStaticLTrimmedView() const noexcept;
		StaticStringView GetStaticRTrimmedView() const noexcept;
		StringView GetTrimmedView() noexcept;
		StringView GetLTrimmedView() noexcept;
		StringView GetRTrimmedView() noexcept;

		Optional<size_t> Find(const StaticStringView& sequence) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;

		template<destiny::Allocator OtherAllocator>
		Array<size_t, OtherAllocator> FindAll(const StaticStringView& string_view, OtherAllocator allocator) const noexcept;

		Array<size_t, Allocator> FindAll(const StaticStringView& string_view) const noexcept;

		template<destiny::Allocator OtherAllocator>
		Array<size_t, OtherAllocator> RFindAll(const StaticStringView& string_view, OtherAllocator allocator) const noexcept;

		Array<size_t, Allocator> RFindAll(const StaticStringView& string_view) const noexcept;

		size_t Count(const StaticStringView& sequence) const noexcept;

		bool StartsWith(const StaticStringView& string_view) const noexcept;
		bool EndsWith(const StaticStringView& string_view) const noexcept;

		bool Contains(const StaticStringView& string_view) const noexcept;

		char& Front() noexcept; // Contract violation if string is empty. Will return null terminator '\0'. In that case modifying it will cause all empty strings to have UB.
		char& Back() noexcept; // Access Violation if string is empty.
		const char& Front() const noexcept; // Contract violation if string is empty. Will return null terminator '\0'. In that case modifying it will cause all empty strings to have UB.
		const char& Back() const noexcept; // Access Violation if string is empty.

		char* begin() noexcept;
		char* end() noexcept;
		const char* begin() const noexcept;
		const char* end() const noexcept;
	};
}

bool operator==(const char* first, const destiny::StaticStringView& second) noexcept;
bool operator!=(const char* first, const destiny::StaticStringView& second) noexcept;
std::ostream& operator<<(std::ostream&, const destiny::StaticStringView&) noexcept;

// Implementations.

namespace destiny
{
	// string_detail Implementation.

	namespace string_detail
	{
		template<destiny::Allocator Allocator>
		CopyResult CopyAndGetLen(const char* string, Allocator allocator)
		{
			size_t string_len = FindStringLen(string);
			char* new_string = static_cast<char*>(allocator.Allocate(string_len + 1));
			if (string_len != 0)
				memcpy(new_string, string, string_len);
			new_string[string_len] = '\0';
			return { new_string, string_len };
		}

		template<destiny::Allocator Allocator>
		char* CopyAndGet(const char* string, size_t string_len, Allocator allocator)
		{
			char* new_string = static_cast<char*>(allocator.Allocate(string_len + 1));
			memcpy(new_string, string, string_len);
			new_string[string_len] = '\0';
			return new_string;
		}

		template<destiny::Allocator Allocator>
		const char* MakeCopyOf(const char* string, Allocator allocator)
		{
			if (string == nullptr)
			{
				char* new_string = static_cast<char*>(allocator.Allocate(1));
				new_string[0] = '\n';
				return new_string;
			}

			CopyResult copy_result = CopyAndGetLen<Allocator>(string, allocator);
			return copy_result.pub_String;
		}

		template<destiny::Allocator Allocator>
		char* Concatenate(const char* first, size_t first_len, const char* second, size_t second_len, Allocator allocator, Optional<size_t> extra)
		{
			char* new_string = static_cast<char*>(allocator.Allocate(first_len + second_len + extra.ValueOr(0) + 1));

			std::memcpy(new_string, first, first_len);
			std::memcpy(new_string + first_len, second, second_len);
			new_string[first_len + second_len] = '\0';

			return new_string;
		}

		template<destiny::Allocator Allocator>
		Array<size_t, Allocator> FindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len, Allocator allocator) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return { 0 };

			size_t possible_search_length = ((string_len - sequence_len) + 1);

			Array<size_t, Allocator> array{ Count(string, string_len, sequence, sequence_len), allocator };

			for (size_t i = 0; i < possible_search_length; i++)
			{
				if (string[i] != sequence[0])
					continue;

				if (memcmp(string + i, sequence, sequence_len) == 0)
				{
					array.Append(i);
					i += (sequence_len - 1);
				}
			}

			return array;
		}

		template<destiny::Allocator Allocator>
		Array<size_t, Allocator> RFindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len, Allocator allocator) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return { 0 };

			size_t last = string_len + 1;

			Array<size_t, Allocator> array{ Count(string, string_len, sequence, sequence_len), allocator };

			for (size_t i = sequence_len; i < last; i++)
			{
				size_t index = string_len - i;
				if (string[index] != sequence[0])
					continue;

				if (memcmp(string + (index), sequence, sequence_len) == 0)
				{
					array.Append(index);
					i += (sequence_len - 1);
				}
			}

			return array;
		}

		template<destiny::Allocator Allocator>
		SliceResult GetSlice(const char* string, size_t string_len, destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator)
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(static_cast<long long>(string_len));

			if (resolved_slice.IsEmpty())
			{
				char* new_string = static_cast<char*>(allocator.Allocate(1));
				new_string[0] = '\0';
				return SliceResult(new_string, 0);
			}

			long long new_string_len = resolved_slice.Length();

			char* new_string = static_cast<char*>(allocator.Allocate(new_string_len + 1));

			for (long long i = 0; i < new_string_len; i++)
			{
				new_string[i] = string[resolved_slice.pub_Start + (resolved_slice.pub_Step * i)];
			}
			new_string[new_string_len] = '\0';

			return SliceResult(new_string, new_string_len);
		}
	}
	
	// StaticStringView Implementation.

	template<destiny::Allocator Allocator>
	StaticStringView::StaticStringView(const String<Allocator>& string) noexcept
		: pvt_Start(string.GetCString()), pvt_Length(string.GetLen())
	{}

	template<destiny::Allocator Allocator>
	StaticStringView::StaticStringView(const DynamicString<Allocator>& string) noexcept
		: pvt_Start(string.GetCString()), pvt_Length(string.GetUsed())
	{}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> StaticStringView::FindAll(const StaticStringView& string_view, Allocator allocator) const noexcept
	{
		return string_detail::FindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> StaticStringView::RFindAll(const StaticStringView& string_view, Allocator allocator) const noexcept
	{
		return string_detail::RFindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> StaticStringView::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator> StaticStringView::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return DynamicString(slice_result.pub_String, {}, slice_result.pub_StringLen);
	}

	// StringView Implementation.

	template<destiny::Allocator Allocator>
	StringView::StringView(const String<Allocator>& string) noexcept
		: pvt_Start(const_cast<char*>(string.GetCString())), pvt_Length(string.GetLen())
	{}

	template<destiny::Allocator Allocator>
	StringView::StringView(const DynamicString<Allocator>& string) noexcept
		: pvt_Start(const_cast<char*>(string.GetCString())), pvt_Length(string.GetUsed())
	{}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> StringView::FindAll(const StaticStringView& string_view, Allocator allocator) const noexcept
	{
		return string_detail::FindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> StringView::RFindAll(const StaticStringView& string_view, Allocator allocator) const noexcept
	{
		return string_detail::RFindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	// String Implementation.

	template<destiny::Allocator Allocator>
	void String<Allocator>::ReleaseString() noexcept // Deletes pvt_String as long as pvt_String is not destiny::NULL_STRING.
	{
		if (pvt_String != &destiny::NULL_STRING[0])
			pvt_Allocator.Deallocate(pvt_String);
	}

	template<destiny::Allocator Allocator>
	String<Allocator>& String<Allocator>::CopyAndSet(const char* start, size_t length, bool release_string)
	{
		char* new_string = static_cast<char*>(pvt_Allocator.Allocate(length + 1));

		memcpy(new_string, start, length);
		new_string[length] = '\0';

		if (release_string)
			ReleaseString();
		pvt_String = new_string;
		pvt_StringLen = length;

		return *this;
	}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(Allocator allocator)
		: pvt_Allocator(allocator), pvt_String(destiny::NULL_STRING), pvt_StringLen(0)
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(char* string, size_t string_len, Allocator allocator) noexcept
		: pvt_Allocator(allocator), pvt_String(string), pvt_StringLen(string_len)
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(const char* string, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		string_detail::CopyResult copy_result = string_detail::CopyAndGetLen<Allocator>(string, allocator);
		pvt_String = copy_result.pub_String;
		pvt_StringLen = copy_result.pub_StringLen;
	}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(const StaticStringView& view, Allocator allocator)
		: pvt_Allocator(allocator), pvt_String(string_detail::CopyAndGet(view.GetCString(), view.GetLen(), allocator)), pvt_StringLen(view.GetLen())
	{}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<Allocator>::String(const String<OtherAllocator>& other, Allocator allocator)
		: pvt_Allocator(allocator), pvt_String(string_detail::CopyAndGet(other.GetCString(), other.GetLen(), pvt_Allocator)), pvt_StringLen(other.GetLen())
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(const String<Allocator>& other)
		: pvt_Allocator(other.pvt_Allocator), pvt_String(string_detail::CopyAndGet<Allocator>(other.GetCString(), other.GetLen(), pvt_Allocator)), pvt_StringLen(other.GetLen())
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(String<Allocator>&& other) noexcept
		: pvt_Allocator(other.pvt_Allocator), pvt_String(other.pvt_String), pvt_StringLen(other.pvt_StringLen)
	{
		other.pvt_String = destiny::NULL_STRING;
		other.pvt_StringLen = 0;
	}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(const DynamicString<Allocator>& other)
		: pvt_Allocator(other.GetAllocator()), pvt_String(string_detail::CopyAndGet(other.GetCString(), other.GetLen())), pvt_StringLen(other.GetLen())
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::String(const DynamicString<Allocator>& other, Allocator allocator)
		: pvt_Allocator(allocator), pvt_String(string_detail::CopyAndGet(other.GetCString(), other.GetLen())), pvt_StringLen(other.GetLen())
	{}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<Allocator>::String(const DynamicString<OtherAllocator>& other, Allocator allocator)
		: pvt_Allocator(allocator), pvt_String(string_detail::CopyAndGet(other.GetCString(), other.GetLen())), pvt_StringLen(other.GetLen())
	{}

	template<destiny::Allocator Allocator>
	String<Allocator>::~String() noexcept
	{
		ReleaseString();
	}

	template<destiny::Allocator Allocator>
	String<Allocator>& String<Allocator>::operator=(const char* string)
	{
		if (string == nullptr)
		{
			ReleaseString();
			pvt_String = destiny::NULL_STRING;
			pvt_StringLen = 0;
			return *this;
		}

		string_detail::CopyResult copy_result = string_detail::CopyAndGetLen<Allocator>(string, pvt_Allocator);

		ReleaseString();
		pvt_String = copy_result.pub_String;
		pvt_StringLen = copy_result.pub_StringLen;
		return *this;
	}

	template<destiny::Allocator Allocator>
	String<Allocator>& String<Allocator>::operator=(const StaticStringView& view)
	{
		return CopyAndSet(view.GetStart(), view.GetLen(), true);
	}

	template<destiny::Allocator Allocator>
	String<Allocator>& String<Allocator>::operator=(const String& other)
	{
		if (&other == this)
			return *this;

		return CopyAndSet(other.pvt_String, other.pvt_StringLen, true);
	}

	template<destiny::Allocator Allocator>
	String<Allocator>& String<Allocator>::operator=(String<Allocator>&& other) noexcept
	{
		if (&other == this)
			return *this;

		ReleaseString();

		pvt_Allocator = other.pvt_Allocator;
		pvt_String = other.pvt_String;
		pvt_StringLen = other.pvt_StringLen;

		other.pvt_String = destiny::NULL_STRING;
		other.pvt_StringLen = 0;

		return *this;
	}

	template<destiny::Allocator Allocator>
	const char& String<Allocator>::operator[](size_t index) const noexcept //fast.
	{
		return pvt_String[index];
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen()));
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::operator+(const StaticStringView& other) const
	{
		return String<Allocator>(string_detail::Concatenate<Allocator>(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen(), pvt_Allocator), pvt_StringLen + other.GetLen(), pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator>::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	template<destiny::Allocator Allocator>
	const char* String<Allocator>::GetCString() const noexcept
	{
		return pvt_String;
	}

	template<destiny::Allocator Allocator>
	size_t String<Allocator>::GetLen() const noexcept
	{
		return pvt_StringLen;
	}

	template<destiny::Allocator Allocator>
	const char& String<Allocator>::Get(long long index) const // safe, supports negative indexing.
	{
		return pvt_String[shared_detail::VerifyAndNormalizeIndex(index, pvt_StringLen)];
	}

	template<destiny::Allocator Allocator>
	Allocator String<Allocator>::GetAllocator() const noexcept
	{
		return pvt_Allocator;
	}

	template<destiny::Allocator Allocator>
	void String<Allocator>::TakeOwnershipOf(char* string, Allocator allocator) noexcept
	{
		pvt_Allocator = allocator;
		if (string == nullptr)
		{
			ReleaseString();
			pvt_String = destiny::NULL_STRING;
			pvt_StringLen = 0;
			return;
		}

		ReleaseString();
		pvt_String = string;
		pvt_StringLen = string_detail::FindStringLen(string);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	const char* String<Allocator>::MakeCopyOf(const char* string, OtherAllocator allocator)
	{
		return string_detail::MakeCopyOf(string, allocator);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(pvt_String, pvt_StringLen, start_optional, stop_optional);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_String, pvt_StringLen, start_optional, stop_optional, step_optional, allocator);
		return String<OtherAllocator>(slice_result.pub_String, slice_result.pub_StringLen, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		return GetSlice<Allocator>(start_optional, stop_optional, step_optional, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<OtherAllocator> String<Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_String, pvt_StringLen, start_optional, stop_optional, step_optional, allocator);
		return DynamicString<OtherAllocator>(slice_result.pub_String, {}, slice_result.pub_StringLen);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator> String<Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		return GetDynamicSlice<Allocator>(start_optional, stop_optional, step_optional, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::Find(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_String, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::ReverseFind(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_String, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView String<Allocator>::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	Optional<size_t> String<Allocator>::Find(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Find(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	Optional<size_t> String<Allocator>::RFind(const StaticStringView& sequence) const noexcept
	{
		return string_detail::ReverseFind(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	Array<size_t, OtherAllocator> String<Allocator>::FindAll(const StaticStringView& string_view, OtherAllocator allocator) const
	{
		return string_detail::FindAll<OtherAllocator>(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> String<Allocator>::FindAll(const StaticStringView& string_view) const
	{
		return string_detail::FindAll<Allocator>(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen(), pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	Array<size_t, OtherAllocator> String<Allocator>::RFindAll(const StaticStringView& string_view, OtherAllocator allocator) const
	{
		return string_detail::RFindAll<OtherAllocator>(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> String<Allocator>::RFindAll(const StaticStringView& string_view) const
	{
		return string_detail::RFindAll<Allocator>(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen(), pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	size_t String<Allocator>::Count(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Count(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	template<destiny::Allocator Allocator>
	void String<Allocator>::Reset() noexcept
	{
		ReleaseString();
		pvt_String = destiny::NULL_STRING;
		pvt_StringLen = 0;
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Trim(OtherAllocator allocator)
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_String, pvt_StringLen);
		return String<OtherAllocator>(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Trim()
	{
		return Trim<Allocator>(pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::LTrim(OtherAllocator allocator)
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_String, pvt_StringLen);
		return String<OtherAllocator>(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::LTrim()
	{
		return LTrim<Allocator>(pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::RTrim(OtherAllocator allocator)
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_String, pvt_StringLen);
		return String<OtherAllocator>(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::RTrim()
	{
		return RTrim<Allocator>(pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Append(const StaticStringView& string_view, OtherAllocator allocator)
	{
		return String<OtherAllocator>(string_detail::Concatenate(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen()), pvt_StringLen + string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Append(const StaticStringView& string_view)
	{
		return Append<Allocator>(string_view, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Replace(const StaticStringView& to_replace, const StaticStringView& with_replace, OtherAllocator allocator)
	{
		// if string : "Hello World!", to_replace = "Hello", with_replace = "a";
		if (to_replace.GetLen() == 0 || pvt_StringLen == 0)
			return *this;

		size_t count = Count(to_replace); // count of "Hello" = 1;
		if (count == 0)
			return *this;

		size_t read_index = 0;
		size_t write_index = 0;
		size_t possible_replace_length = (pvt_StringLen - to_replace.GetLen()) + 1; // 12 - 5 + 1 = 8;
		char* write_string = static_cast<char*>(allocator.Allocate(((pvt_StringLen + (with_replace.GetLen() * count)) - (to_replace.GetLen() * count)) + 1));

		for (; read_index < possible_replace_length; read_index++)
		{
			if (pvt_String[read_index] != to_replace[0])
			{
				write_string[write_index] = pvt_String[read_index];
				write_index++;
				continue;
			}

			if (memcmp(pvt_String + read_index, to_replace.GetCString(), to_replace.GetLen()) == 0) // 0, Hello, 5;
			{
				memmove(write_string + write_index, with_replace.GetCString(), with_replace.GetLen()); // 0, "a", 1;
				read_index += (to_replace.GetLen() - 1); // 0 + 5 = 5;
				write_index += with_replace.GetLen(); // 0 + 1 = 1;
				continue;
			}

			write_string[write_index] = pvt_String[read_index];
			write_index++;
		}

		memmove(write_string + write_index, pvt_String + possible_replace_length, pvt_StringLen - possible_replace_length);
		size_t endl_char_index = (write_index + pvt_StringLen) - possible_replace_length;
		write_string[endl_char_index] = '\0';

		return String(write_string, endl_char_index);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Replace(const StaticStringView& to_replace, const StaticStringView& with_replace)
	{
		return Replace<Allocator>(to_replace, with_replace, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Insert(size_t index, const StaticStringView& string_view, OtherAllocator allocator)
	{
		if (index > pvt_StringLen)
			throw std::out_of_range("Index out of range.");
		if (string_view.GetLen() == 0)
			return *this;
		if (index == pvt_StringLen)
			return Append(string_view);

		char* buffer = static_cast<char*>(allocator.Allocate(pvt_StringLen + string_view.GetLen() + 1));
		memcpy(buffer, pvt_String, index);
		memcpy(buffer + index, string_view.GetCString(), string_view.GetLen());
		memcpy(buffer + index + string_view.GetLen(), pvt_String + index, pvt_StringLen - index);
		buffer[pvt_StringLen + string_view.GetLen()] = '\0';

		return String(buffer, pvt_StringLen + string_view.GetLen());
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Insert(size_t index, const StaticStringView& string_view)
	{
		return Insert<Allocator>(index, string_view, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Erase(const StaticStringView& string_view, OtherAllocator allocator)
	{
		return Replace<OtherAllocator>(string_view, "", allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Erase(const StaticStringView& string_view)
	{
		return Erase<Allocator>(string_view, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Erase(size_t start_index, size_t end_index, OtherAllocator allocator)
	{
		end_index = end_index > GetLen() ? GetLen() : end_index;

		if (start_index >= end_index)
			return *this;
		if (start_index >= GetLen())
			return *this;

		size_t new_length = (GetLen() - (end_index - start_index));

		char* new_string = static_cast<char*>(allocator.Allocate(new_length + 1));

		memcpy(new_string, pvt_String, start_index);
		memcpy(new_string + start_index, pvt_String + end_index, GetLen() - end_index);
		new_string[new_length] = '\0';

		return String<OtherAllocator>(new_string, new_length, allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> String<Allocator>::Erase(size_t start_index, OtherAllocator allocator)
	{
		return Erase<OtherAllocator>(start_index, pvt_StringLen, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Erase(size_t start_index)
	{
		return Erase<Allocator>(start_index, pvt_StringLen, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> String<Allocator>::Erase(size_t start_index, size_t end_index)
	{
		return Erase<Allocator>(start_index, end_index, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	bool String<Allocator>::IsEmpty() const noexcept
	{
		return (pvt_StringLen == 0);
	}

	template<destiny::Allocator Allocator>
	const char& String<Allocator>::Front() const noexcept
	{
		return pvt_String[0];
	}

	template<destiny::Allocator Allocator>
	const char& String<Allocator>::Back() const noexcept // Access Violation if string is empty.
	{
		return pvt_String[pvt_StringLen - 1];
	}

	template<destiny::Allocator Allocator>
	const char* String<Allocator>::begin() const noexcept
	{
		return pvt_String;
	}

	template<destiny::Allocator Allocator>
	const char* String<Allocator>::end() const noexcept
	{
		return pvt_String + pvt_StringLen;
	}

	// DynamicString Implementation.

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::SetToLocal() noexcept // Remove later if not in use.
	{
		SSO.pvt_Metadata &= ~(1 << 7);
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::SetToHeap() noexcept
	{
		SSO.pvt_Metadata |= (1 << 7);
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::SetUsed(size_t new_used) noexcept
	{
		if (IsLocal())
		{
			SSO.pvt_Metadata = static_cast<uint8_t>(new_used);
			return;
		}
		Heap.pvt_Used = new_used;
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::ReleaseString() noexcept
	{
		if (!IsLocal())
			pvt_Allocator.Deallocate(Heap.pvt_Buffer);
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::ToSSO(const char* string, size_t string_len) noexcept
	{
		memcpy(SSO.pvt_SSOBuffer, string, string_len);
		SSO.pvt_SSOBuffer[string_len] = '\0';
		SSO.pvt_Metadata = static_cast<uint8_t>(string_len); // No need to use SetToLocal.
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::CopyAndSetNew(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional)
	{
		size_t desired_capacity = desired_capacity_optional.ValueOr(string_len);
		desired_capacity = string_len > desired_capacity ? string_len : desired_capacity; // Will be atleast as much as string_len.
		if (desired_capacity < 31)
		{
			ToSSO(string, string_len);
			return;
		}

		desired_capacity = desired_capacity == string_len ? desired_capacity * 2 : desired_capacity;

		char* new_string = static_cast<char*>(pvt_Allocator.Allocate(desired_capacity + 1));
		memcpy(new_string, string, string_len);
		new_string[string_len] = '\0';

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = string_len;
		Heap.pvt_Capacity = desired_capacity;
		SetToHeap();
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::CopyAndSet(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional)
	{
		size_t desired_capacity = desired_capacity_optional.ValueOr(string_len);
		desired_capacity = string_len > desired_capacity ? string_len : desired_capacity;
		if (desired_capacity < 31)
		{
			ReleaseString();
			ToSSO(string, string_len);
			return;
		}

		desired_capacity = !(desired_capacity_optional.HasValue()) ? desired_capacity * 2 : desired_capacity;

		char* new_string = static_cast<char*>(pvt_Allocator.Allocate(desired_capacity + 1));
		memcpy(new_string, string, string_len);
		new_string[string_len] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = string_len;
		Heap.pvt_Capacity = desired_capacity;
		SetToHeap();
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::HeapResizeNoNewCompute(size_t new_capacity, size_t used, const char* copy_src) // Helper for Append. No new compute for new_used or copy source.
	{
		char* new_string = static_cast<char*>(pvt_Allocator.Allocate(new_capacity + 1));

		memcpy(new_string, copy_src, used);
		new_string[used] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = used;
		Heap.pvt_Capacity = new_capacity;
		SetToHeap();
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::HeapResize(size_t new_capacity)
	{
		char* new_string = static_cast<char*>(pvt_Allocator.Allocate(new_capacity + 1));

		size_t new_used = new_capacity < GetUsed() ? new_capacity : GetUsed();

		memcpy(new_string, GetCString(), new_used);
		new_string[new_used] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = new_used;
		Heap.pvt_Capacity = new_capacity;
		SetToHeap();
	}

	template<destiny::Allocator Allocator>
	void DynamicString<Allocator>::SetToTrimmedView(string_detail::SliceViewResult slice_view_result, char* buffer, size_t used)
	{
		if (slice_view_result.pub_AccessLimit == used)
			return;
		if (slice_view_result.pub_AccessLimit < 31 && (!IsLocal())) // SSO.
		{
			memcpy(SSO.pvt_SSOBuffer, slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
			SSO.pvt_SSOBuffer[slice_view_result.pub_AccessLimit] = '\0';
			ReleaseString(); // Invalidates the view.
			SSO.pvt_Metadata = static_cast<uint8_t>(slice_view_result.pub_AccessLimit);
			return;
		}

		// Heap.
		memmove(buffer, slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
		buffer[slice_view_result.pub_AccessLimit] = '\0';
		Heap.pvt_Used = slice_view_result.pub_AccessLimit;
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<OtherAllocator> DynamicString<Allocator>::FromOwnedBuffer(char* buffer, size_t used, size_t capacity, OtherAllocator allocator) noexcept
	{
		DynamicString<OtherAllocator> string{ allocator };
		string.Heap.pvt_Buffer = buffer;
		string.Heap.pvt_Used = used;
		string.Heap.pvt_Capacity = capacity;
		string.SetToHeap();
		return string;
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<OtherAllocator> DynamicString<Allocator>::ConcatenateAndCreateNew(const char* first, size_t first_len, const char* second, size_t second_len, OtherAllocator allocator)
	{
		if (first_len + second_len < 31)
		{
			DynamicString<OtherAllocator> new_string(first, first_len, first_len, allocator);
			new_string.Append(StaticStringView(second, second_len));
			return new_string;
		}

		return FromOwnedBuffer<OtherAllocator>(string_detail::Concatenate<OtherAllocator>(first, first_len, second, second_len, allocator, first_len + second_len), first_len + second_len, ((first_len + second_len) * 2), allocator);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(Allocator allocator)
		: pvt_Allocator(allocator)
	{
		SSO.pvt_Metadata = 0;
		SSO.pvt_SSOBuffer[0] = '\0';
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(destiny::Optional<size_t> desired_capacity, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		if (desired_capacity.ValueOr(30) < 31)
		{
			SSO.pvt_SSOBuffer[0] = '\0';
			SSO.pvt_Metadata = 0;
			return;
		}

		Heap.pvt_Buffer = static_cast<char*>(allocator.Allocate(desired_capacity.Value() + 1));
		Heap.pvt_Buffer[0] = '\0';
		Heap.pvt_Used = 0;
		Heap.pvt_Capacity = desired_capacity.Value();
		SetToHeap();
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const char* string, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(string, string_detail::FindStringLen(string));
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const char* string, destiny::Optional<size_t> desired_capacity, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(string, string_detail::FindStringLen(string), desired_capacity);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const char* string, destiny::Optional<size_t> desired_capacity, destiny::Optional<size_t> string_len_optional, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		size_t string_len = string_len_optional.HasValue() ? string_len_optional.Value() : string_detail::FindStringLen(string);
		CopyAndSetNew(string, string_len, desired_capacity);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const StaticStringView& string, destiny::Optional<size_t> desired_capacity, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(string.GetStart(), string.GetLen(), desired_capacity);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<Allocator>::DynamicString(const DynamicString<OtherAllocator>& other, destiny::Optional<size_t> desired_capacity, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(other.GetCString(), other.GetUsed(), desired_capacity.ValueOr(other.GetCapacity()));
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const DynamicString<Allocator>& other)
		: pvt_Allocator(other.pvt_Allocator)
	{
		CopyAndSetNew(other.GetCString(), other.GetUsed(), {});
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(DynamicString<Allocator>&& other) noexcept
	{
		if (other.IsLocal())
		{
			ToSSO(other.GetCString(), other.GetUsed());
			return;
		}

		Heap.pvt_Buffer = other.Heap.pvt_Buffer;
		Heap.pvt_Used = other.Heap.pvt_Used;
		Heap.pvt_Capacity = other.Heap.pvt_Capacity;

		other.SSO.pvt_SSOBuffer[0] = '\0';
		other.SSO.pvt_Metadata = 0; //Changes local flag bit to 0 and hence prevents double delete. Pretty smart eh?
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const String<Allocator>& other)
		: pvt_Allocator(other.GetAllocator())
	{
		CopyAndSetNew(other.GetCString(), other.GetLen(), {});
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::DynamicString(const String<Allocator>& other, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(other.GetCString(), other.GetLen(), {});
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<Allocator>::DynamicString(const String<OtherAllocator>& other, Allocator allocator)
		: pvt_Allocator(allocator)
	{
		CopyAndSetNew(other.GetCString(), other.GetLen(), {});
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::~DynamicString() noexcept
	{
		ReleaseString();
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::operator=(const StaticStringView& string_view)
	{
		CopyAndSet(string_view.GetStart(), string_view.GetLen());
		return *this;
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<Allocator>& DynamicString<Allocator>::operator=(const DynamicString<OtherAllocator>& other)
	{
		if (&other == this)
			return *this;

		CopyAndSet(other.GetCString(), other.GetUsed(), other.GetCapacity());
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::operator=(DynamicString<Allocator>&& other) noexcept
	{
		if (&other == this)
			return *this;

		ReleaseString();

		pvt_Allocator = other.pvt_Allocator;

		if (other.IsLocal())
		{
			ToSSO(other.GetCString(), other.GetUsed());
			return *this;
		}

		Heap.pvt_Buffer = other.Heap.pvt_Buffer;
		Heap.pvt_Used = other.Heap.pvt_Used;
		Heap.pvt_Capacity = other.Heap.pvt_Capacity;

		other.SSO.pvt_SSOBuffer[0] = '\0';
		other.SSO.pvt_Metadata = 0; //Changes local flag bit to 0 and hence prevents double delete.

		return *this;
	}

	template<destiny::Allocator Allocator>
	char& DynamicString<Allocator>::operator[](size_t index) noexcept //fast.
	{
		return GetString()[index];
	}

	template<destiny::Allocator Allocator>
	const char& DynamicString<Allocator>::operator[](size_t index) const noexcept //fast.
	{
		return GetCString()[index];
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(GetCString(), GetUsed(), other.GetStart(), other.GetLen()));
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator> DynamicString<Allocator>::operator+(const StaticStringView& string_view) const
	{
		return ConcatenateAndCreateNew(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen(), pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::operator+=(const StaticStringView& string)
	{
		Append(string);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::IsLocal() const noexcept
	{
		return !((SSO.pvt_Metadata >> 7) & 1);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Append(const StaticStringView& string_view)
	{
		size_t used = GetUsed(); // Micro optimization. Couldn't help it.
		size_t other_len = string_view.GetLen(); // And another.
		size_t capacity = GetCapacity();
		size_t new_used = used + other_len;

		if ((new_used) > capacity)
		{
			size_t new_capacity = capacity;
			while (new_capacity < (new_used))
			{
				new_capacity = new_capacity * 2;
			}
			HeapResizeNoNewCompute(new_capacity, used, GetCString());
		}

		char* buffer = GetString(); // And another.

		memcpy(buffer + used, string_view.GetStart(), other_len);
		buffer[new_used] = '\0';
		SetUsed(new_used);

		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::ShrinkToFit()
	{
		if (IsLocal())
			return;
		if (Heap.pvt_Used < 31)
		{
			char* string = Heap.pvt_Buffer;
			ToSSO(string, Heap.pvt_Used);
			pvt_Allocator.Deallocate(string);
			return;
		}
		if (Heap.pvt_Used == Heap.pvt_Capacity)
			return;
		HeapResize(Heap.pvt_Used);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Resize(size_t new_capacity)
	{
		if (new_capacity < 31)
		{
			if (IsLocal())
				return *this;
			char* string = Heap.pvt_Buffer;
			ToSSO(string, new_capacity);
			pvt_Allocator.Deallocate(string);
			return *this;
		}

		HeapResize(new_capacity);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Reserve(size_t amount)
	{
		if (amount <= GetCapacity())
			return *this;
		Resize(amount);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Reset() noexcept
	{
		ReleaseString();
		SSO.pvt_SSOBuffer[0] = '\0';
		SSO.pvt_Metadata = 0; // No need to use SetToLocal.
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Clear() noexcept
	{
		if (IsLocal())
		{
			SSO.pvt_SSOBuffer[0] = '\0';
			SSO.pvt_Metadata = 0;
			return;
		}
		Heap.pvt_Buffer[0] = '\0';
		Heap.pvt_Used = 0;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Trim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::LTrim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::RTrim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Replace(const StaticStringView& to_replace, const StaticStringView& with_replace)
	{
		size_t used = GetUsed();

		if (to_replace.GetLen() == 0 || to_replace.GetLen() > used) return *this;

		size_t count = Count(to_replace);
		if (count == 0)
			return *this;

		size_t capacity = GetCapacity();

		size_t total_buffer_needed = ((used + (with_replace.GetLen() * count)) - (to_replace.GetLen() * count));

		char* buffer;
		size_t buffer_capacity;
		bool new_buffer;

		if (total_buffer_needed <= capacity)
		{
			if (total_buffer_needed < 31)
			{
				buffer = SSO.pvt_SSOBuffer;
				buffer_capacity = 30;
				new_buffer = !IsLocal() ? true : false;
			}
			else
			{
				buffer = GetString();
				buffer_capacity = capacity;
				new_buffer = false;
			}
		}
		else
		{
			buffer_capacity = total_buffer_needed * 2;
			buffer = static_cast<char*>(pvt_Allocator.Allocate(buffer_capacity + 1));
			new_buffer = true;
		}

		const char* read_buffer = GetCString();
		size_t write_index;

		if (new_buffer || total_buffer_needed <= used)
		{
			write_index = 0;
			size_t possible_replace_length = (used - to_replace.GetLen()) + 1;
			for (size_t i = 0; i < possible_replace_length; i++)
			{
				if (read_buffer[i] != to_replace[0])
				{
					buffer[write_index] = read_buffer[i];
					write_index++;
					continue;
				}

				if (memcmp(read_buffer + i, to_replace.GetCString(), to_replace.GetLen()) == 0)
				{
					memcpy(buffer + write_index, with_replace.GetCString(), with_replace.GetLen());
					write_index += with_replace.GetLen();
					i += (to_replace.GetLen() - 1);
					continue;
				}

				buffer[write_index] = read_buffer[i];
				write_index++;
			}

			memcpy(buffer + write_index, read_buffer + possible_replace_length, used - possible_replace_length);
			buffer[total_buffer_needed] = '\0';

			if (!new_buffer)
			{
				SetUsed(total_buffer_needed);
				return *this;
			}

			if (buffer_capacity == 30) // Means SSO was used.
			{
				SSO.pvt_Metadata = static_cast<uint8_t>(total_buffer_needed);
				return *this;
			}

			ReleaseString();
			Heap.pvt_Buffer = buffer;
			Heap.pvt_Used = total_buffer_needed;
			Heap.pvt_Capacity = capacity;
			SetToHeap();
			return *this;
		}

		write_index = total_buffer_needed;
		size_t last_read_index = used + 1;
		buffer[write_index] = '\0';

		for (size_t i = to_replace.GetLen(); i < last_read_index; i++)
		{
			if (read_buffer[used - i] != to_replace[0]) // Hello World!, 12, 1, 12 - 1 = 11, string[11] = !; 11 + x = 11
			{
				write_index--;
				buffer[write_index] = read_buffer[used + (to_replace.GetLen() - 1) - i];
				continue;
			}

			if (memcmp(read_buffer + used - i, to_replace.GetCString(), to_replace.GetLen()) == 0)
			{
				write_index -= with_replace.GetLen();
				memcpy(buffer + write_index, with_replace.GetCString(), with_replace.GetLen());
				i += to_replace.GetLen() - 1;
				continue;
			}

			write_index--;
			buffer[write_index] = read_buffer[used + (to_replace.GetLen() - 1) - i];
		}
		memcpy(buffer, read_buffer, write_index);

		SetUsed(total_buffer_needed);
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Insert(size_t index, const StaticStringView& string_view)
	{
		size_t used = GetUsed();
		size_t capacity = GetCapacity();
		char* buffer = GetString();
		const char* read_buffer = buffer;

		if (index > used)
			throw std::out_of_range("Index out of range.");
		if (index == used)
			return Append(string_view);

		if (used + string_view.GetLen() > capacity)
		{
			capacity = (used + string_view.GetLen()) * 2;
			buffer = static_cast<char*>(pvt_Allocator.Allocate(capacity + 1));
			memcpy(buffer, read_buffer, index);
			memcpy(buffer + index, string_view.GetCString(), string_view.GetLen());
			memcpy(buffer + index + string_view.GetLen(), read_buffer + index, used - index);
			buffer[used + string_view.GetLen()] = '\0';

			ReleaseString();
			Heap.pvt_Buffer = buffer;
			Heap.pvt_Capacity = capacity;
			Heap.pvt_Used = used + string_view.GetLen();
			SetToHeap();
			return *this;
		}

		memmove(buffer + index + string_view.GetLen(), buffer + index, used - index);
		memcpy(buffer + index, string_view.GetCString(), string_view.GetLen());
		buffer[used + string_view.GetLen()] = '\0';
		SetUsed(used + string_view.GetLen());
		return *this;
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Erase(const StaticStringView& string_view)
	{
		return Replace(string_view, "");
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator>& DynamicString<Allocator>::Erase(size_t start_index, Optional<size_t> end_index_optional)
	{
		size_t used = GetUsed();
		size_t end_index = end_index_optional.ValueOr(used);
		end_index = end_index > used ? used : end_index;

		if (start_index >= end_index)
			return *this;
		if (start_index >= used)
			return *this;

		char* buffer = GetString();

		size_t total_capacity_required = (used - (end_index - start_index));
		if ((total_capacity_required < 31) && (!IsLocal()))
		{
			memcpy(SSO.pvt_SSOBuffer, buffer, start_index);
			memcpy(SSO.pvt_SSOBuffer + start_index, buffer + end_index, used - end_index);

			ReleaseString();
			SSO.pvt_SSOBuffer[total_capacity_required] = '\0';
			SSO.pvt_Metadata = static_cast<uint8_t>(total_capacity_required);
			return *this;
		}

		memmove(buffer + start_index, buffer + end_index, used - end_index);

		buffer[total_capacity_required] = '\0';
		SetUsed(total_capacity_required);

		return *this;
	}

	template<destiny::Allocator Allocator>
	const char* DynamicString<Allocator>::GetCString() const noexcept
	{
		if (IsLocal())
			return SSO.pvt_SSOBuffer;
		return Heap.pvt_Buffer;
	}

	template<destiny::Allocator Allocator>
	char* DynamicString<Allocator>::GetString() noexcept
	{
		if (IsLocal())
			return SSO.pvt_SSOBuffer;
		return Heap.pvt_Buffer;
	}

	template<destiny::Allocator Allocator>
	size_t DynamicString<Allocator>::GetUsed() const noexcept
	{
		if (IsLocal())
			return SSO.pvt_Metadata;
		return Heap.pvt_Used;
	}

	template<destiny::Allocator Allocator>
	size_t DynamicString<Allocator>::GetLen() const noexcept
	{
		return GetUsed();
	}

	template<destiny::Allocator Allocator>
	size_t DynamicString<Allocator>::GetCapacity() const noexcept
	{
		if (IsLocal())
			return 30;
		return Heap.pvt_Capacity;
	}

	template<destiny::Allocator Allocator>
	Allocator DynamicString<Allocator>::GetAllocator() const noexcept
	{
		return pvt_Allocator;
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::IsEmpty() const noexcept
	{
		return (GetUsed() == 0);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	const char* DynamicString<Allocator>::MakeCopyOf(const char* string, OtherAllocator allocator)
	{
		return string_detail::MakeCopyOf<OtherAllocator>(string, allocator);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(GetCString(), GetUsed(), start_optional, stop_optional);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(GetCString(), GetUsed(), start_optional, stop_optional);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	String<OtherAllocator> DynamicString<Allocator>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice<OtherAllocator>(GetCString(), GetUsed(), start_optional, stop_optional, step_optional, allocator);
		return String<OtherAllocator>(slice_result.pub_String, slice_result.pub_StringLen, allocator);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> DynamicString<Allocator>::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		return GetSlice<Allocator>(start_optional, stop_optional, step_optional, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	DynamicString<OtherAllocator> DynamicString<Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, OtherAllocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice<OtherAllocator>(GetCString(), GetUsed(), start_optional, stop_optional, step_optional, allocator);
		return DynamicString<OtherAllocator>(slice_result.pub_String, {}, slice_result.pub_StringLen, allocator);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator> DynamicString<Allocator>::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice<Allocator>(GetCString(), GetUsed(), start_optional, stop_optional, step_optional, pvt_Allocator);
		return DynamicString<Allocator>(slice_result.pub_String, {}, slice_result.pub_StringLen, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		const char* string = GetCString();
		Optional<size_t> result = string_detail::Find(string, GetLen(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(string, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		const char* string = GetCString();
		Optional<size_t> result = string_detail::ReverseFind(string, GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(string, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetBeforeFirst(const StaticStringView& string_view) noexcept
	{
		char* string = GetString();
		Optional<size_t> result = string_detail::Find(string, GetLen(), string_view.GetStart(), string_view.GetLen());
		return StringView(string, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetAfterFirst(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetBeforeLast(const StaticStringView& string_view) noexcept
	{
		char* string = GetString();
		Optional<size_t> result = string_detail::ReverseFind(string, GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StringView(string, result.ValueOr(0));
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetAfterLast(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StaticStringView DynamicString<Allocator>::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetLTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	StringView DynamicString<Allocator>::GetRTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	Optional<size_t> DynamicString<Allocator>::Find(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Find(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	Optional<size_t> DynamicString<Allocator>::RFind(const StaticStringView& sequence) const noexcept
	{
		return string_detail::ReverseFind(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	Array<size_t, OtherAllocator> DynamicString<Allocator>::FindAll(const StaticStringView& string_view, OtherAllocator allocator) const noexcept
	{
		return string_detail::FindAll<OtherAllocator>(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> DynamicString<Allocator>::FindAll(const StaticStringView& string_view) const noexcept
	{
		return FindAll<Allocator>(string_view, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	template<destiny::Allocator OtherAllocator>
	Array<size_t, OtherAllocator> DynamicString<Allocator>::RFindAll(const StaticStringView& string_view, OtherAllocator allocator) const noexcept
	{
		return string_detail::RFindAll<OtherAllocator>(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen(), allocator);
	}

	template<destiny::Allocator Allocator>
	Array<size_t, Allocator> DynamicString<Allocator>::RFindAll(const StaticStringView& string_view) const noexcept
	{
		return RFindAll<Allocator>(string_view, pvt_Allocator);
	}

	template<destiny::Allocator Allocator>
	size_t DynamicString<Allocator>::Count(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Count(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
	}

	template<destiny::Allocator Allocator>
	bool DynamicString<Allocator>::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	template<destiny::Allocator Allocator>
	char& DynamicString<Allocator>::Front() noexcept
	{
		return GetString()[0];
	}

	template<destiny::Allocator Allocator>
	char& DynamicString<Allocator>::Back() noexcept
	{
		return GetString()[GetUsed() - 1];
	}

	template<destiny::Allocator Allocator>
	const char& DynamicString<Allocator>::Front() const noexcept
	{
		return GetCString()[0];
	}

	template<destiny::Allocator Allocator>
	const char& DynamicString<Allocator>::Back() const noexcept
	{
		return GetCString()[GetUsed() - 1];
	}

	template<destiny::Allocator Allocator>
	char* DynamicString<Allocator>::begin() noexcept
	{
		return GetString();
	}

	template<destiny::Allocator Allocator>
	char* DynamicString<Allocator>::end() noexcept
	{
		return GetString() + GetUsed();
	}

	template<destiny::Allocator Allocator>
	const char* DynamicString<Allocator>::begin() const noexcept
	{
		return GetCString();
	}

	template<destiny::Allocator Allocator>
	const char* DynamicString<Allocator>::end() const noexcept
	{
		return GetCString() + GetUsed();
	}
}

template<destiny::Allocator Allocator>
std::ostream& operator<<(std::ostream& ostream, const destiny::String<Allocator>& string) noexcept
{
	ostream.write(string.GetCString(), string.GetLen());
	return ostream;
}

template<destiny::Allocator Allocator>
std::ostream& operator<<(std::ostream& ostream, const destiny::DynamicString<Allocator>& string) noexcept
{
	ostream.write(string.GetCString(), string.GetLen());
	return ostream;
}