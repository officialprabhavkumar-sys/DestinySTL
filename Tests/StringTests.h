#pragma once

#include "destiny/String.h"

#include <iostream>
#include <cassert>

namespace destiny::string_test_detail
{
	static size_t Print_ = 0;

	void Print(const StaticStringView& view)
	{
		std::cout << Print_++ << ": " << "\"" << view << "\"" << '\n';
	}
	void Print(const StringView& view)
	{
		std::cout << Print_++ << ": " << "\"" << view << "\"" << '\n';
	}

	template<destiny::Allocator Allocator>
	void Print(const String<Allocator>& view)
	{
		std::cout << Print_++ << ": " << "\"" << view << "\"" << '\n';
	}

	template<destiny::Allocator Allocator>
	void Print(const DynamicString<Allocator>& view)
	{
		std::cout << Print_++ << ": " << "\"" << view << "\"" << '\n';
	}
}

void BeginStringTests()
{
	std::cout << "Beginning String Tests.\n\n";

	destiny::String str1 = destiny::String("");
	destiny::String str2 = destiny::String(" ");
	destiny::String str3 = destiny::String("Hello World!");
	destiny::String str4 = destiny::String(" Hello World!");
	destiny::String str5 = destiny::String("Hello World! ");
	destiny::String str6 = destiny::String(" Hello World! ");
	destiny::String str7 = destiny::String(str1);
	destiny::String str8 = destiny::String(str2);
	destiny::String str9 = destiny::String(str3);
	destiny::String str10 = destiny::String(str4);
	destiny::String str11 = destiny::String(str5);
	destiny::String str12 = destiny::String(str6);

	destiny::StaticStringView sv_str1(str1);
	destiny::StaticStringView sv_str2(str2);
	destiny::StaticStringView sv_str3(str3);
	destiny::StaticStringView sv_str4(str4);
	destiny::StaticStringView sv_str5(str5);
	destiny::StaticStringView sv_str6(str6);

	destiny::StringView v_str1(str1);
	destiny::StringView v_str2(str2);
	destiny::StringView v_str3(str3);
	destiny::StringView v_str4(str4);
	destiny::StringView v_str5(str5);
	destiny::StringView v_str6(str6);

	destiny::string_test_detail::Print(str1);
	destiny::string_test_detail::Print(str2);
	destiny::string_test_detail::Print(str3);
	destiny::string_test_detail::Print(str4);
	destiny::string_test_detail::Print(str5);
	destiny::string_test_detail::Print(str6);

	assert(str1 == sv_str1);
	assert(str2 == sv_str2);
	assert(str3 == sv_str3);
	assert(str4 == sv_str4);
	assert(str5 == sv_str5);
	assert(str6 == sv_str6);

	assert(sv_str1 == str1);
	assert(sv_str2 == str2);
	assert(sv_str3 == str3);
	assert(sv_str4 == str4);
	assert(sv_str5 == str5);
	assert(sv_str6 == str6);

	std::cout << "\nAll Tests Passed.";
}	
