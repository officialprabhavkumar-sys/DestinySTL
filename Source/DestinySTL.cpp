// DestinySTL.cpp : Defines the functions for the static library.
//

#include "pch.h"

#include "Destiny/Timer.h"
#include "Destiny/String.h"
#include "Destiny/Array.h"
#include "Destiny/ChunkArray.h"
#include "Destiny/Allocator.h"
#include "Destiny/HashMap.h"

#include <string>
#include <vector>
#include <cassert>
#include <unordered_map>
#include <random>

// TODO: This is an example of a library function
void fnDestinySTL()
{}

void StringTests()
{
	destiny::ScopedTimer timer;

	destiny::DynamicString string("Hello World!");
	destiny::DynamicString d_1(string);
	destiny::DynamicString d_2(string);
	destiny::DynamicString d_3(string);
	destiny::DynamicString d_4(string);
	destiny::DynamicString d_5(string);
	destiny::DynamicString d_6("aaaa");
	destiny::DynamicString d_7(d_6);
	destiny::DynamicString d_8("aaaaaaa");
	destiny::DynamicString d_9("0123456789");
	destiny::DynamicString d_10("0123456789");
	destiny::DynamicString d_11("0123456789");
	destiny::String d_12("0123456789");
	destiny::String d_13("0123456789");
	destiny::String d_14("0123456789");
	destiny::DynamicString d_15("0123456789");
	destiny::DynamicString d_16("0123456789");
	destiny::DynamicString d_17("0123456789");
	destiny::DynamicString d_18("0123456789");
	destiny::DynamicString d_19("0123456789");
	destiny::DynamicString d_20("0123456789");
	destiny::String d_21("0123456789");
	destiny::String d_22("0123456789");
	destiny::String d_23("0123456789");
	destiny::DynamicString d_24(" 012345 ");

	std::cout << "Before:\n";
	std::cout << "d_1 :" << d_1 << '\n';
	std::cout << "d_2 :" << d_2 << '\n';
	std::cout << "d_3 :" << d_3 << '\n';
	std::cout << "d_4 :" << d_4 << '\n';
	std::cout << "d_5 :" << d_5 << '\n';
	std::cout << "d_6 :" << d_6 << '\n';
	std::cout << "d_7 :" << d_7 << '\n';
	std::cout << "d_8 :" << d_8 << '\n';
	std::cout << "d_9 :" << d_9 << '\n';
	std::cout << "d_10 :" << d_10 << '\n';
	std::cout << "d_11 :" << d_11 << '\n';
	std::cout << "d_12 :" << d_12 << '\n';
	std::cout << "d_13 :" << d_13 << '\n';
	std::cout << "d_14 :" << d_14 << '\n';
	std::cout << "d_15 :" << d_15 << '\n';
	std::cout << "d_16 :" << d_16 << '\n';
	std::cout << "d_17 :" << d_17 << '\n';
	std::cout << "d_18 :" << d_18 << '\n';
	std::cout << "d_19 :" << d_19 << '\n';
	std::cout << "d_20 :" << d_20 << '\n';
	std::cout << "d_21 :" << d_21 << '\n';
	std::cout << "d_22 :" << d_22 << '\n';
	std::cout << "d_23 :" << d_23 << '\n';

	string.Replace("l", "1234567890");
	std::cout << "string :" << string << '\n';

	d_1.Replace("H", "");
	d_2.Replace("!", "exclamation!");
	d_3.Replace(" ", "123456789012345678901234567890"); // Definite reallocation.
	d_4.Replace("", "12345"); // Nothing should be done.
	d_5.Replace("Hello World!", "");
	d_6.Replace("a", "bb");
	d_7.Replace("a", "");
	d_8.Replace("aa", "b");
	d_9.Insert(2, "b");
	d_10.Insert(0, "a");
	d_11.Insert(d_11.GetLen(), "c");
	d_12.Insert(2, "b");
	d_13.Insert(0, "a");
	d_14.Insert(d_14.GetLen(), "c");
	d_15.Insert(2, "123456789012345678901234567890");
	d_16.Insert(0, "123456789012345678901234567890");
	d_17.Insert(d_17.GetLen(), "123456789012345678901234567890");
	d_18.Erase("123");
	d_19.Erase(1, 20);
	d_20.Erase(0, 5);
	d_21.Erase("123");
	d_22.Erase(1, 20);
	d_23.Erase(0, 5);

	std::cout << d_23.Contains("7") << '\n';

	std::cout << "After:\n";

	std::cout << "d_1 :" << d_1 << '\n';
	std::cout << "d_2 :" << d_2 << '\n';
	std::cout << "d_3 :" << d_3 << '\n';
	std::cout << "d_4 :" << d_4 << '\n';
	std::cout << "d_5 :" << d_5 << '\n';
	std::cout << "d_6 :" << d_6 << '\n';
	std::cout << "d_7 :" << d_7 << '\n';
	std::cout << "d_8 :" << d_8 << '\n';
	std::cout << "d_9 :" << d_9 << '\n';
	std::cout << "d_10 :" << d_10 << '\n';
	std::cout << "d_11 :" << d_11 << '\n';
	std::cout << "d_12 :" << d_12 << '\n';
	std::cout << "d_13 :" << d_13 << '\n';
	std::cout << "d_14 :" << d_14 << '\n';
	std::cout << "d_15 :" << d_15 << '\n';
	std::cout << "d_16 :" << d_16 << '\n';
	std::cout << "d_17 :" << d_17 << '\n';
	std::cout << "d_18 :" << d_18 << '\n';
	std::cout << "d_19 :" << d_19 << '\n';
	std::cout << "d_20 :" << d_20 << '\n';
	std::cout << "d_21 :" << d_21 << '\n';
	std::cout << "d_22 :" << d_22 << '\n';
	std::cout << "d_23 :" << d_23 << '\n';
	std::cout << "d_24 LTrimmed" << d_24.GetLTrimmedView() << '\n';
	std::cout << "d_24 RTrimmed" << d_24.GetRTrimmedView() << '\n';
	std::cout << "d_24 Trimmed" << d_24.GetTrimmedView() << '\n';
}

template<typename T, size_t CHUNK_SIZE>
void ChunkArrayTest() noexcept
{
	std::cout << "Running chunk array test with chunk size " << CHUNK_SIZE << '\n';
	volatile size_t sink = 0;
	destiny::ScopedTimer timer{};
	destiny::ChunkArray<T, CHUNK_SIZE> int_chunk_array{};

	for (size_t i = 0; i < 10'000'000; i++)
	{
		int_chunk_array.Append(i);
		sink += i;
	}
}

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

class A
{
public:
	int pvt_int;

	A(int num)
		: pvt_int(num)
	{}
};

int main()
{
	//StringTests();
	//BeginStringTests();
	//destiny::String str11 = destiny::String("Hello World!");
	//destiny::DynamicString str("Hello World!");
	//destiny::String str2 = str;
	//destiny::DynamicString str3 = str2;
	//destiny::DynamicString str4 = str3;
	////std::cout << str3;

	//destiny::Array<A> array_something(1);
	//array_something.ConstructAppend(10);
	//std::cout << array_something[0].pvt_int;

	//std::cout << hashmap.GetTotalMemoryUsed();

	//int h = 1;

	//hashmap.Append(h, h + h);
	//std::cout << hashmap[h];


	//std::mt19937 rng(12345);
	//std::mt19937 rng2(12345);

	//{
	//	volatile int sink2 = 0;
	//	destiny::HashMap<int, int> hashmap{};
	//	{
	//		destiny::ScopedTimer timer{};
	//		for (int i = 0; i < 100'000; i++)
	//		{
	//			int key = rng();
	//			hashmap.Append(key, i + i);
	//			sink2 += i;
	//		}
	//	}
	//}

	//{
	//	volatile int sink2 = 0;
	//	std::unordered_map<int, int> hashmap;
	//	{
	//		destiny::ScopedTimer timer{};
	//		for (int i = 0; i < 100'000; i++)
	//		{
	//			int key = rng2();
	//			hashmap.emplace(key, i + i);
	//			sink2 += i;
	//		}
	//	}
	//}

	std::mt19937 rng(12345);
	std::vector<int> keys;
	keys.reserve(10'000'000);

	std::mt19937 rng2(54321);
	std::vector<int> missing_keys;
	missing_keys.reserve(10'000'000);

	{
		destiny::ScopedTimer timer;
		for (int i = 0; i < 10'000'000; ++i)
			missing_keys.push_back(rng2());
	}

	destiny::HashMap<int, int> destiny_map{1};
	destiny::StableHashMap<int, int> stable_destiny_map;
	std::unordered_map<int, int> std_map;

	//destiny_map.Reserve(10'000'000);
	//destiny_map.ReserveBuckets(1'000'000);
	//destiny_map.ReserveBucketCapacity(10);
	//std_map.reserve(10'000'000);

	//destiny_map.ReserveBuckets(1'600'000);
	//destiny_map.ReserveBucketCapacity(20);

	stable_destiny_map.Reserve(10'000'000);
	//stable_destiny_map.ReserveBuckets(10'000'000);
	//std_map.reserve(10'000'000);

	{
		for (int i = 0; i < 10'000'000; ++i)
		{
			int key = rng();
			keys.push_back(key);
		}
	}

	{
		destiny::ScopedTimer timer{ "destiny::HashMap 10M Keys Insertion." };

		for (auto key : keys)
			destiny_map.ConstructAppend(key, key + key);
	}

	{
		destiny::ScopedTimer timer{ "destiny::StableHashMap 10M Keys Insertion." };
		for (auto key : keys)
			stable_destiny_map.ConstructAppend(key, key);
	}
	std::cout << "destiny::HashMap load factor :" << destiny_map.GetCurrentLoadFactor() << '\n';
	std::cout << "destiny::HashMap total memory used before shrink to fit :" << destiny_map.GetTotalMemoryUsed() << '\n';
	destiny_map.ShrinkBucketsToFit();
	std::cout << "destiny::HashMap free memory :" << destiny_map.GetTotalFreeMemory() << '\n';
	std::cout << "destiny::HashMap total used :" << destiny_map.GetUsed() << '\n';
	std::cout << "destiny::HashMap total memory used after shrink to fit :" << destiny_map.GetTotalMemoryUsed() << '\n';
	std::cout << "destiny::StableHashMap load factor :" << stable_destiny_map.GetCurrentLoadFactor() << '\n';
	std::cout << "destiny::StableHashMap total memory used before flushing node reserve :" << stable_destiny_map.GetTotalMemoryUsed() << '\n';
	stable_destiny_map.FlushNodeReserve();
	std::cout << "destiny::StableHashMap total memory used after flushing node reserve :" << stable_destiny_map.GetTotalMemoryUsed() << '\n';
	{
		destiny::ScopedTimer timer{ "std::unordered_map 10M Keys Insertion." };

		for (auto key : keys)
			std_map.emplace(key, key + key);
	}

	std::cout << "std::unordered_map load factor :" << std_map.load_factor() << '\n';

	{
		destiny::ScopedTimer timer{"destiny::HashMap Keys Present Lookup."};
		volatile int sink = 0;

		for (int key : keys)
			sink += destiny_map.Get(key);
	}

	{
		destiny::ScopedTimer timer{ "destiny::HashMap Keys Not Present Lookup." };
		volatile int sink = 0;

		size_t num = 1;

		for (int key : missing_keys)
		{
			if (destiny_map.Contains(key))
			{
				sink += num;
				num += num;
			}
		}
	}

	{
		destiny::ScopedTimer timer{ "destiny::StableHashMap Keys Present Lookup." };
		volatile int sink = 0;

		for (int key : keys)
			sink += stable_destiny_map.Get(key);
	}

	{
		destiny::ScopedTimer timer{ "destiny::StableHashMap Keys Not Present Lookup." };
		volatile int sink = 0;

		size_t num = 1;

		for (int key : missing_keys)
		{
			if (stable_destiny_map.Contains(key))
			{
				sink += num;
				num += num;
			}
		}
	}

	{
		destiny::ScopedTimer timer{ "std::unordered_map Keys Present Lookup." };
		volatile int sink = 0;

		for (int key : keys)
			sink += std_map.at(key);
	}

	{
		destiny::ScopedTimer timer{ "std::unordered_map Keys Not Present Lookup." };
		volatile int sink = 0;

		size_t num = 1;

		for (int key : missing_keys)
		{
			if (std_map.contains(key))
			{
				sink += num;
				num += num;
			}
		}
	}

	volatile int sink = 0;

	{
		destiny::ScopedTimer timer{ "destiny::DynamicArray 100M Insertion." };
		destiny::DynamicArray<int> a;
		a.Reserve(100'000'000);
		for (int i = 0; i < 100'000'000; ++i)
		{
			a.Append(i);
			sink += i;
		}
	}

	{
		destiny::ScopedTimer timer{ "std::vector 100M Insertion." };
		std::vector<int> a;
		a.reserve(100'000'000);
		for (int i = 0; i < 100'000'000; ++i)
		{
			a.push_back(i);
			sink += i;
		}
	}

	std::cin.get();

	//{
	//	destiny::ScopedTimer timer{"destiny::HashMap Keys Not Present Lookup LookUp."};
	//	volatile int sink = 0;

	//	for (int key : keys)
	//	{
	//		sink += std_map.at(key);
	//	}
	//}

	//{
	//	destiny::ScopedTimer timer{"std::unordered_map Keys Not Present Lookup."};
	//	volatile int sink = 0;

	//	for (int key : missing_keys)
	//		sink += std_map.contains(key);
	//}

	////std::cout << hashmap[99];

	//destiny::HashMap<int, int> hashmap1{};

	//for (int i = 0; i < 19; ++i)
	//{
	//	hashmap1.Append(i, i + i);
	//}

	////std::cout << "19 done\n";

	//destiny::HashMap<int, int> hashmap2{};

	//for (int i = 0; i < 20; ++i)
	//{
	//	hashmap2.Append(i, i + i);
	//}

	//std::cout << "20 done\n";

	//destiny::HashMap<int, int> hashmap3{};

	//for (int i = 0; i < 21; ++i)
	//{
	//	hashmap3.Append(i, i + i);
	//}

	//std::cout << "21 done\n";

	//std::cout << hashmap[1];

	//size_t tries = 100'000;
	//volatile size_t vol = 0;
	//size_t string_len = 30;
	//const char* str = "1234567890";
	//const char* view_string = "12345678901234567890";
	//std::string_view view = "12345678901234567890";

	//{
	//	destiny::ScopedTimer timer;
	//	destiny::StaticStringView view(view_string);
	//	for (size_t x = 0; x < 10'000'000; x++)
	//	{
	//		destiny::DynamicString string = str;
	//		string += view;
	//		vol += string.GetLen();
	//	}
	//}

	//{
	//	destiny::ScopedTimer timer;
	//	for (size_t i = 0; i < tries; i++)
	//	{
	//		std::string string = str;
	//		string.reserve(25000);
	//		for (size_t x = 0; x < 1000; x++)
	//		{
	//			string += view;
	//		}
	//		x += string.length();
	//	}
	//}

	//{
	//	destiny::ScopedTimer timer;

	//	for (size_t i = 0; i < 10'000'000; ++i)
	//	{
	//		std::string string_std = str;
	//		string_std += view;
	//		vol += string_std.length();
	//	}
	//}

	//std::cin.get();
	//std::cout << vol;

	//volatile size_t sink = 0;
	
	//{
	//	std::cout << "Running dynamic string test and inserting 100 times in the middle.\n";
	//	destiny::ScopedTimer timer;

	//	destiny::DynamicArray<int> array{};
	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		array.Append(i);
	//		sink += i;
	//	}

	//	for (int i = 0; i < 100; i++)
	//	{
	//		array.Insert(array.GetUsed() / 2, i);
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 8\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 8> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 16\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 16> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 32\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 32> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 64\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 64> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 128\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 128> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 255\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 255> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 256\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 256> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 256 for uint8_t\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<uint8_t, 256> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 256 for uint64_t\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<uint64_t, 256> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 257\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 257> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 258\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 258> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 512\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 512> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 1024\n";
	//	destiny::ScopedTimer timer{};
	//	destiny::ChunkArray<int, 1024> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}
	//}

	//{
	//	ChunkArrayTest<int, 240>();
	//	ChunkArrayTest<int, 248>();
	//	ChunkArrayTest<int, 252>();
	//	ChunkArrayTest<int, 254>();
	//	ChunkArrayTest<int, 255>();
	//	ChunkArrayTest<int, 256>();
	//	ChunkArrayTest<int, 257>();
	//	ChunkArrayTest<int, 260>();
	//	ChunkArrayTest<int, 264>();
	//	ChunkArrayTest<int, 272>();
	//	ChunkArrayTest<int, 280>();
	//}

	//{
	//	std::cout << "Running chunk array test with chunk size 255 and inserting in the middle 100k times. \n";
	//	destiny::ChunkArray<int, 255> int_chunk_array{};

	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_chunk_array.Append(i);
	//		sink += i;
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (int i = 0; i < 100000; i++)
	//		{
	//			int_chunk_array.Insert(int_chunk_array.GetUsed() / 2, i);
	//			sink += i;
	//		}
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (auto val : int_chunk_array)
	//		{
	//			sink += val;
	//		}
	//	}
	//}

	//{
	//	std::cout << "Running vector test and inserting in the middle 10k times. \n";
	//	std::vector<int> int_vector{};
	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_vector.push_back(i);
	//		sink += i;
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (int i = 0; i < 10000; i++)
	//		{
	//			int_vector.insert(int_vector.begin() + int_vector.size() / 2, i);
	//			sink += i;
	//		}
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (int i = 0; i < 10'000'000; i++)
	//		{
	//			sink += int_vector[i];
	//		}
	//	}
	//}

	//{
	//	std::cout << "Running DynamicArray test and inserting in the middle 10k times. \n";
	//	destiny::DynamicArray<int> int_vector{};
	//	for (size_t i = 0; i < 10'000'000; i++)
	//	{
	//		int_vector.Append(i);
	//		sink += i;
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (int i = 0; i < 10000; i++)
	//		{
	//			int_vector.Insert(int_vector.GetUsed() / 2, i);
	//			sink += i;
	//		}
	//	}

	//	{
	//		destiny::ScopedTimer timer{};

	//		for (int i = 0; i < 10'000'000; i++)
	//		{
	//			sink += int_vector[i];
	//		}
	//	}
	//}

	//{
	//	destiny::ChunkArray<int, 1000> chunk_array{};
	//	destiny::ScopedTimer timer{};

	//	for (int i = 0; i < 1000; i++)
	//	{
	//		chunk_array.Append(i);
	//	}

	//	auto start = chunk_array.GetIteratorAt(0);
	//	auto end = chunk_array.GetIteratorAfter(999);

	//	//destiny::Print(start);
	//	//destiny::Print(end);

	//	for (; start != end; ++start)
	//	{
	//		//std::cout << *(start) << '\n';
	//		//std::cout << (start != end ? "true" : "false") << '\n';
	//		sink += *(start);
	//	}

	//	//std::cout << chunk_array.GetTotalMemoryUsed() << '\n';
	//	chunk_array.Defragment();
	//}

	{
		//destiny::DynamicString string("Hellllo World!");
		//destiny::ScopedTimer timer{};
		//destiny::DynamicArray array = string.RFindAll(" ");
		//destiny::Print(destiny::Array(destiny::utilities::AsRValue(array)));
		//destiny::Array<size_t> array_2(100);
		//for (size_t i = 0; i < 1; i++)
		//{
		//	array_2.Append(i);
		//}
		//destiny::Print(array_2);
		//destiny::Array<size_t> slice = array_2.GetSlice(0, 1, 2);
		//destiny::Print(slice);
		//destiny::Print(array);
		//string.Replace("l", "");
		//string.RFindAll("l");
		//destiny::Print(string.RFindAll("l"));
	}

	//volatile size_t sink = 0;

	//destiny::Array<int> array{10};

	//for (size_t i = 0; i < 10; i++)
	//{
	//	array.Append(i);
	//}

	//destiny::Print(array.GetSlice({}, {}, -1));

	//size_t TOTAL_TEST_NUM = 10;
	//{
	//	size_t total_microseconds = 0;

	//	destiny::Timer timer{};
	//	for (size_t i = 0; i < TOTAL_TEST_NUM; i++)
	//	{
	//		timer.Start();

	//		destiny::DynamicArray<size_t> array{};

	//		for (size_t x = 0; x < 10'000'000; x++)
	//		{
	//			array.Append(x);
	//			sink += x;
	//		}
	//		timer.Stop();
	//		total_microseconds += timer.GetMicroSeconds();
	//	}
	//	std::cout << "average time taken : " << total_microseconds / TOTAL_TEST_NUM << "us" << "\n";
	//}

	//{
	//	size_t total_microseconds = 0;

	//	destiny::Timer timer{};
	//	for (size_t i = 0; i < TOTAL_TEST_NUM; i++)
	//	{
	//		timer.Start();

	//		destiny::ChunkArray<size_t, 256> array{};

	//		for (size_t x = 0; x < 10'000'000; x++)
	//		{
	//			array.Append(x);
	//			sink += x;
	//		}
	//		timer.Stop();
	//		total_microseconds += timer.GetMicroSeconds();
	//	}
	//	std::cout << "average time taken : " << total_microseconds / TOTAL_TEST_NUM << "us" << "\n";
	//}

	//{
	//	size_t total_microseconds = 0;

	//	destiny::ChunkArray<size_t, 256> array{};

	//	for (size_t x = 0; x < 10'000'000; x++)
	//	{
	//		array.Append(x);
	//		sink += x;
	//	}

	//	destiny::Timer timer{};
	//	for (size_t i = 0; i < TOTAL_TEST_NUM; i++)
	//	{
	//		timer.Start();

	//		for (size_t x = 0; x < 1'000'000; x++)
	//		{
	//			sink += array[x];
	//		}

	//		timer.Stop();
	//		total_microseconds += timer.GetMicroSeconds();
	//	}
	//	std::cout << "average time taken : " << total_microseconds / TOTAL_TEST_NUM << "us" << "\n";
	//}

	//{
	//	size_t total_microseconds = 0;

	//	destiny::Timer timer{};
	//	for (size_t i = 0; i < TOTAL_TEST_NUM; i++)
	//	{
	//		timer.Start();

	//		std::vector<size_t> array{};

	//		for (size_t x = 0; x < 10'000'000; x++)
	//		{
	//			array.push_back(x);
	//			sink += x;
	//		}
	//		timer.Stop();
	//		total_microseconds += timer.GetMicroSeconds();
	//	}
	//	std::cout << "average time taken : " << total_microseconds / TOTAL_TEST_NUM << "us" << "\n";
	//}

	//BeginStringTests();
	//std::cin.get();
}