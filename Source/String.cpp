#include "pch.h"

#include "Destiny/SharedDetail.h"
#include "Destiny/String.h"

namespace destiny
{
	void Print(const StaticStringView& view) noexcept
	{
		std::cout.put('"');
		std::cout.write(view.GetStart(), view.GetLen());
		std::cout.put('"');
		std::cout.put('\n');
	}

	// string_detail Implementation.

	namespace string_detail
	{
		bool Equals(const char* first, size_t first_len, const char* second, size_t second_len) noexcept
		{
			if (first_len != second_len)
				return false;

			return memcmp(first, second, first_len) == 0;
		}

		bool LessThan(const char* first, size_t first_len, const char* second, size_t second_len) noexcept
		{
			size_t min = utilities::TwoMin(first_len, second_len);
			int compare_result = memcmp(first, second, min);
			if (compare_result < 0)
				return true;
			if (compare_result > 0)
				return false;
			if (first_len < second_len)
				return true;
			return false;
		}

		bool MoreThan(const char* first, size_t first_len, const char* second, size_t second_len) noexcept
		{
			size_t min = utilities::TwoMin(first_len, second_len);
			int compare_result = memcmp(first, second, min);
			if (compare_result > 0)
				return true;
			if (compare_result < 0)
				return false;
			if (first_len > second_len)
				return true;
			return false;
		}

		bool LessThanOrEqual(const char* first, size_t first_len, const char* second, size_t second_len) noexcept
		{
			size_t min = utilities::TwoMin(first_len, second_len);
			int compare_result = memcmp(first, second, min);
			if (compare_result < 0)
				return true;
			if (compare_result > 0)
				return false;
			if (first_len <= second_len)
				return true;
			return false;
		}

		bool MoreThanOrEqual(const char* first, size_t first_len, const char* second, size_t second_len) noexcept
		{
			size_t min = utilities::TwoMin(first_len, second_len);
			int compare_result = memcmp(first, second, min);
			if (compare_result > 0)
				return true;
			if (compare_result < 0)
				return false;
			if (first_len >= second_len)
				return true;
			return false;
		}

		size_t FindStringLen(const char* string) noexcept
		{
			return std::strlen(string); // temporary redirect to strlen.
		}

		Optional<size_t> Find(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return {};

			size_t possible_search_length = ((string_len - sequence_len) + 1);

			for (size_t i = 0; i < possible_search_length; i++)
			{
				if (string[i] != sequence[0])
					continue;

				if (memcmp(string + i, sequence, sequence_len) == 0)
					return i;
			}

			return {};
		}

		Optional<size_t> ReverseFind(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return {}; // Sequence : "World", sequence_len : 5;

			size_t last = string_len + 1; // String : "Hello World!", string_len : 12, last : 12 + 1 : 13;

			for (size_t i = sequence_len; i < last; i++) // i = 5, i < 13, range : [5, 6, 7, 8, 9, 10, 11, 12];
			{
				size_t index = string_len - i; // 12 - 5 = 7; string[7] = 'o';
				if (string[index] != sequence[0])
					continue;

				if (memcmp(string + (index), sequence, sequence_len) == 0)
					return index;
			}

			return {};
		}

		size_t Count(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return 0;

			size_t possible_search_length = ((string_len - sequence_len) + 1);

			size_t count = 0;

			for (size_t i = 0; i < possible_search_length; i++)
			{
				if (string[i] != sequence[0])
					continue;

				if (memcmp(string + i, sequence, sequence_len) == 0)
				{
					count++;
					i += (sequence_len - 1);
				}
			}

			return count;
		}

		bool StartsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return false;

			return (memcmp(string, sequence, sequence_len) == 0);
		}

		bool EndsWith(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return false;

			return (memcmp(string + (string_len - sequence_len), sequence, sequence_len) == 0);
		}

		SliceViewResult GetAccessAndStartFor(const char* string, size_t string_len, destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) noexcept
		{
			long long signed_string_len = static_cast<long long>(string_len);

			long long start = start_optional.ValueOr(0);
			long long stop = stop_optional.ValueOr(signed_string_len);

			start = start < 0 ? signed_string_len + start : start;
			stop = stop < 0 ? signed_string_len + stop : stop;

			start = start < 0 ? 0 : start;

			if (start >= signed_string_len)
				return SliceViewResult(string, 0);

			if (stop < start)
				return SliceViewResult(string, 0);

			stop = stop > signed_string_len ? signed_string_len : stop;

			size_t access_limit = static_cast<size_t>(stop - start);

			return SliceViewResult(string + start, access_limit);
		}

		SliceViewResult GetAccessAndStartForTrimmedView(const char* string, size_t string_len) noexcept
		{
			if (string_len == 0)
				return SliceViewResult(string, 0);

			size_t start_not_space = 0;
			size_t end_not_space = string_len - 1;
			while (string[start_not_space] == ' ') start_not_space++;

			if (start_not_space == string_len)
				return SliceViewResult(string, 0);

			while (string[end_not_space] == ' ') end_not_space--;
			end_not_space++;
			return SliceViewResult(string + start_not_space, end_not_space - start_not_space);
		}

		SliceViewResult GetAccessAndStartForLTrimmedView(const char* string, size_t string_len) noexcept
		{
			if (string_len == 0)
				return SliceViewResult(string, 0);

			size_t start_not_space = 0;
			while (string[start_not_space] == ' ') start_not_space++;
			return SliceViewResult(string + start_not_space, string_len - start_not_space);
		}

		SliceViewResult GetAccessAndStartForRTrimmedView(const char* string, size_t string_len) noexcept
		{
			if (string_len == 0)
				return SliceViewResult(string, 0);

			size_t end_not_space = string_len - 1;
			while (string[end_not_space] == ' ') end_not_space--;
			end_not_space++;
			return SliceViewResult(string, end_not_space);
		}

		SliceViewResult GetAccessAndStartAfterFirstMatch(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			Optional<size_t> result = Find(string, string_len, sequence, sequence_len);

			if (!result.HasValue())
				return SliceViewResult(string, 0);

			size_t result_index = result.Value() + sequence_len;

			return SliceViewResult(string + result_index, string_len - result_index);
		}

		SliceViewResult GetAccessAndStartAfterLastMatch(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			Optional<size_t> result = ReverseFind(string, string_len, sequence, sequence_len);

			if (!result.HasValue())
				return SliceViewResult(string, 0);

			size_t result_index = result.Value() + sequence_len;

			return SliceViewResult(string + result_index, string_len - result_index);
		}
	}

	//Static String View Implementation.

	StaticStringView::StaticStringView(const char* start) noexcept
		: pvt_Start(start), pvt_Length(string_detail::FindStringLen(start))
	{}

	StaticStringView::StaticStringView(const char* string, size_t length) noexcept
		: pvt_Start(string), pvt_Length(length)
	{}

	StaticStringView::StaticStringView(const StaticStringView& other) noexcept
		: pvt_Start(other.pvt_Start), pvt_Length(other.pvt_Length)
	{}

	StaticStringView::StaticStringView(const StringView& string_view) noexcept
		: pvt_Start(string_view.GetStart()), pvt_Length(string_view.GetLen())
	{}

	const char& StaticStringView::operator[](size_t index) const noexcept
	{
		return pvt_Start[index];
	}

	bool StaticStringView::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length);
	}

	bool StaticStringView::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length));
	}

	bool StaticStringView::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length);
	}

	bool StaticStringView::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length);
	}

	bool StaticStringView::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length);
	}

	bool StaticStringView::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(pvt_Start, pvt_Length, other.pvt_Start, other.pvt_Length);
	}

	Optional<size_t> StaticStringView::Find(const StaticStringView& string_view) const noexcept
	{
		return string_detail::Find(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}
	
	Optional<size_t> StaticStringView::RFind(const StaticStringView& string_view) const noexcept
	{
		return string_detail::ReverseFind(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	size_t StaticStringView::Count(const StaticStringView& string_view) const noexcept
	{
		return string_detail::Count(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StaticStringView::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StaticStringView::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StaticStringView::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	StaticStringView::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	bool StaticStringView::IsEmpty() const noexcept
	{
		return (pvt_Length == 0);
	}

	const char* StaticStringView::GetStart() const noexcept
	{
		return pvt_Start;
	}

	const char* StaticStringView::GetCString() const noexcept
	{
		return pvt_Start;
	}

	size_t StaticStringView::GetLen() const noexcept
	{
		return pvt_Length;
	}

	const char& StaticStringView::Get(long long index) const
	{
		return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
	}

	StaticStringView StaticStringView::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::Find(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_Start, result.ValueOr(0));
	}

	StaticStringView StaticStringView::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView StaticStringView::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::ReverseFind(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_Start, result.ValueOr(0));
	}

	StaticStringView StaticStringView::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView StaticStringView::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(pvt_Start, pvt_Length, start_optional, stop_optional); // Safe, no modification happens.
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView StaticStringView::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView StaticStringView::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView StaticStringView::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	const char& StaticStringView::Front() const noexcept
	{
		return pvt_Start[0];
	}

	const char& StaticStringView::Back() const noexcept
	{
		return pvt_Start[pvt_Length - 1];
	}

	const char* StaticStringView::begin() const noexcept
	{
		return pvt_Start;
	}

	const char* StaticStringView::end() const noexcept
	{
		return pvt_Start + pvt_Length;
	}

	// StringView Implementation.

	StringView::StringView(char* start) noexcept
		: pvt_Start(start), pvt_Length(string_detail::FindStringLen(start))
	{}

	StringView::StringView(char* start, size_t length) noexcept
		: pvt_Start(start), pvt_Length(length)
	{}

	char& StringView::operator[](size_t index) noexcept //fast.
	{
		return pvt_Start[index];
	}

	const char& StringView::operator[](size_t index) const noexcept //fast.
	{
		return pvt_Start[index];
	}

	bool StringView::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(pvt_Start, pvt_Length, other.GetStart(), other.GetLen());
	}

	bool StringView::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(pvt_Start, pvt_Length, other.GetStart(), other.GetLen()));
	}

	bool StringView::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(pvt_Start, pvt_Length, other.GetStart(), other.GetLen());
	}

	bool StringView::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(pvt_Start, pvt_Length, other.GetStart(), other.GetLen());
	}

	bool StringView::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(pvt_Start, pvt_Length, other.GetStart(), other.GetLen());
	}

	bool StringView::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(pvt_Start, pvt_Length, other.GetStart(), other.GetLen());
	}

	Optional<size_t> StringView::Find(const StaticStringView& string_view) const noexcept
	{
		return string_detail::Find(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	Optional<size_t> StringView::RFind(const StaticStringView& string_view) const noexcept
	{
		return string_detail::ReverseFind(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	size_t StringView::Count(const StaticStringView& string_view) const noexcept
	{
		return string_detail::Count(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StringView::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StringView::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	bool StringView::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	StringView::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	bool StringView::IsEmpty() const noexcept
	{
		return (pvt_Length == 0);
	}

	const char* StringView::GetStart() const noexcept
	{
		return pvt_Start;
	}

	const char* StringView::GetCString() const noexcept
	{
		return pvt_Start;
	}

	char* StringView::GetString() noexcept
	{
		return pvt_Start;
	}

	size_t StringView::GetLen() const noexcept
	{
		return pvt_Length;
	}

	char& StringView::Get(long long index)
	{
		return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
	}

	const char& StringView::Get(long long index) const
	{
		return pvt_Start[shared_detail::VerifyAndNormalizeIndex(index, pvt_Length)];
	}

	StaticStringView StringView::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(pvt_Start, pvt_Length, start_optional, stop_optional);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StringView StringView::GetStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(pvt_Start, pvt_Length, start_optional, stop_optional);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	template<destiny::Allocator Allocator>
	String<Allocator> StringView::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	template<destiny::Allocator Allocator>
	DynamicString<Allocator> StringView::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional, Allocator allocator) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return DynamicString(slice_result.pub_String, {}, slice_result.pub_StringLen);
	}

	StaticStringView StringView::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::Find(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_Start, result.ValueOr(0));
	}

	StaticStringView StringView::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView StringView::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::ReverseFind(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_Start, result.ValueOr(0));
	}

	StaticStringView StringView::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StringView StringView::GetBeforeFirst(const StaticStringView& string_view) noexcept
	{
		Optional<size_t> result = string_detail::Find(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StringView(pvt_Start, result.ValueOr(0));
	}

	StringView StringView::GetAfterFirst(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	StringView StringView::GetBeforeLast(const StaticStringView& string_view) noexcept
	{
		Optional<size_t> result = string_detail::ReverseFind(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StringView(pvt_Start, result.ValueOr(0));
	}

	StringView StringView::GetAfterLast(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	StaticStringView StringView::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView StringView::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView StringView::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_Start, pvt_Length);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StringView StringView::GetTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_Start, pvt_Length);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	StringView StringView::GetLTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_Start, pvt_Length);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	StringView StringView::GetRTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_Start, pvt_Length);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	char& StringView::Front() noexcept
	{
		return pvt_Start[0];
	}

	char& StringView::Back() noexcept
	{
		return pvt_Start[pvt_Length - 1];
	}

	const char& StringView::Front() const noexcept
	{
		return pvt_Start[0];
	}

	const char& StringView::Back() const noexcept
	{
		return pvt_Start[pvt_Length - 1];
	}

	char* StringView::begin() noexcept
	{
		return pvt_Start;
	}

	char* StringView::end() noexcept
	{
		return pvt_Start + pvt_Length;
	}

	const char* StringView::begin() const noexcept
	{
		return pvt_Start;
	}

	const char* StringView::end() const noexcept
	{
		return pvt_Start + pvt_Length;
	}
}

bool operator==(const char* first, const destiny::StaticStringView& second) noexcept
{
	return destiny::string_detail::Equals(first, destiny::string_detail::FindStringLen(first), second.GetStart(), second.GetLen());
}

bool operator!=(const char* first, const destiny::StaticStringView& second) noexcept
{
	return !(destiny::string_detail::Equals(first, destiny::string_detail::FindStringLen(first), second.GetStart(), second.GetLen()));
}

std::ostream& operator<<(std::ostream& ostream, const destiny::StaticStringView& string) noexcept
{
	ostream.write(string.GetStart(), string.GetLen());
	return ostream;
}