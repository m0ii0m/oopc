#pragma once

#include <ostream>
#include <string>

class Employee {
  public:
	Employee() : age(0) {}
	Employee(std::string name, std::string position, int age)
		: name(name), position(position), age(age)
	{
	}

	friend std::ostream& operator<<(std::ostream& os, const Employee& e)
	{
		os << "name: " << e.name << " / position: " << e.position
		   << " / age: " << e.age;
		return os;
	}

	std::string name;
	std::string position;
	int age;
};
