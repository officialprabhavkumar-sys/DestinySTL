#pragma once

#include "Destiny/Optional.h"
#include "Destiny/Utilities.h"
#include "Destiny/Slice.h"
#include "Destiny/Array.h"

#include <cstring>
#include <iostream>
#include <stdexcept>

namespace destiny
{
	static char NULL_STRING[] = "";

	class StaticStringView;

	class StringView;

	class String;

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

		struct CopyResult;

		[[nodiscard]] CopyResult CopyAndGetLen(const char* string) noexcept;

		[[nodiscard]] char* CopyAndGet(const char* string, size_t string_len);

		[[nodiscard]] const char* MakeCopyOf(const char* string);

		[[nodiscard]] char* Concatenate(const char* first, size_t first_len, const char* second, size_t second_len, Optional<size_t> extra = {});

		Optional<size_t> Find(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		Array<size_t> FindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		Optional<size_t> ReverseFind(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		Array<size_t> RFindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		size_t Count(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		bool StartsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		bool EndsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept;

		struct SliceResult;

		[[nodiscard]] SliceResult GetSlice(const char* string, size_t string_len, destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional);

		struct SliceViewResult;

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
		StaticStringView(const String& string) noexcept;
		StaticStringView(const DynamicString& string) noexcept;

		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		Optional<size_t> Find(const StaticStringView& string_view) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;
		Array<size_t> FindAll(const StaticStringView& string_view) const noexcept;
		Array<size_t> RFindAll(const StaticStringView& string_view) const noexcept;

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

		String GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;
		DynamicString GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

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
		StringView(const String& string) noexcept;
		StringView(const DynamicString& string) noexcept;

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
		Array<size_t> FindAll(const StaticStringView& string_view) const noexcept;
		Array<size_t> RFindAll(const StaticStringView& string_view) const noexcept;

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

		String GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;
		DynamicString GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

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

	class String
	{
		char* pvt_String;
		size_t pvt_StringLen;

		friend class destiny::StringView;
		friend class destiny::StaticStringView;
		friend class destiny::DynamicString;

		void ReleaseString() noexcept; // Deletes pvt_String as long as pvt_String is not destiny::NULL_STRING.

		String(char* string, size_t string_len) noexcept; // Takes ownership of the buffer.

		String& CopyAndSet(const char* start, size_t length, bool release_string);

	public:
		String();
		String(const char* string);
		String(const StaticStringView& view);
		String(const String& other);
		String(String&& other) noexcept;
		~String() noexcept;

		String& operator=(const char* string);
		String& operator=(const StaticStringView& view);
		String& operator=(const String& other);
		String& operator=(String&& other) noexcept;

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

		void TakeOwnershipOf(char* string) noexcept;

		[[nodiscard]] static const char* MakeCopyOf(const char* string);

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		String GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;
		DynamicString GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

		StaticStringView GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterFirstStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetBeforeLastStatic(const StaticStringView& string_view) const noexcept;
		StaticStringView GetAfterLastStatic(const StaticStringView& string_view) const noexcept;

		StaticStringView GetStaticTrimmedView() const noexcept;
		StaticStringView GetStaticLTrimmedView() const noexcept;
		StaticStringView GetStaticRTrimmedView() const noexcept;

		Optional<size_t> Find(const StaticStringView& sequence) const noexcept;
		Optional<size_t> RFind(const StaticStringView& string_view) const noexcept;
		Array<size_t> FindAll(const StaticStringView& string_view) const noexcept;
		Array<size_t> RFindAll(const StaticStringView& string_view) const noexcept;

		size_t Count(const StaticStringView& sequence) const noexcept;

		bool StartsWith(const StaticStringView& string_view) const noexcept;
		bool EndsWith(const StaticStringView& string_view) const noexcept;

		bool Contains(const StaticStringView& string_view) const noexcept;

		void Reset() noexcept;

		String Trim();

		String LTrim();

		String RTrim();

		String Append(const StaticStringView& string_view);

		String Replace(const StaticStringView& to_replace, const StaticStringView& with_replace); //No allocation if to_replace length == with_replace length.

		String Insert(size_t index, const StaticStringView& string_view);

		String Erase(const StaticStringView& string_view);

		String Erase(size_t start_index, Optional<size_t> end_index_optional = {});

		bool IsEmpty() const noexcept;

		const char& Front() const noexcept; // Contract violation if string is empty. Will return null terminator '\0'. In that case modifying it will cause all empty strings to have UB.
		const char& Back() const noexcept; // Access Violation if string is empty.

		const char* begin() const noexcept;
		const char* end() const noexcept;
	};

	class DynamicString
	{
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

		static DynamicString FromOwnedBuffer(char* buffer, size_t used, size_t capacity) noexcept; // Fast. No checking for SSO. Directly takes ownership of the buffer provided and sets mode to heap. No checking of used and capacity or actual buffer size. Provided buffer must have null terminator character in the correct place.

		static DynamicString ConcatenateAndCreateNew(const char* first, size_t first_len, const char* second, size_t second_len);

		friend class destiny::String;

	public:
		DynamicString(destiny::Optional<size_t> desired_capacity = {});
		DynamicString(const char* string, destiny::Optional<size_t> desired_capacity = {}, destiny::Optional<size_t> string_len_optional = {});
		DynamicString(const StaticStringView& string, destiny::Optional<size_t> desired_capacity = {});
		DynamicString(const DynamicString& other, destiny::Optional<size_t> desired_capacity = {});
		DynamicString(DynamicString&& other) noexcept;
		~DynamicString() noexcept;

		DynamicString& operator=(const StaticStringView& string_view);
		DynamicString& operator=(const DynamicString& other);
		DynamicString& operator=(DynamicString&& other) noexcept;

		char& operator[](size_t index) noexcept; //fast.
		const char& operator[](size_t index) const noexcept; //fast.

		bool operator==(const StaticStringView& other) const noexcept;
		bool operator!=(const StaticStringView& other) const noexcept;
		bool operator<(const StaticStringView& other) const noexcept;
		bool operator>(const StaticStringView& other) const noexcept;
		bool operator<=(const StaticStringView& other) const noexcept;
		bool operator>=(const StaticStringView& other) const noexcept;

		DynamicString operator+(const StaticStringView& string_view) const;
		DynamicString& operator+=(const StaticStringView& string);

		explicit  operator bool() const noexcept;

		bool IsLocal() const noexcept;

		DynamicString& Append(const StaticStringView& string_view);

		void ShrinkToFit();

		void Resize(size_t new_capacity);

		DynamicString& Reserve(size_t amount);

		DynamicString& Reset() noexcept;

		void Clear() noexcept;

		DynamicString& Trim() noexcept; // Inplace, no allocation.

		DynamicString& LTrim() noexcept; // Inplace, no allocation.

		DynamicString& RTrim() noexcept; // Inplace, no allocation.

		DynamicString& Replace(const StaticStringView& to_replace, const StaticStringView& with_replace);

		DynamicString& Insert(size_t index, const StaticStringView& string_view);

		DynamicString& Erase(const StaticStringView& string_view);

		DynamicString& Erase(size_t start_index, Optional<size_t> end_index = {});

		const char* GetCString() const noexcept;

		char* GetString() noexcept;

		size_t GetUsed() const noexcept;
		size_t GetLen() const noexcept; // Same as GetUsed. Convenience method.
		size_t GetCapacity() const noexcept;

		bool IsEmpty() const noexcept;

		[[nodiscard]] static const char* MakeCopyOf(const char* string);

		StaticStringView GetStaticStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;
		StringView GetStringView(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}) const noexcept;

		String GetSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;
		DynamicString GetDynamicSlice(destiny::Optional<long long> start_optional = {}, destiny::Optional<long long> stop_optional = {}, destiny::Optional<long long> step_optional = {}) const;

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
		Array<size_t> FindAll(const StaticStringView& string_view) const noexcept;
		Array<size_t> RFindAll(const StaticStringView& string_view) const noexcept;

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