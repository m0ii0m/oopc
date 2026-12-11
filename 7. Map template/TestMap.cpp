#include "Employee.h"													// Defines class Employee
#include "Map.h"														// Defines template Map<Key, Value>
#include "Book.h"
#include <cassert>
#include <iostream>
#include <string>

using namespace std;

typedef unsigned int ID; 												// Identification number of employee
typedef Map<ID, Employee> Database; 									// Database of employees
typedef Map<string, Book> Library;

void addEmployees(Database& database);
void modifyEmployees(Database& database);
void testDuplicateKey(Database& database);
void testKeyNotInDB(const Database& database);
void testEmptyMapCopy();
void testEmployees();
void testBooks();

int main() {
	testEmployees();
	testBooks();

	cout << "All tests passed" << endl;
}

void testEmployees() {
	Database database;
	addEmployees(database);

	Database newDatabase = database;									// Make a copy of database
	newDatabase.add(830505432, Employee("Ewa Nowak", "charwoman", 43));	// Add fourth employee
	modifyEmployees(newDatabase);

	cout << "Original database:" << endl << database << endl;
	cout << "Modified database:" << endl << newDatabase << endl;

	database = newDatabase;												// Update original database

	cout << "Database after the assignment:" << endl << database << endl;

	testDuplicateKey(database);
	testKeyNotInDB(database);
	testEmptyMapCopy();
}

void addEmployees(Database& database) {
	database.add(761028073, Employee("Jan Kowalski", "salesman", 28)); 	// Add first employee: name: Jan Kowalski, position: salseman, age: 28,
	database.add(510212881, Employee("Adam Nowak", "storekeeper", 54));	// Add second employee
	database.add(730505129, Employee("Anna Zaradna", "secretary", 32));	// Add third employee
}

void modifyEmployees(Database& database) {
	Employee* employeePtr;

	employeePtr = database.find(510212881);								// Find employee using its ID
	employeePtr->position = "salesman";									// Modify the position of employee

	employeePtr = database.find(761028073);								// Find employee using its ID
	employeePtr->age = 29;												// Modify the age of employee
}

void testDuplicateKey(Database& database) {
	ID id = 510212881;
	size_t sizeBefore = database.getSize();

	bool inserted = database.add(id, Employee("Piotr Wisniewski", "manager", 40));

	assert(!inserted);
	assert(database.getSize() == sizeBefore);
	Employee* employeePtr = database.find(id);
	assert(employeePtr != nullptr);
	assert(employeePtr->name == "Piotr Wisniewski");
	assert(employeePtr->position == "manager");
	assert(employeePtr->age == 40);
}

void testKeyNotInDB(const Database& database) {
	assert(database.find(1000) == nullptr);
}

void testEmptyMapCopy() {
	Database empty;
	Database copy = empty;
	bool inserted1 = copy.add(1, Employee("Test", "tester", 30));
	bool inserted2 = copy.add(2, Employee("Test2", "tester", 31));
	assert(inserted1 && inserted2);
	assert(copy.getSize() == 2);
	assert(empty.getSize() == 0);

	Database assigned;
	assigned.add(3, Employee("Test3", "tester", 32));
	assigned = empty;
	assert(assigned.getSize() == 0);
	assert(assigned.find(3) == nullptr);
	bool inserted = assigned.add(4, Employee("Test4", "tester", 33));
	assert(inserted);
	assert(assigned.getSize() == 1);
}

bool borrowBook(Library& library, const string& title) {
	Book* bookPtr = library.find(title);
	if (bookPtr == nullptr || bookPtr->borrowed)
		return false;
	bookPtr->borrowed = true;
	return true;
}

void testBooks() {
	Library library;
	library.add("The Lord of the Rings", Book("J.R.R. Tolkien", "Fantasy", 1216, false));
	library.add("Le Comte de Monte-Cristo", Book("Alexandre Dumas", "Novel", 1500, false));
	library.add("Dune", Book("Frank Herbert", "Science fiction", 896, false));

	cout << "Original library:" << endl << library << endl;

	Library libraryCopy = library;

	bool borrowedOk = borrowBook(library, "Le Comte de Monte-Cristo");
	assert(borrowedOk);
	assert(library.find("Le Comte de Monte-Cristo")->borrowed);
	bool borrowedTwice = borrowBook(library, "Le Comte de Monte-Cristo");
	assert(!borrowedTwice);
	bool borrowedMissing = borrowBook(library, "Harry Potter");
	assert(!borrowedMissing);

	size_t sizeBefore = library.getSize();
	bool inserted = library.add("Dune", Book("Frank Herbert", "Science fiction", 912, false));
	assert(!inserted);
	assert(library.getSize() == sizeBefore);
	assert(library.find("Dune")->pages == 912);

	assert(library.find("Harry Potter") == nullptr);

	assert(!libraryCopy.find("Le Comte de Monte-Cristo")->borrowed);
	assert(libraryCopy.find("Dune")->pages == 896);

	cout << "Modified library:" << endl << library << endl;
}
