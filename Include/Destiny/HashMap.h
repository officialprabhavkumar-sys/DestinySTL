#pragma once

#include "Destiny/Allocator.h"
#include "Destiny/Utilities.h"
#include "Destiny/Array.h"

namespace destiny
{
	namespace hashmap_detail
	{
		inline constexpr size_t DEFAULT_BUCKET_COUNT = 10;
		inline constexpr size_t DEFAULT_REHASH_LOAD_FACTOR = 5;
		inline constexpr size_t DEFAULT_STABLE_REHASH_LOAD_FACTOR = 1;

		template<typename Key, typename Value>
		struct HashMapEntry
		{
			union // Stops default initialization.
			{
				struct
				{
					Key pub_Key;
					Value pub_Value;
				};
			};

			HashMapEntry()
			{}

			HashMapEntry(const Key& key, const Value& value)
				: pub_Key(key), pub_Value(value)
			{}

			HashMapEntry(const Key& key, Value&& value)
				: pub_Key(key), pub_Value(utilities::AsRValue(value))
			{}

			HashMapEntry(Key&& key, const Value& value)
				: pub_Key(utilities::AsRValue(key)), pub_Value(value)
			{}

			HashMapEntry(Key&& key, Value&& value)
				: pub_Key(utilities::AsRValue(key)), pub_Value(utilities::AsRValue(value))
			{}

			HashMapEntry(const HashMapEntry<Key, Value>& other)
				: pub_Key(other.pub_Key), pub_Value(other.pub_Value)
			{}

			HashMapEntry(HashMapEntry<Key, Value>&& other) noexcept
				: pub_Key(utilities::AsRValue(other.pub_Key)), pub_Value(utilities::AsRValue(other.pub_Value))
			{}

			~HashMapEntry()
			{
				pub_Key.~Key();
				pub_Value.~Value();
			}
		};

		template<typename Key, typename Value>
		struct BucketNode
		{
			union
			{
				struct
				{
					Key pub_Key;
					Value pub_Value;
				};
			};

			BucketNode<Key, Value>* pub_Next;

			BucketNode()
				: pub_Next(nullptr)
			{}

			BucketNode(BucketNode<Key, Value>* next)
				: pub_Next(next)
			{}

			BucketNode(const Key& key, const Value& value)
				: pub_Key(key), pub_Value(value), pub_Next(nullptr)
			{}

			BucketNode(const Key& key, Value&& value)
				: pub_Key(key), pub_Value(utilities::AsRValue(value)), pub_Next(nullptr)
			{}

			BucketNode(Key&& key, const Value& value)
				: pub_Key(utilities::AsRValue(key)), pub_Value(value), pub_Next(nullptr)
			{}

			BucketNode(Key&& key, Value&& value)
				: pub_Key(utilities::AsRValue(key)), pub_Value(utilities::AsRValue(value)), pub_Next(nullptr)
			{}

			BucketNode(const BucketNode<Key, Value>& other)
				: pub_Key(other.pub_Key), pub_Value(other.pub_Value), pub_Next(other.pub_Next)
			{}

			BucketNode(BucketNode<Key, Value>&& other) noexcept
				: pub_Key(utilities::AsRValue(other.pub_Key)), pub_Value(utilities::AsRValue(other.pub_Value)), pub_Next(other.pub_Next)
			{}

			~BucketNode() // Cleanup needs to be done manually.
			{}

			void Destroy()
			{
				memory::DestroyAt<Key>(&pub_Key);
				memory::DestroyAt<Value>(&pub_Value);
			}

			void DestroyKey()
			{
				memory::DestroyAt<Key>(&pub_Key);
			}

			void DestroyValue()
			{
				memory::DestroyAt<Value>(&pub_Value);
			}
		};
	}

	template<typename T>
	size_t Hash(const T& value)
	{
		return value;
	}

	template<typename Key, typename Value, size_t(*HASH_FUNCTION)(const Key&) = Hash<Key>, destiny::Allocator Allocator = destiny::DefaultAllocator>
	class HashMap
	{
		destiny::DynamicArray<destiny::DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator> pvt_Buffer;
		size_t pvt_TotalUsed;
		size_t pvt_RehashLoadFactor;

		inline void InitializeBuckets(DynamicArray<DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator>& bucket_array)
		{
			for (; bucket_array.GetUsed() < bucket_array.GetCapacity();)
				bucket_array.ConstructAppend(1, bucket_array.GetAllocator());
		}

		void Rehash(size_t no_of_buckets)
		{
			destiny::DynamicArray<destiny::DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator> new_buffer{ no_of_buckets, pvt_Buffer.GetAllocator() };
			InitializeBuckets(new_buffer);

			for (size_t i = 0; i < pvt_Buffer.GetCapacity(); i++)
			{
				for (; pvt_Buffer[i].GetUsed() > 0;)
				{
					size_t bucket = HASH_FUNCTION(pvt_Buffer[i][pvt_Buffer[i].GetUsed() - 1].pub_Key) % new_buffer.GetCapacity();
					new_buffer[bucket].Append(pvt_Buffer[i].Pop());
				}
			}

			pvt_Buffer = utilities::AsRValue(new_buffer);
		}

		bool inline ConsiderRehash()
		{
			if (pvt_TotalUsed > (pvt_Buffer.GetCapacity() * pvt_RehashLoadFactor))
			{
				Rehash(pvt_Buffer.GetCapacity() * 2);
				return true;
			}
			return false;
		}

	public:
		HashMap(Allocator allocator = {})
			: pvt_Buffer(destiny::DynamicArray<destiny::DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator>{hashmap_detail::DEFAULT_BUCKET_COUNT, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(hashmap_detail::DEFAULT_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		HashMap(size_t rehash_load_factor, Allocator allocator = {})
			: pvt_Buffer(destiny::DynamicArray<destiny::DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator>{hashmap_detail::DEFAULT_BUCKET_COUNT, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(rehash_load_factor > 0 ? rehash_load_factor : hashmap_detail::DEFAULT_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		HashMap(size_t no_of_buckets, size_t rehash_load_factor, Allocator allocator = {})
			: pvt_Buffer(destiny::DynamicArray<destiny::DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>, Allocator>{no_of_buckets > 0 ? no_of_buckets : 1, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(rehash_load_factor > 0 ? rehash_load_factor : hashmap_detail::DEFAULT_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		HashMap(const HashMap<Key, Value, HASH_FUNCTION, Allocator>& other)
			: pvt_Buffer(other.pvt_Buffer), pvt_TotalUsed(other.pvt_TotalUsed), pvt_RehashLoadFactor(other.pvt_RehashLoadFactor)
		{}

		HashMap(HashMap<Key, Value, HASH_FUNCTION, Allocator>&& other) noexcept
			: pvt_Buffer(utilities::AsRValue(other.pvt_Buffer)), pvt_TotalUsed(other.pvt_TotalUsed), pvt_RehashLoadFactor(other.pvt_RehashLoadFactor)
		{
			other.pvt_TotalUsed = 0;
			other.pvt_Buffer.Reserve(1);
			InitializeBuckets(other.pvt_Buffer);
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(const HashMap<Key, Value, HASH_FUNCTION, Allocator>& other)
		{
			if (&other == this)
				return *this;
			pvt_Buffer = other.pvt_Buffer;
			pvt_TotalUsed = other.pvt_TotalUsed;
			pvt_RehashLoadFactor = other.pvt_RehashLoadFactor;
			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(HashMap<Key, Value, HASH_FUNCTION, Allocator>&& other) noexcept
		{
			if (&other == this)
				return *this;
			pvt_Buffer = utilities::AsRValue(other.pvt_Buffer);
			pvt_TotalUsed = other.pvt_TotalUsed;
			pvt_RehashLoadFactor = other.pvt_RehashLoadFactor;

			other.pvt_Buffer.Reserve(1);
			other.pvt_TotalUsed = 0;
			return *this;
		}

		template<destiny::Allocator OtherAllocator>
		HashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(const HashMap<Key, Value, HASH_FUNCTION, OtherAllocator>& other)
		{
			if (&other == this)
				return *this;
			pvt_Buffer = other.pvt_Buffer;
			pvt_TotalUsed = other.pvt_TotalUsed;
			pvt_RehashLoadFactor = other.pvt_RehashLoadFactor;
			return *this;
		}

		Value& operator[](const Key& key)
		{
			return GetOrConstruct(key);
		}

		Value& operator[](Key&& key)
		{
			return GetOrConstruct(utilities::AsRValue(key));
		}

		const Value& operator[](const Key& key) const
		{
			return Get(key);
		}

		Value& GetOrConstruct(const Key& key)
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return pair.pub_Value;
			}

			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>{key, {}});
			pvt_TotalUsed++;
			
			if (ConsiderRehash())
				return Get(key);

			return bucket.Back().pub_Value;
		}

		Value& GetOrConstruct(Key&& key)
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return pair.pub_Value;
			}

			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>{utilities::AsRValue(key), {}});
			pvt_TotalUsed++;

			if (ConsiderRehash())
				return Get(key);

			return bucket.Back().pub_Value;
		}

		Value& Get(const Key& key)
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return pair.pub_Value;
			}

			throw std::out_of_range("Key not found.");
		}

		const Value& Get(const Key& key) const
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			const DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (const hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return pair.pub_Value;
			}

			throw std::out_of_range("Key not found.");
		}

		destiny::Optional<Value&> GetIfContains(const Key& key) noexcept
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return pair.pub_Value;
			}

			return {};
		}

		bool Contains(const Key& key) const noexcept
		{
			size_t bucket_num = HASH_FUNCTION(key) % pvt_Buffer.GetCapacity();
			const DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[bucket_num];

			for (const hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
					return true;
			}

			return false;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(const Key& key, const Value& value)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			
			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					pair.pub_Value = value;
					return *this;
				}
			}
			
			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>(key, value));
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(const Key& key, Value&& value)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			
			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					pair.pub_Value = utilities::AsRValue(value);
					return *this;
				}
			}

			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>(key, utilities::AsRValue(value)));
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(Key&& key, const Value& value)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			
			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					pair.pub_Value = value;
					return *this;
				}
			}

			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>(utilities::AsRValue(key), value));
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(Key&& key, Value&& value)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			
			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					pair.pub_Value = utilities::AsRValue(value);
					return *this;
				}
			}

			bucket.Append(hashmap_detail::HashMapEntry<Key, Value>(utilities::AsRValue(key), utilities::AsRValue(value)));
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<Value, Args...>
		HashMap<Key, Value, HASH_FUNCTION, Allocator>& ConstructAppend(const Key& key, Args&&... args)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			
			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					memory::DestroyAt<Value>(&pair.pub_Value);
					memory::ConstructAt<Value>(&pair.pub_Value, utilities::Forward<Args>(args)...);
					return *this;
				}
			}

			bucket.ConstructAppend<hashmap_detail::HashMapEntry<Key, Value>>({});
			memory::ConstructAt<Key, const Key&>(&bucket.Back().pub_Key, key);
			memory::ConstructAt<Value>(&bucket.Back().pub_Value, utilities::Forward<Args>(args)...);
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<Value, Args...>
		HashMap<Key, Value, HASH_FUNCTION, Allocator>& ConstructAppend(Key&& key, Args&&... args)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];

			for (hashmap_detail::HashMapEntry<Key, Value>& pair : bucket)
			{
				if (pair.pub_Key == key)
				{
					memory::DestroyAt<Value>(&pair.pub_Value);
					memory::ConstructAt<Value>(&pair.pub_Value, utilities::Forward<Args>(args)...);
					return *this;
				}
			}

			bucket.ConstructAppend<hashmap_detail::HashMapEntry<Key, Value>>({});
			memory::ConstructAt<Key, Key&&>(&bucket.Back().pub_Key, utilities::AsRValue(key));
			memory::ConstructAt<Value>(&bucket.Back().pub_Value, utilities::Forward<Args>(args)...);
			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		Value Pop(const Key& key)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];

			for (size_t i = 0; i < bucket.GetUsed(); i++)
			{
				if (bucket[i].pub_Key == key)
				{
					Value value = utilities::AsRValue(bucket.Pop(i).pub_Value);
					pvt_TotalUsed--;
					return value;
				}
			}

			throw std::invalid_argument("Key not found.");
		}

		destiny::Optional<Value> PopIfContains(const Key& key)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];

			for (size_t i = 0; i < bucket.GetUsed(); i++)
			{
				if (bucket[i].pub_Key == key)
				{
					Value value = utilities::AsRValue(bucket.Pop(i).pub_Value);
					pvt_TotalUsed--;
					return Optional<Value>{ utilities::AsRValue(value) };
				}
			}

			return {};
		}

		void Remove(const Key& key)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];

			for (size_t i = 0; i < bucket.GetUsed(); i++)
			{
				if (bucket[i].pub_Key == key)
				{
					bucket.Remove(i);
					pvt_TotalUsed--;
					return;
				}
			}

			throw std::invalid_argument("Key not found.");
		}

		bool RemoveIfContains(const Key& key)
		{
			DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket = pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];

			for (size_t i = 0; i < bucket.GetUsed(); i++)
			{
				if (bucket[i].pub_Key == key)
				{
					bucket.Remove(i);
					pvt_TotalUsed--;
					return true;
				}
			}

			return false;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& ReserveBuckets(size_t no_of_buckets) // Rehashs to the provided bucket count if provided bucket count > current bucket count.
		{
			if (pvt_Buffer.GetUsed() >= no_of_buckets)
				return *this;
			Rehash(no_of_buckets);
			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& ReserveBucketCapacity(size_t amount) // Reserves the provided amount of capacity for every single bucket.
		{
			for (size_t i = 0; i < pvt_Buffer.GetUsed(); i++)
				pvt_Buffer[i].Reserve(amount);

			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& Reserve(size_t no_of_entries)
		{
			if (no_of_entries <= pvt_TotalUsed)
				return *this;
			ReserveBuckets(no_of_entries / pvt_RehashLoadFactor);
			ReserveBucketCapacity(no_of_entries / pvt_Buffer.GetCapacity());
			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& SetRehashLoadFactor(size_t new_rehash_load_factor)
		{
			if (new_rehash_load_factor == 0)
				return *this;
			pvt_RehashLoadFactor = new_rehash_load_factor;
			ConsiderRehash();
			return *this;
		}

		HashMap<Key, Value, HASH_FUNCTION, Allocator>& ShrinkBucketsToFit()
		{
			for (DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket : pvt_Buffer)
				bucket.ShrinkToFit();

			return *this;
		}

		size_t GetUsed() const noexcept
		{
			return pvt_TotalUsed;
		}

		size_t GetRehashLoadFactor() const noexcept
		{
			return pvt_RehashLoadFactor;
		}

		double GetCurrentLoadFactor() const noexcept
		{
			return double(pvt_TotalUsed) / double(pvt_Buffer.GetUsed());
		}

		size_t GetTotalBuckets() const noexcept
		{
			return pvt_Buffer.GetUsed();
		}

		size_t GetTotalMemoryUsed() const noexcept
		{
			size_t memory_used = 0;
			memory_used += sizeof(pvt_TotalUsed);
			memory_used += pvt_Buffer.GetTotalMemoryUsed();
			
			for (size_t i = 0; i < pvt_Buffer.GetUsed(); i++)
				memory_used += (pvt_Buffer[i].GetCapacity() * sizeof(hashmap_detail::HashMapEntry<Key, Value>));

			return memory_used;
		}

		size_t GetTotalFreeMemory() const noexcept // Returns the sum of all the free memory in every bucket in bytes.
		{
			size_t free_memory = 0;
			for (const DynamicArray<hashmap_detail::HashMapEntry<Key, Value>, Allocator>& bucket : pvt_Buffer)
				free_memory += (bucket.GetCapacity() - bucket.GetUsed()) * sizeof(hashmap_detail::HashMapEntry<Key, Value>);

			return free_memory;
		}

		Allocator GetAllocator() const noexcept
		{
			return pvt_Buffer.GetAllocator();
		}
	};

	template<typename Key, typename Value, size_t(*HASH_FUNCTION)(const Key&) = Hash<Key>, destiny::Allocator Allocator = destiny::DefaultAllocator>
	class StableHashMap
	{
		//DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator> pvt_NodeReserve;
		hashmap_detail::BucketNode<Key, Value>* pvt_NodeReserve;
		size_t pvt_NodesReserved;
		DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator> pvt_Buffer;
		size_t pvt_TotalUsed;
		size_t pvt_RehashLoadFactor;

		static void InitializeBuckets(DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator>& bucket_array)
		{
			for (; bucket_array.GetUsed() < bucket_array.GetCapacity();)
				bucket_array.ConstructAppend(static_cast<hashmap_detail::BucketNode<Key, Value>*>(nullptr));
		}

		void ReserveNodes(size_t no_of_nodes) // Reserves the given no_of_nodes more in addition to whatever was already present in the reserve.
		{
			Allocator allocator = pvt_Buffer.GetAllocator();
			for (size_t i = 0; i < no_of_nodes; i++)
			{
				hashmap_detail::BucketNode<Key, Value>* node_ptr = static_cast<hashmap_detail::BucketNode<Key, Value>*>(allocator.Allocate(sizeof(hashmap_detail::BucketNode<Key, Value>)));
				memory::ConstructAt<hashmap_detail::BucketNode<Key, Value>, hashmap_detail::BucketNode<Key, Value>*&>(node_ptr, pvt_NodeReserve);
				pvt_NodeReserve = node_ptr;
				pvt_NodesReserved++;
			}
		}

		void DeallocateAllReservedNodes()
		{
			Allocator allocator = pvt_Buffer.GetAllocator();
			hashmap_detail::BucketNode<Key, Value>* node_ptr;
			for (; pvt_NodesReserved != 0;)
			{
				node_ptr = pvt_NodeReserve;
				pvt_NodeReserve = node_ptr->pub_Next;
				allocator.Deallocate(node_ptr);
				pvt_NodesReserved--;
			}
		}

		void Rehash(size_t no_of_buckets)
		{
			DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator> new_buffer{no_of_buckets, pvt_Buffer.GetAllocator()};
			size_t new_buffer_capacity = new_buffer.GetCapacity();

			InitializeBuckets(new_buffer);

			for (hashmap_detail::BucketNode<Key, Value>* move_bucket_node : pvt_Buffer)
			{
				for (; move_bucket_node != nullptr;)
				{
					hashmap_detail::BucketNode<Key, Value>& node = *move_bucket_node; // The actual node's reference.
					move_bucket_node = node.pub_Next; // Moving our actual list to the next node's address since we will be changing the current node's pub_Next pointer.
					hashmap_detail::BucketNode<Key, Value>*& new_bucket_start = new_buffer[HASH_FUNCTION(node.pub_Key) % new_buffer_capacity]; // The collision bucket where this node now belongs after rehash.
					node.pub_Next = new_bucket_start; // Changing the node's pub_Next to be whatever node was linked at the start of the collision of the bucket where this node now belongs. Insertion O(1).
					new_bucket_start = &node; // Changing the collision bucket's start pointer to point to this node.
				}
			}
			pvt_Buffer = utilities::AsRValue(new_buffer);
		}

		void ConsiderRehash()
		{
			if (pvt_TotalUsed > (pvt_RehashLoadFactor * pvt_Buffer.GetCapacity()))
			{
				Rehash((pvt_Buffer.GetCapacity() * 2));
			}
		}

		[[no_discard]] hashmap_detail::BucketNode<Key, Value>* GetFreeNode()
		{
			if (pvt_NodesReserved == 0)
			{
				size_t one_tenth = pvt_Buffer.GetCapacity() / 10;
				ReserveNodes(one_tenth > 0 ? one_tenth : 10);
			}

			hashmap_detail::BucketNode<Key, Value>* node_ptr = pvt_NodeReserve;
			pvt_NodeReserve = node_ptr->pub_Next;
			pvt_NodesReserved--;
			node_ptr->pub_Next = nullptr;
			return node_ptr;
		}

		template<destiny::Allocator OtherAllocator>
		static DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator> Copy(const DynamicArray<hashmap_detail::BucketNode<Key, Value>*, OtherAllocator>& buffer, Allocator allocator)
		{
			DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator> copy_buffer{buffer.GetCapacity(), allocator};
			InitializeBuckets(copy_buffer);

			const hashmap_detail::BucketNode<Key, Value>* source_node_ptr;
			hashmap_detail::BucketNode<Key, Value>** target_node_ptr;

			for (size_t i = 0; i < buffer.GetUsed(); i++)
			{
				source_node_ptr = buffer[i];
				target_node_ptr = &copy_buffer[i];

				for (; source_node_ptr != nullptr;)
				{
					*target_node_ptr = static_cast<hashmap_detail::BucketNode<Key, Value>*>(allocator.Allocate(sizeof(hashmap_detail::BucketNode<Key, Value>)));
					memory::ConstructAt<hashmap_detail::BucketNode<Key, Value>>(*target_node_ptr);
					hashmap_detail::BucketNode<Key, Value>& target_node = *(*target_node_ptr);
					const hashmap_detail::BucketNode<Key, Value>& source_node = *source_node_ptr;
					memory::CopyConstructAt(&target_node.pub_Key, source_node.pub_Key);
					memory::CopyConstructAt(&target_node.pub_Value, source_node.pub_Value);
					source_node_ptr = source_node.pub_Next;
					target_node_ptr = &target_node.pub_Next;
				}
			}

			return copy_buffer;
		}

		const hashmap_detail::BucketNode<Key, Value>* const* FindConstInsertionPlace(const Key& key) const
		{
			const hashmap_detail::BucketNode<Key, Value>* const* insertion_place = &pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			for (; *insertion_place != nullptr;)
			{
				const hashmap_detail::BucketNode<Key, Value>& node = *(*insertion_place);
				if (node.pub_Key == key)
					return insertion_place;
				insertion_place = &node.pub_Next;
			}

			return insertion_place;
		}

		hashmap_detail::BucketNode<Key, Value>** FindInsertionPlace(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** insertion_place = &pvt_Buffer[HASH_FUNCTION(key) % pvt_Buffer.GetCapacity()];
			for (; *insertion_place != nullptr;)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*insertion_place);
				if (node.pub_Key == key)
					return insertion_place;
				insertion_place = &node.pub_Next;
			}

			return insertion_place;
		}

		void RelinkDestroyAndRecycleNode(hashmap_detail::BucketNode<Key, Value>** node_ptr)
		{
			hashmap_detail::BucketNode<Key, Value>& node = *(*node_ptr);
			node.Destroy();
			*node_ptr = node.pub_Next;
			node.pub_Next = pvt_NodeReserve;
			pvt_NodeReserve = &node;
			pvt_NodesReserved++;
		}

		Value RelinkPopAndRecycleNode(hashmap_detail::BucketNode<Key, Value>** node_ptr)
		{
			hashmap_detail::BucketNode<Key, Value>& node = *(*node_ptr);
			Value value = utilities::AsRValue(node.pub_Value);
			node.Destroy();
			*node_ptr = node.pub_Next;
			node.pub_Next = pvt_NodeReserve;
			pvt_NodeReserve = &node;
			pvt_NodesReserved++;
			return value;
		}

	public:
		StableHashMap(Allocator allocator = {})
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator>{hashmap_detail::DEFAULT_BUCKET_COUNT, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(hashmap_detail::DEFAULT_STABLE_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		StableHashMap(size_t rehash_load_factor, Allocator allocator = {})
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator>{hashmap_detail::DEFAULT_BUCKET_COUNT, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(rehash_load_factor > 0 ? rehash_load_factor : hashmap_detail::DEFAULT_STABLE_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		StableHashMap(size_t no_of_buckets, size_t rehash_load_factor, Allocator allocator = {})
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(DynamicArray<hashmap_detail::BucketNode<Key, Value>*, Allocator>{no_of_buckets > 0 ? no_of_buckets : 1, allocator}), pvt_TotalUsed(0), pvt_RehashLoadFactor(rehash_load_factor > 0 ? rehash_load_factor : hashmap_detail::DEFAULT_STABLE_REHASH_LOAD_FACTOR)
		{
			InitializeBuckets(pvt_Buffer);
		}

		StableHashMap(const StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& other)
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(Copy(other.pvt_Buffer, other.GetAllocator())), pvt_TotalUsed(other.GetUsed()), pvt_RehashLoadFactor(other.GetRehashLoadFactor())
		{}

		StableHashMap(const StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& other, Allocator allocator)
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(Copy(other.pvt_Buffer, allocator)), pvt_TotalUsed(other.GetUsed()), pvt_RehashLoadFactor(other.GetRehashLoadFactor())
		{}

		template<destiny::Allocator OtherAllocator>
		StableHashMap(const StableHashMap<Key, Value, HASH_FUNCTION, OtherAllocator>& other, Allocator allocator = {})
			: pvt_NodeReserve(nullptr), pvt_NodesReserved(0), pvt_Buffer(Copy(other.pvt_Buffer, allocator)), pvt_TotalUsed(other.GetUsed()), pvt_RehashLoadFactor(other.GetRehashLoadFactor())
		{}

		StableHashMap(StableHashMap<Key, Value, HASH_FUNCTION, Allocator>&& other)
			: pvt_NodeReserve(other.pvt_NodeReserve), pvt_NodesReserved(other.pvt_NodesReserved), pvt_Buffer(utilities::AsRValue(other.pvt_Buffer)), pvt_TotalUsed(other.GetUsed()), pvt_RehashLoadFactor(other.GetRehashLoadFactor())
		{
			other.pvt_NodeReserve = nullptr;
			other.pvt_NodesReserved = 0;
			other.pvt_Buffer.Reserve(hashmap_detail::DEFAULT_BUCKET_COUNT);
			InitializeBuckets(other.pvt_Buffer);
			other.pvt_TotalUsed = 0;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(const StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& other)
		{
			Flush();
			pvt_Buffer = Copy(other.pvt_Buffer, pvt_Buffer.GetAllocator());
			pvt_TotalUsed = other.GetUsed();
			pvt_RehashLoadFactor = other.pvt_RehashLoadFactor;
			return *this;
		}

		template<destiny::Allocator OtherAllocator >
		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(const StableHashMap<Key, Value, HASH_FUNCTION, OtherAllocator>& other)
		{
			Flush();
			pvt_Buffer = Copy(other.pvt_Buffer, pvt_Buffer.GetAllocator());
			pvt_TotalUsed = other.GetUsed();
			pvt_RehashLoadFactor = other.pvt_RehashLoadFactor;
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& operator=(StableHashMap<Key, Value, HASH_FUNCTION, Allocator>&& other)
		{
			Flush();
			FlushNodeReserve();
			pvt_NodeReserve = other.pvt_NodeReserve;
			other.pvt_NodeReserve = nullptr;
			pvt_NodesReserved = other.pvt_NodesReserved;
			other.pvt_NodesReserved = 0;
			pvt_Buffer = utilities::AsRValue(other.pvt_Buffer);
			other.pvt_Buffer.Reserve(hashmap_detail::DEFAULT_BUCKET_COUNT);
			InitializeBuckets(other.pvt_Buffer);
			pvt_TotalUsed = other.GetUsed();
			other.pvt_TotalUsed = 0;
			return *this;
		}

		Value& operator[](const Key& key)
		{
			return GetOrConstruct(key);
		}

		Value& operator[](Key&& key)
		{
			return GetOrConstruct(utilities::AsRValue(key));
		}

		const Value& operator[](const Key& key) const
		{
			return Get(key);
		}

		bool Contains(const Key& key) const noexcept
		{
			const hashmap_detail::BucketNode<Key, Value>* const* bucket_node = FindConstInsertionPlace(key);
			if (*bucket_node == nullptr)
				return false;
			return true;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(const Key& key, const Value& value)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				node.pub_Value = value;
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::CopyConstructAt(&node.pub_Key, key);
			memory::CopyConstructAt(&node.pub_Value, value);

			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(Key&& key, const Value& value)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				node.pub_Value = value;
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::MoveConstructAt(&node.pub_Key, key);
			memory::CopyConstructAt(&node.pub_Value, value);

			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(const Key& key, Value&& value)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				node.pub_Value = utilities::AsRValue(value);
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::CopyConstructAt(&node.pub_Key, key);
			memory::MoveConstructAt(&node.pub_Value, value);

			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Append(Key&& key, Value&& value)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				node.pub_Value = utilities::AsRValue(value);
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::MoveConstructAt(&node.pub_Key, key);
			memory::MoveConstructAt(&node.pub_Value, value);

			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<Value, Args...>
		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& ConstructAppend(const Key& key, Args&&... args)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				memory::DestroyAt<Value>(&node.pub_Value);
				memory::ConstructAt<Value>(&node.pub_Value, utilities::Forward<Args>(args)...);
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::CopyConstructAt(&node.pub_Key, key);
			memory::ConstructAt<Value, Args...>(&node.pub_Value, utilities::Forward<Args>(args)...);

			pvt_TotalUsed++;
			ConsiderRehash();
			return *this;
		}

		template<typename... Args>
			requires std::constructible_from<Value, Args...>
		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& ConstructAppend(Key&& key, Args&&... args)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
			{
				hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);
				memory::DestroyAt<Value>(&node.pub_Value);
				memory::ConstructAt<Value>(&node.pub_Value, utilities::Forward<Args>(args)...);
				return *this;
			}

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::MoveConstructAt(&node.pub_Key, key);
			memory::ConstructAt<Value, Args...>(&node.pub_Value, utilities::Forward<Args>(args)...);

			pvt_TotalUsed++;

			ConsiderRehash();

			return *this;
		}

		template<typename... Args>
		requires std::constructible_from<Value, Args...>
		Value& GetOrConstruct(const Key& key, Args&&... args)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
				return (*bucket_node)->pub_Value;

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::CopyConstructAt(&node.pub_Key, key);
			memory::ConstructAt<Value, Args...>(&node.pub_Value, utilities::Forward<Args>(args)...);

			pvt_TotalUsed++;

			ConsiderRehash();

			return node.pub_Value;
		}

		template<typename... Args>
		requires std::constructible_from<Value, Args...>
		Value& GetOrConstruct(Key&& key, Args&&... args)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			if (*bucket_node != nullptr)
				return (*bucket_node)->pub_Value;

			*bucket_node = GetFreeNode();

			hashmap_detail::BucketNode<Key, Value>& node = *(*bucket_node);

			memory::MoveConstructAt(&node.pub_Key, key);
			memory::ConstructAt<Value, Args...>(&node.pub_Value, utilities::Forward<Args>(args)...);

			pvt_TotalUsed++;

			ConsiderRehash();

			return node.pub_Value;
		}

		const Value& Get(const Key& key) const
		{
			const hashmap_detail::BucketNode<Key, Value>* const* bucket_node = FindConstInsertionPlace(key);
			const hashmap_detail::BucketNode<Key, Value>* node_ptr = *bucket_node;
			if (node_ptr == nullptr)
				throw std::out_of_range("Key not found.");
			return node_ptr->pub_Value;
		}

		Value& Get(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);
			hashmap_detail::BucketNode<Key, Value>* node_ptr = *bucket_node;
			if (node_ptr == nullptr)
				throw std::out_of_range("Key not found.");
			return node_ptr->pub_Value;
		}

		Value Pop(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);

			if (*bucket_node == nullptr)
				throw std::out_of_range("Key not found.");

			pvt_TotalUsed--;
			return RelinkPopAndRecycleNode(bucket_node);
		}

		Optional<Value> PopIfContains(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);

			if (*bucket_node == nullptr)
				return {};

			pvt_TotalUsed--;
			return Optional<Value>{ RelinkPopAndRecycleNode(bucket_node) };
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Remove(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);

			for (; *bucket_node == nullptr;)
				throw std::out_of_range("Key not found.");

			RelinkDestroyAndRecycleNode(bucket_node);
			pvt_TotalUsed--;
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& RemoveIfContains(const Key& key)
		{
			hashmap_detail::BucketNode<Key, Value>** bucket_node = FindInsertionPlace(key);

			for (; *bucket_node == nullptr;)
				return *this;

			RelinkDestroyAndRecycleNode(bucket_node);
			pvt_TotalUsed--;
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Flush() // Destroys all entries and adds all nodes to the node reserve.
		{
			for (size_t i = 0; i < pvt_Buffer.GetUsed(); i++)
			{
				hashmap_detail::BucketNode<Key, Value>* node_ptr = pvt_Buffer[i];
				for (; node_ptr != nullptr;)
				{
					hashmap_detail::BucketNode<Key, Value>& node = *node_ptr;
					node.Destroy();
					node_ptr = node.pub_Next;
					node.pub_Next = pvt_NodeReserve;
					pvt_NodeReserve = &node;
					pvt_NodesReserved++;
					pvt_TotalUsed--;
				}
				pvt_Buffer[i] = nullptr;
			}

			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& Reserve(size_t no_of_nodes) // Reserves nodes and Rehashs with respect to current rehash load factor to support the given no_of_node in total if no_of_nodes > current nodes.
		{
			if (pvt_Buffer.GetCapacity() < (no_of_nodes / pvt_RehashLoadFactor))
				Rehash(no_of_nodes / pvt_RehashLoadFactor);

			if (no_of_nodes > (pvt_NodesReserved + pvt_TotalUsed))
				ReserveNodes(no_of_nodes - (pvt_NodesReserved + pvt_TotalUsed));
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& ReserveNodesNoRehash(size_t no_of_nodes) // Fills the node reserve with atleast the given no_of_nodes. Does not rehash.
		{
			if (no_of_nodes > pvt_NodesReserved)
				ReserveNodes(no_of_nodes - pvt_NodesReserved);

			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& ReserveExtraNodes(size_t no_of_nodes) // Reserves the given no_of_nodes more no matter what amount of nodes are already in the reserve.
		{
			ReserveNodes(no_of_nodes);
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& ReserveBuckets(size_t no_of_buckets) // Rehashes to the given no_of_buckets if no_of_buckets > current buckets.
		{
			if (no_of_buckets > pvt_Buffer.GetCapacity())
				Rehash(no_of_buckets);
			return *this;
		}

		StableHashMap<Key, Value, HASH_FUNCTION, Allocator>& FlushNodeReserve() // Frees all reserved nodes.
		{
			DeallocateAllReservedNodes();
			return *this;
		}

		size_t GetUsed() const noexcept
		{
			return pvt_TotalUsed;
		}

		size_t GetRehashLoadFactor() const noexcept
		{
			return pvt_RehashLoadFactor;
		}

		size_t GetTotalBuckets() const noexcept
		{
			return pvt_Buffer.GetCapacity();
		}

		size_t GetTotalNodesReserved() const noexcept
		{
			return pvt_NodesReserved;
		}

		double GetCurrentLoadFactor()
		{
			return double(pvt_TotalUsed) / double(pvt_Buffer.GetCapacity());
		}

		Allocator GetAllocator() const noexcept
		{
			return pvt_Buffer.GetAllocator();
		}

		size_t GetTotalMemoryUsed() const noexcept // Returns the total memory footprint in bytes.
		{
			size_t used = 0;
			used += sizeof(size_t) * 2;
			used += pvt_Buffer.GetTotalMemoryUsed();
			used += pvt_TotalUsed * sizeof(hashmap_detail::BucketNode<Key, Value>); // Nodes in pvt_Buffer.
			used += pvt_NodesReserved * sizeof(hashmap_detail::BucketNode<Key, Value>); // Nodes in Reserve.
			return used;
		}
	};
}