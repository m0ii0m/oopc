#pragma once

#include <cstddef>
#include <exception>
#include <ostream>
#include <string>

class MapException : public std::exception {
  public:
	explicit MapException(const std::string& message) : message(message) {}
	const char* what() const noexcept override
	{
		return message.c_str();
	}

  private:
	std::string message;
};

class ElementNotFoundException : public MapException {
  public:
	ElementNotFoundException() : MapException("Element not found") {}
};

template <class K, class V> class Map {
  public:
	Map()
	{
		capacity = 1;
		keys = new K[capacity];
		values = new V[capacity];
		size = 0;
	}
	Map(const Map& m)
	{
		copy(m);
	}
	~Map()
	{
		release();
	}

	void add(const K& key, const V& value)
	{
		if (size == capacity) {
			K* keys_tmp = new K[capacity * 2];
			V* values_tmp = new V[capacity * 2];
			for (size_t i = 0; i < size; i++) {
				keys_tmp[i] = keys[i];
				values_tmp[i] = values[i];
			}
			release();
			keys = keys_tmp;
			values = values_tmp;
			capacity *= 2;
		}
		V* tmp = find(key);
		if (tmp == nullptr) {
			keys[size] = key;
			values[size] = value;
			size++;
			return;
		}
		for (size_t i = 0; i < size; i++) {
			if (keys[i] == key) {
				values[i] = value;
				return;
			}
		}
	}

	V* find(const K& key)
	{
		for (size_t i = 0; i < size; i++) {
			if (keys[i] == key)
				return &values[i];
		}
		// throw ElementNotFoundException();
		return nullptr;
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
		for (size_t i = 0; i < m.size; i++) {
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

	void release()
	{
		delete[] keys;
		delete[] values;
	}

	void copy(const Map& m)
	{
		keys = new K[m.size];
		values = new V[m.size];
		for (size_t i = 0; i < m.size; i++) {
			keys[i] = m.keys[i];
			values[i] = m.values[i];
		}
		size = m.size;
		capacity = m.size < 2 ? 1 : m.size;
	}
};
