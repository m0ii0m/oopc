#pragma once

#include <ostream>
#include <string>

class Book {
  public:
	Book() : pages(0), borrowed(false) {}
	Book(std::string author, std::string category, unsigned int pages,
		 bool borrowed)
		: author(author), category(category), pages(pages), borrowed(borrowed)
	{
	}

	friend std::ostream& operator<<(std::ostream& os, const Book& b)
	{
		os << "author: " << b.author << " / category: " << b.category
		   << " / pages: " << b.pages << " / status: "
		   << (b.borrowed ? "borrowed" : "on the bookshelf");
		return os;
	}

	std::string author;
	std::string category;
	unsigned int pages;
	bool borrowed;
};
