#pragma once

#include <ostream>
#include <string>

class Book {
  public:
	Book() : nop(0), borrowed(false) {}
	Book(std::string author, std::string category, unsigned int nop,
		 bool borrowed)
		: author(author), category(category), nop(nop), borrowed(borrowed)
	{
	}

	friend std::ostream& operator<<(std::ostream& os, const Book& b)
	{
		os << "author: " << b.author << " / category: " << b.category
		   << " / nop: " << b.nop << " / borrowed: " << std::boolalpha << b.borrowed;
		return os;
	}

	std::string author;
	std::string category;
	unsigned int nop;
	bool borrowed;
};
