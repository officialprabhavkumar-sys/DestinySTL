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

		struct CopyResult
		{
			char* pub_String;
			size_t pub_StringLen;

			CopyResult(char* string, size_t length) noexcept
				: pub_String(string), pub_StringLen(length)
			{}
		};

		CopyResult CopyAndGetLen(const char* string) noexcept
		{
			size_t string_len = FindStringLen(string);
			char* new_string = new char[string_len + 1];
			if (string_len != 0)
				memcpy(new_string, string, string_len);
			new_string[string_len] = '\0';
			return { new_string, string_len };
		}

		char* CopyAndGet(const char* string, size_t string_len)
		{
			char* new_string = new char[string_len + 1];
			memcpy(new_string, string, string_len);
			new_string[string_len] = '\0';
			return new_string;
		}

		const char* MakeCopyOf(const char* string)
		{
			if (string == nullptr)
				return new char{ '\0' };

			CopyResult copy_result = CopyAndGetLen(string);
			return copy_result.pub_String;
		}

		char* Concatenate(const char* first, size_t first_len, const char* second, size_t second_len, Optional<size_t> extra)
		{
			char* new_string = new char[first_len + second_len + extra.ValueOr(0) + 1];

			std::memcpy(new_string, first, first_len);
			std::memcpy(new_string + first_len, second, second_len);
			new_string[first_len + second_len] = '\0';

			return new_string;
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

		Array<size_t> FindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return { 0 };

			size_t possible_search_length = ((string_len - sequence_len) + 1);

			Array<size_t> array{ Count(string, string_len, sequence, sequence_len) };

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
		
		Array<size_t> RFindAll(const char* string, size_t string_len, const char* sequence, size_t sequence_len) noexcept
		{
			if (sequence_len > string_len || sequence_len == 0)
				return { 0 };

			size_t last = string_len + 1;

			Array<size_t> array{ Count(string, string_len, sequence, sequence_len) };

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

		struct SliceResult
		{
			char* pub_String;
			size_t pub_StringLen;

			SliceResult(char* string, size_t string_len)
				: pub_String(string), pub_StringLen(string_len)
			{}
		};

		SliceResult GetSlice(const char* string, size_t string_len, destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional)
		{
			ResolvedSlice resolved_slice = Slice(start_optional, stop_optional, step_optional).Normalize(static_cast<long long>(string_len));

			if (resolved_slice.IsEmpty())
				return SliceResult(new char{ '\0' }, 0);

			long long new_string_len = resolved_slice.Length();

			char* new_string = new char[new_string_len + 1];

			for (long long i = 0; i < new_string_len; i++)
			{
				new_string[i] = string[resolved_slice.pub_Start + (resolved_slice.pub_Step * i)];
			}
			new_string[new_string_len] = '\0';

			return SliceResult(new_string, new_string_len);
		}

		struct SliceViewResult
		{
			const char* pub_Start;
			size_t pub_AccessLimit;

			SliceViewResult(const char* start, size_t access_limit)
				: pub_Start(start), pub_AccessLimit(access_limit)
			{}
		};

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

	StaticStringView::StaticStringView(const String& string) noexcept
		: pvt_Start(string.GetCString()), pvt_Length(string.GetLen())
	{}

	StaticStringView::StaticStringView(const DynamicString& string) noexcept
		: pvt_Start(string.GetCString()), pvt_Length(string.GetUsed())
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

	Array<size_t> StaticStringView::FindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::FindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	Array<size_t> StaticStringView::RFindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::RFindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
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

	String StaticStringView::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	DynamicString StaticStringView::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return DynamicString(slice_result.pub_String, {}, slice_result.pub_StringLen);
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

	StringView::StringView(const String& string) noexcept
		: pvt_Start(const_cast<char*>(string.GetCString())), pvt_Length(string.GetLen())
	{}

	StringView::StringView(const DynamicString& string) noexcept
		: pvt_Start(const_cast<char*>(string.GetCString())), pvt_Length(string.GetUsed())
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

	Array<size_t> StringView::FindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::FindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
	}

	Array<size_t> StringView::RFindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::RFindAll(pvt_Start, pvt_Length, string_view.GetStart(), string_view.GetLen());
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

	String StringView::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_Start, pvt_Length, start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	DynamicString StringView::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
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

	// String Implementation.

	void String::ReleaseString() noexcept // Deletes pvt_String as long as pvt_String is not destiny::NULL_STRING.
	{
		if (pvt_String != &destiny::NULL_STRING[0]) delete[] pvt_String;
	}

	String& String::CopyAndSet(const char* start, size_t length, bool release_string)
	{
		char* new_string = new char[length + 1];

		memcpy(new_string, start, length);
		new_string[length] = '\0';

		if (release_string)
			ReleaseString();
		pvt_String = new_string;
		pvt_StringLen = length;

		return *this;
	}

	String::String()
		: pvt_String(destiny::NULL_STRING), pvt_StringLen(0)
	{}

	String::String(char* string, size_t string_len) noexcept
		: pvt_String(string), pvt_StringLen(string_len)
	{}

	String::String(const char* string)
	{
		string_detail::CopyResult copy_result = string_detail::CopyAndGetLen(string);
		pvt_String = copy_result.pub_String;
		pvt_StringLen = copy_result.pub_StringLen;
	}

	String::String(const StaticStringView& view)
		: pvt_String(string_detail::CopyAndGet(view.GetCString(), view.GetLen())), pvt_StringLen(view.GetLen())
	{}

	String::String(const String& other)
		: pvt_String(string_detail::CopyAndGet(other.GetCString(), other.GetLen())), pvt_StringLen(other.GetLen())
	{}

	String::String(String&& other) noexcept
		: pvt_String(other.pvt_String), pvt_StringLen(other.pvt_StringLen)
	{
		other.pvt_String = destiny::NULL_STRING;
		other.pvt_StringLen = 0;
	}

	String::~String() noexcept
	{
		ReleaseString();
	}

	String& String::operator=(const char* string)
	{
		if (string == nullptr)
		{
			ReleaseString();
			pvt_String = new char{ '\0' };
			pvt_StringLen = 0;
			return *this;
		}

		string_detail::CopyResult copy_result = string_detail::CopyAndGetLen(string);

		ReleaseString();
		pvt_String = copy_result.pub_String;
		pvt_StringLen = copy_result.pub_StringLen;
		return *this;
	}

	String& String::operator=(const StaticStringView& view)
	{
		return CopyAndSet(view.GetStart(), view.GetLen(), true);
	}

	String& String::operator=(const String& other)
	{
		if (&other == this)
			return *this;

		return CopyAndSet(other.pvt_String, other.pvt_StringLen, true);
	}

	String& String::operator=(String&& other) noexcept
	{
		if (&other == this)
			return *this;

		ReleaseString();

		pvt_String = other.pvt_String;
		pvt_StringLen = other.pvt_StringLen;

		other.pvt_String = destiny::NULL_STRING;
		other.pvt_StringLen = 0;

		return *this;
	}

	const char& String::operator[](size_t index) const noexcept //fast.
	{
		return pvt_String[index];
	}

	bool String::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	bool String::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen()));
	}

	bool String::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	bool String::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	bool String::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	bool String::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen());
	}

	String String::operator+(const StaticStringView& other) const
	{
		return String(string_detail::Concatenate(pvt_String, pvt_StringLen, other.GetStart(), other.GetLen()), pvt_StringLen + other.GetLen());
	}

	String::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	const char* String::GetCString() const noexcept
	{
		return pvt_String;
	}

	size_t String::GetLen() const noexcept
	{
		return pvt_StringLen;
	}

	const char& String::Get(long long index) const // safe, supports negative indexing.
	{
		return pvt_String[shared_detail::VerifyAndNormalizeIndex(index, pvt_StringLen)];
	}

	void String::TakeOwnershipOf(char* string) noexcept
	{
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

	const char* String::MakeCopyOf(const char* string)
	{
		return string_detail::MakeCopyOf(string);
	}

	StaticStringView String::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(pvt_String, pvt_StringLen, start_optional, stop_optional);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	String String::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_String, pvt_StringLen, start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	DynamicString String::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(pvt_String, pvt_StringLen, start_optional, stop_optional, step_optional);
		return DynamicString(slice_result.pub_String, {}, slice_result.pub_StringLen);
	}

	StaticStringView String::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::Find(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_String, result.ValueOr(0));
	}

	StaticStringView String::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView String::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		Optional<size_t> result = string_detail::ReverseFind(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(pvt_String, result.ValueOr(0));
	}

	StaticStringView String::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView String::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView String::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView String::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_String, pvt_StringLen);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	Optional<size_t> String::Find(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Find(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	Optional<size_t> String::RFind(const StaticStringView& sequence) const noexcept
	{
		return string_detail::ReverseFind(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	Array<size_t> String::FindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::FindAll(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	Array<size_t> String::RFindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::RFindAll(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	size_t String::Count(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Count(pvt_String, pvt_StringLen, sequence.GetStart(), sequence.GetLen());
	}

	bool String::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	bool String::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen());
	}

	bool String::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	void String::Reset() noexcept
	{
		ReleaseString();
		pvt_String = destiny::NULL_STRING;
		pvt_StringLen = 0;
	}

	String String::Trim()
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(pvt_String, pvt_StringLen);
		return String(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit);
	}

	String String::LTrim()
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(pvt_String, pvt_StringLen);
		return String(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit);
	}

	String String::RTrim()
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(pvt_String, pvt_StringLen);
		return String(string_detail::CopyAndGet(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit), slice_view_result.pub_AccessLimit);
	}

	String String::Append(const StaticStringView& string_view)
	{
		return String(string_detail::Concatenate(pvt_String, pvt_StringLen, string_view.GetStart(), string_view.GetLen()), pvt_StringLen + string_view.GetLen());
	}

	String String::Replace(const StaticStringView& to_replace, const StaticStringView& with_replace)
	{
		// if string : "Hello World!", to_replace = "Hello", with_replace = "a";
		if (to_replace.GetLen() == 0 || pvt_StringLen == 0)
			return *this;

		size_t count = Count(to_replace); // count of "Hello" = 1;
		if (count == 0)
			return *this;

		size_t read_index = 0;
		size_t write_index = 0;
		char* write_string;
		size_t possible_replace_length = (pvt_StringLen - to_replace.GetLen()) + 1; // 12 - 5 + 1 = 8;
		write_string = new char[((pvt_StringLen + (with_replace.GetLen() * count)) - (to_replace.GetLen() * count)) + 1];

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

	String String::Insert(size_t index, const StaticStringView& string_view)
	{
		if (index > pvt_StringLen)
			throw std::out_of_range("Index out of range.");
		if (string_view.GetLen() == 0)
			return *this;
		if (index == pvt_StringLen)
			return Append(string_view);

		char* buffer = new char[pvt_StringLen + string_view.GetLen() + 1];
		memcpy(buffer, pvt_String, index);
		memcpy(buffer + index, string_view.GetCString(), string_view.GetLen());
		memcpy(buffer + index + string_view.GetLen(), pvt_String + index, pvt_StringLen - index);
		buffer[pvt_StringLen + string_view.GetLen()] = '\0';

		return String(buffer, pvt_StringLen + string_view.GetLen());
	}

	String String::Erase(const StaticStringView& string_view)
	{
		return Replace(string_view, "");
	}

	String String::Erase(size_t start_index, Optional<size_t> end_index_optional)
	{
		size_t end_index = end_index_optional.ValueOr(GetLen());
		end_index = end_index > GetLen() ? GetLen() : end_index;

		if (start_index >= end_index)
			return *this;
		if (start_index >= GetLen())
			return *this;

		size_t new_length = (GetLen() - (end_index - start_index));

		char* new_string = new char[new_length + 1];

		memcpy(new_string, pvt_String, start_index);
		memcpy(new_string + start_index, pvt_String + end_index, GetLen() - end_index);
		new_string[new_length] = '\0';

		return String(new_string, new_length);
	}

	bool String::IsEmpty() const noexcept
	{
		return (pvt_StringLen == 0);
	}

	const char& String::Front() const noexcept
	{
		return pvt_String[0];
	}

	const char& String::Back() const noexcept // Access Violation if string is empty.
	{
		return pvt_String[pvt_StringLen - 1];
	}

	const char* String::begin() const noexcept
	{
		return pvt_String;
	}

	const char* String::end() const noexcept
	{
		return pvt_String + pvt_StringLen;
	}

	// DynamicString Implementation.

	void DynamicString::SetToLocal() noexcept // Remove later if not in use.
	{
		SSO.pvt_Metadata &= ~(1 << 7);
	}

	void DynamicString::SetToHeap() noexcept
	{
		SSO.pvt_Metadata |= (1 << 7);
	}

	void DynamicString::SetUsed(size_t new_used) noexcept
	{
		if (IsLocal())
		{
			SSO.pvt_Metadata = static_cast<uint8_t>(new_used);
			return;
		}
		Heap.pvt_Used = new_used;
	}

	void DynamicString::ReleaseString() noexcept
	{
		if (!IsLocal()) delete[] Heap.pvt_Buffer;
	}

	void DynamicString::ToSSO(const char* string, size_t string_len) noexcept
	{
		memcpy(SSO.pvt_SSOBuffer, string, string_len);
		SSO.pvt_SSOBuffer[string_len] = '\0';
		SSO.pvt_Metadata = static_cast<uint8_t>(string_len); // No need to use SetToLocal.
	}

	void DynamicString::CopyAndSetNew(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional)
	{
		size_t desired_capacity = desired_capacity_optional.ValueOr(string_len);
		desired_capacity = string_len > desired_capacity ? string_len : desired_capacity;
		if (desired_capacity < 31)
		{
			ToSSO(string, string_len);
			return;
		}

		desired_capacity = desired_capacity == string_len ? desired_capacity * 2 : desired_capacity;

		char* new_string = new char[desired_capacity + 1];
		memcpy(new_string, string, string_len);
		new_string[string_len] = '\0';

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = string_len;
		Heap.pvt_Capacity = desired_capacity;
		SetToHeap();
	}

	void DynamicString::CopyAndSet(const char* string, size_t string_len, destiny::Optional<size_t> desired_capacity_optional)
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

		char* new_string = new char[desired_capacity + 1];
		memcpy(new_string, string, string_len);
		new_string[string_len] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = string_len;
		Heap.pvt_Capacity = desired_capacity;
		SetToHeap();
	}

	void DynamicString::HeapResizeNoNewCompute(size_t new_capacity, size_t used, const char* copy_src) // Helper for Append. No new compute for new_used or copy source.
	{
		char* new_string = new char[new_capacity + 1];

		memcpy(new_string, copy_src, used);
		new_string[used] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = used;
		Heap.pvt_Capacity = new_capacity;
		SetToHeap();
	}

	void DynamicString::HeapResize(size_t new_capacity)
	{
		char* new_string = new char[new_capacity + 1];

		size_t new_used = new_capacity < GetUsed() ? new_capacity : GetUsed();

		memcpy(new_string, GetCString(), new_used);
		new_string[new_used] = '\0';

		ReleaseString();

		Heap.pvt_Buffer = new_string;
		Heap.pvt_Used = new_used;
		Heap.pvt_Capacity = new_capacity;
		SetToHeap();
	}

	void DynamicString::SetToTrimmedView(string_detail::SliceViewResult slice_view_result, char* buffer, size_t used)
	{
		if (slice_view_result.pub_AccessLimit == used)
			return;
		if (slice_view_result.pub_AccessLimit < 31 && (!IsLocal())) // SSO.
		{
			memcpy(SSO.pvt_SSOBuffer, slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
			SSO.pvt_SSOBuffer[slice_view_result.pub_AccessLimit] = '\0';
			ReleaseString(); // Invalidates the view.
			SSO.pvt_Metadata = static_cast<uint8_t>(slice_view_result.pub_AccessLimit);
		}

		// Heap.
		memmove(buffer, slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
		buffer[slice_view_result.pub_AccessLimit] = '\0';
		Heap.pvt_Used = slice_view_result.pub_AccessLimit;
	}

	DynamicString DynamicString::FromOwnedBuffer(char* buffer, size_t used, size_t capacity) noexcept
	{
		DynamicString string{};
		string.Heap.pvt_Buffer = buffer;
		string.Heap.pvt_Used = used;
		string.Heap.pvt_Capacity = capacity;
		string.SetToHeap();
		return string;
	}

	DynamicString DynamicString::ConcatenateAndCreateNew(const char* first, size_t first_len, const char* second, size_t second_len)
	{
		if (first_len + second_len < 31)
		{
			DynamicString new_string(first, first_len, first_len);
			new_string.Append(StaticStringView(second, second_len));
			return new_string;
		}

		return FromOwnedBuffer(string_detail::Concatenate(first, first_len, second, second_len, first_len + second_len), first_len + second_len, ((first_len + second_len) * 2));
	}

	DynamicString::DynamicString(destiny::Optional<size_t> desired_capacity)
	{
		if (desired_capacity.ValueOr(30) < 31)
		{
			SSO.pvt_SSOBuffer[0] = '\0';
			SSO.pvt_Metadata = 0;
			return;
		}

		Heap.pvt_Buffer = new char[desired_capacity.Value() + 1];
		Heap.pvt_Buffer[0] = '\0';
		Heap.pvt_Used = 0;
		Heap.pvt_Capacity = desired_capacity.Value();
		SetToHeap();
	}

	DynamicString::DynamicString(const char* string, destiny::Optional<size_t> desired_capacity, destiny::Optional<size_t> string_len_optional)
	{
		size_t string_len = string_len_optional.HasValue() ? string_len_optional.Value() : string_detail::FindStringLen(string);
		CopyAndSetNew(string, string_len, desired_capacity);
	}

	DynamicString::DynamicString(const StaticStringView& string, destiny::Optional<size_t> desired_capacity)
	{
		CopyAndSetNew(string.GetStart(), string.GetLen(), desired_capacity);
	}

	DynamicString::DynamicString(const DynamicString& other, destiny::Optional<size_t> desired_capacity)
	{
		CopyAndSetNew(other.GetCString(), other.GetUsed(), desired_capacity.ValueOr(other.GetCapacity()));
	}

	DynamicString::DynamicString(DynamicString&& other) noexcept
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


	DynamicString::~DynamicString() noexcept
	{
		ReleaseString();
	}

	DynamicString& DynamicString::operator=(const StaticStringView& string_view)
	{
		CopyAndSet(string_view.GetStart(), string_view.GetLen());
		return *this;
	}

	DynamicString& DynamicString::operator=(const DynamicString& other)
	{
		if (&other == this)
			return *this;

		CopyAndSet(other.GetCString(), other.GetUsed(), other.GetCapacity());
		return *this;
	}

	DynamicString& DynamicString::operator=(DynamicString&& other) noexcept
	{
		if (&other == this)
			return *this;

		ReleaseString();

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

	char& DynamicString::operator[](size_t index) noexcept //fast.
	{
		return GetString()[index];
	}

	const char& DynamicString::operator[](size_t index) const noexcept //fast.
	{
		return GetCString()[index];
	}

	bool DynamicString::operator==(const StaticStringView& other) const noexcept
	{
		return string_detail::Equals(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	bool DynamicString::operator!=(const StaticStringView& other) const noexcept
	{
		return !(string_detail::Equals(GetCString(), GetUsed(), other.GetStart(), other.GetLen()));
	}

	bool DynamicString::operator<(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThan(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	bool DynamicString::operator>(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThan(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	bool DynamicString::operator<=(const StaticStringView& other) const noexcept
	{
		return string_detail::LessThanOrEqual(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	bool DynamicString::operator>=(const StaticStringView& other) const noexcept
	{
		return string_detail::MoreThanOrEqual(GetCString(), GetUsed(), other.GetStart(), other.GetLen());
	}

	DynamicString DynamicString::operator+(const StaticStringView& string_view) const
	{
		return ConcatenateAndCreateNew(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
	}

	DynamicString& DynamicString::operator+=(const StaticStringView& string)
	{
		Append(string);
		return *this;
	}

	DynamicString::operator bool() const noexcept
	{
		return !(IsEmpty());
	}

	bool DynamicString::IsLocal() const noexcept
	{
		return !((SSO.pvt_Metadata >> 7) & 1);
	}

	DynamicString& DynamicString::Append(const StaticStringView& string_view)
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

	void DynamicString::ShrinkToFit()
	{
		if (IsLocal())
			return;
		if (Heap.pvt_Used < 31)
		{
			char* string = Heap.pvt_Buffer;
			ToSSO(string, Heap.pvt_Used);
			delete[] string;
			return;
		}
		if (Heap.pvt_Used == Heap.pvt_Capacity)
			return;
		HeapResize(Heap.pvt_Used);
	}

	void DynamicString::Resize(size_t new_capacity)
	{
		if (new_capacity < 31)
		{
			if (IsLocal())
				return;
			char* string = Heap.pvt_Buffer;
			ToSSO(string, new_capacity);
			delete[] string;
			return;
		}

		HeapResize(new_capacity);
	}

	DynamicString& DynamicString::Reserve(size_t amount)
	{
		if (amount <= GetCapacity())
			return *this;
		Resize(amount);
		return *this;
	}

	DynamicString& DynamicString::Reset() noexcept
	{
		ReleaseString();
		SSO.pvt_SSOBuffer[0] = '\0';
		SSO.pvt_Metadata = 0; // No need to use SetToLocal.
		return *this;
	}

	void DynamicString::Clear() noexcept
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

	DynamicString& DynamicString::Trim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	DynamicString& DynamicString::LTrim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	DynamicString& DynamicString::RTrim() noexcept
	{
		size_t used = GetUsed();
		char* buffer = GetString();
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(buffer, used);
		SetToTrimmedView(slice_view_result, buffer, used);
		return *this;
	}

	DynamicString& DynamicString::Replace(const StaticStringView& to_replace, const StaticStringView& with_replace)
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
			buffer = new char[buffer_capacity + 1];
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

	DynamicString& DynamicString::Insert(size_t index, const StaticStringView& string_view)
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
			buffer = new char[capacity + 1];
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

	DynamicString& DynamicString::Erase(const StaticStringView& string_view)
	{
		return Replace(string_view, "");
	}

	DynamicString& DynamicString::Erase(size_t start_index, Optional<size_t> end_index_optional)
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

	const char* DynamicString::GetCString() const noexcept
	{
		if (IsLocal())
			return SSO.pvt_SSOBuffer;
		return Heap.pvt_Buffer;
	}

	char* DynamicString::GetString() noexcept
	{
		if (IsLocal())
			return SSO.pvt_SSOBuffer;
		return Heap.pvt_Buffer;
	}

	size_t DynamicString::GetUsed() const noexcept
	{
		if (IsLocal())
			return SSO.pvt_Metadata;
		return Heap.pvt_Used;
	}

	size_t DynamicString::GetLen() const noexcept
	{
		return GetUsed();
	}

	size_t DynamicString::GetCapacity() const noexcept
	{
		if (IsLocal())
			return 30;
		return Heap.pvt_Capacity;
	}

	bool DynamicString::IsEmpty() const noexcept
	{
		return (GetUsed() == 0);
	}

	const char* DynamicString::MakeCopyOf(const char* string)
	{
		return string_detail::MakeCopyOf(string);
	}

	StaticStringView DynamicString::GetStaticStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(GetCString(), GetUsed(), start_optional, stop_optional);
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StringView DynamicString::GetStringView(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional) const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartFor(GetCString(), GetUsed(), start_optional, stop_optional);
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	String DynamicString::GetSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(GetCString(), GetUsed(), start_optional, stop_optional, step_optional);
		return String(slice_result.pub_String, slice_result.pub_StringLen);
	}

	DynamicString DynamicString::GetDynamicSlice(destiny::Optional<long long> start_optional, destiny::Optional<long long> stop_optional, destiny::Optional<long long> step_optional) const
	{
		string_detail::SliceResult slice_result = string_detail::GetSlice(GetCString(), GetUsed(), start_optional, stop_optional, step_optional);
		return DynamicString(slice_result.pub_String, {}, slice_result.pub_StringLen);
	}

	StaticStringView DynamicString::GetBeforeFirstStatic(const StaticStringView& string_view) const noexcept
	{
		const char* string = GetCString();
		Optional<size_t> result = string_detail::Find(string, GetLen(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(string, result.ValueOr(0));
	}

	StaticStringView DynamicString::GetAfterFirstStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StaticStringView DynamicString::GetBeforeLastStatic(const StaticStringView& string_view) const noexcept
	{
		const char* string = GetCString();
		Optional<size_t> result = string_detail::ReverseFind(string, GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(string, result.ValueOr(0));
	}

	StaticStringView DynamicString::GetAfterLastStatic(const StaticStringView& string_view) const noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StaticStringView(slice_result.pub_Start, slice_result.pub_AccessLimit);
	}

	StringView DynamicString::GetBeforeFirst(const StaticStringView& string_view) noexcept
	{
		char* string = GetString();
		Optional<size_t> result = string_detail::Find(string, GetLen(), string_view.GetStart(), string_view.GetLen());
		return StringView(string, result.ValueOr(0));
	}

	StringView DynamicString::GetAfterFirst(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterFirstMatch(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	StringView DynamicString::GetBeforeLast(const StaticStringView& string_view) noexcept
	{
		char* string = GetString();
		Optional<size_t> result = string_detail::ReverseFind(string, GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StringView(string, result.ValueOr(0));
	}

	StringView DynamicString::GetAfterLast(const StaticStringView& string_view) noexcept
	{
		string_detail::SliceViewResult slice_result = string_detail::GetAccessAndStartAfterLastMatch(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
		return StringView(const_cast<char*>(slice_result.pub_Start), slice_result.pub_AccessLimit);
	}

	StaticStringView DynamicString::GetStaticTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView DynamicString::GetStaticLTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StaticStringView DynamicString::GetStaticRTrimmedView() const noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(GetCString(), GetUsed());
		return StaticStringView(slice_view_result.pub_Start, slice_view_result.pub_AccessLimit);
	}

	StringView DynamicString::GetTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	StringView DynamicString::GetLTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForLTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	StringView DynamicString::GetRTrimmedView() noexcept
	{
		string_detail::SliceViewResult slice_view_result = string_detail::GetAccessAndStartForRTrimmedView(GetCString(), GetUsed());
		return StringView(const_cast<char*>(slice_view_result.pub_Start), slice_view_result.pub_AccessLimit);
	}

	Optional<size_t> DynamicString::Find(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Find(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	Optional<size_t> DynamicString::RFind(const StaticStringView& sequence) const noexcept
	{
		return string_detail::ReverseFind(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	Array<size_t> DynamicString::FindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::FindAll(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
	}

	Array<size_t> DynamicString::RFindAll(const StaticStringView& string_view) const noexcept
	{
		return string_detail::RFindAll(GetCString(), GetLen(), string_view.GetStart(), string_view.GetLen());
	}

	size_t DynamicString::Count(const StaticStringView& sequence) const noexcept
	{
		return string_detail::Count(GetCString(), GetUsed(), sequence.GetStart(), sequence.GetLen());
	}

	bool DynamicString::StartsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::StartsWith(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
	}

	bool DynamicString::EndsWith(const StaticStringView& string_view) const noexcept
	{
		return string_detail::EndsWith(GetCString(), GetUsed(), string_view.GetStart(), string_view.GetLen());
	}

	bool DynamicString::Contains(const StaticStringView& string_view) const noexcept
	{
		return Find(string_view).HasValue();
	}

	char& DynamicString::Front() noexcept
	{
		return GetString()[0];
	}

	char& DynamicString::Back() noexcept
	{
		return GetString()[GetUsed() - 1];
	}

	const char& DynamicString::Front() const noexcept
	{
		return GetCString()[0];
	}

	const char& DynamicString::Back() const noexcept
	{
		return GetCString()[GetUsed() - 1];
	}

	char* DynamicString::begin() noexcept
	{
		return GetString();
	}

	char* DynamicString::end() noexcept
	{
		return GetString() + GetUsed();
	}

	const char* DynamicString::begin() const noexcept
	{
		return GetCString();
	}

	const char* DynamicString::end() const noexcept
	{
		return GetCString() + GetUsed();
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