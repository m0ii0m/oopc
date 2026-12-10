#pragma once

#include <cstddef>
#include <ostream>

template <class K, class V> class Map {
  public:
	Map() : keys(nullptr), values(nullptr), size(0), capacity(0)
	{
		allocate(1);
	}
	Map(const Map& m) : keys(nullptr), values(nullptr), size(0), capacity(0)
	{
		copy(m);
	}
	~Map()
	{
		release();
	}

	bool add(const K& key, const V& value)
	{
		V* existing = find(key);
		if (existing != nullptr) {
			*existing = value;
			return false;
		}
		if (size == capacity)
			grow();
		keys[size] = key;
		values[size] = value;
		size++;
		return true;
	}

	V* find(const K& key)
	{
		for (std::size_t i = 0; i < size; i++) {
			if (keys[i] == key)
				return &values[i];
		}
		return nullptr;
	}

	const V* find(const K& key) const
	{
		for (std::size_t i = 0; i < size; i++) {
			if (keys[i] == key)
				return &values[i];
		}
		return nullptr;
	}

	std::size_t getSize() const
	{
		return size;
	}

	Map& operator=(const Map& m)
	{
		if (this != &m) {
			release();
			copy(m);
		}
		return *this;
	}

	friend std::ostream& operator<<(std::ostream& os, const Map<K, V>& m)
	{
		os << "[\n";
		for (std::size_t i = 0; i < m.size; i++) {
			os << "(" << m.keys[i] << ") : (" << m.values[i] << "),\n";
		}
		os << "]";
		return os;
	}

  private:
	K* keys;
	V* values;
	std::size_t size;
	std::size_t capacity;

	void allocate(std::size_t cap)
	{
		keys = new K[cap];
		values = new V[cap];
		capacity = cap;
	}

	void grow()
	{
		K* oldKeys = keys;
		V* oldValues = values;
		allocate(capacity * 2);
		for (std::size_t i = 0; i < size; i++) {
			keys[i] = oldKeys[i];
			values[i] = oldValues[i];
		}
		delete[] oldKeys;
		delete[] oldValues;
	}

	void release()
	{
		delete[] keys;
		delete[] values;
	}

	void copy(const Map& m)
	{
		allocate(m.size < 1 ? 1 : m.size);
		for (std::size_t i = 0; i < m.size; i++) {
			keys[i] = m.keys[i];
			values[i] = m.values[i];
		}
		size = m.size;
	}
};
