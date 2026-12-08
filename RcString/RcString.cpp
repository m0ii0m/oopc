#include "RcString.h"
#include <stdexcept>
#include <vector>

RcString::ref::operator char() const
{
    rcs.checkIndex(i);
	return rcs.data->s[i];
}

RcString::ref& RcString::ref::operator=(const char c)
{
    rcs.checkIndex(i);
	rcs.detach();
	rcs.data->s[i] = c;
	return *this;
}

RcString::ref& RcString::ref::operator=(const ref& r)
{
	return *this = static_cast<char>(r);
}

RcString::ref::ref(RcString& rcs, int i) : rcs(rcs), i(i) {}

RcString::RcString() : data(new RcStringData()) {}

RcString::RcString(const RcString& rcs)
{
	data = rcs.data;
	data->rc++;
}

RcString::RcString(const char* s) : data(new RcStringData())
{
	int i = 0;
	while (s[i] != '\0') {
		data->s.push_back(s[i]);
		i++;
	}
}

RcString::~RcString()
{
	release();
}

int RcString::length() const
{
	return data->s.size();
}

int RcString::getRefCount() const
{
	return data->rc;
}

RcString& RcString::operator=(const RcString& rcs)
{
	rcs.data->rc++;
	release();
	data = rcs.data;
	return *this;
}

char RcString::operator[](int i) const
{
    checkIndex(i);
	return data->s[i];
}

RcString::ref RcString::operator[](int i)
{
	return ref(*this, i);
}

RcString::RcStringData::RcStringData() : rc(1) {}

RcString::RcStringData::RcStringData(const RcStringData& other)
	: rc(1), s(other.s)
{
}

void RcString::release()
{
	data->rc--;
	if (data->rc == 0)
		delete data;
}

void RcString::detach()
{
	if (data->rc == 1) {
		return;
	}
	RcStringData* newData = new RcStringData(*data);
	data->rc--;
	data = newData;
}

void RcString::checkIndex(int i) const
{
	if (i < 0 || i >= length())
		throw std::out_of_range("index out of range");
}

RcString& RcString::operator+=(const RcString& other)
{
	detach();
	int n = other.length();
	for (int i = 0; i < n; i++) {
		data->s.push_back(other[i]);
	}
	return *this;
}

RcString operator+(const RcString& a, const RcString& b)
{
	RcString tmp(a);
	return tmp += b;
}

bool operator==(const RcString& a, const RcString& b)
{
	if (a.length() != b.length())
		return false;
	for (int i = 0; i < a.length(); i++) {
		if (a[i] != b[i])
			return false;
	}
	return true;
}
bool operator!=(const RcString& a, const RcString& b)
{
	return !(a == b);
}

std::ostream& operator<<(std::ostream& os, const RcString& s)
{
	for (int i = 0; i < s.length(); i++) {
		os << s.data->s[i];
	}
	return os;
}
