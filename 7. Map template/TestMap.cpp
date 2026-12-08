#include "Employee.h"													// Defines class Employee
#include "Map.h"														// Defines template Map<Key, Value>
#include "Book.h"
#include <iostream>
#include <string>

using namespace std;

typedef unsigned int ID; 												// Identification number of employee
typedef Map<ID, Employee> Database; 									// Database of employees
typedef Map<string, Book> Library;

void addEmployees(Database& database);
void modifyEmployees(Database& database);
void testKeyNotInDB(Database& database);
void testBooks();

int main() {
	Database database;
	addEmployees(database);

	Database newDatabase = database;									// Make a copy of database
	newDatabase.add(830505432, Employee("Ewa Nowak", "charwoman", 43));	// Add fourth employee
	modifyEmployees(newDatabase);

	cout << "Original database:" << endl << database << endl;
	cout << "Modified database:" << endl << newDatabase << endl;

	database = newDatabase;												// Update original database

	cout << "Database after the assignment:" << endl << database << endl;

	// Tests
	// Key already in DB
	database.add(510212881, Employee("Ludovic Régnier", "client", 22));
	testKeyNotInDB(database);

	cout << "Database after tests:" << endl << database << endl;

	testBooks();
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

void testKeyNotInDB(Database& database) {
    ID id = 1000;
    Employee* employeePtr = database.find(id);
    if(employeePtr == nullptr) {
        cout << "Key '" << id << "' not found in database" << endl;
    }
}

void testBooks() {
    Library library;
    library.add("The Lord of the Rings", Book("J.R.R. Tolkien", "Fantasy", 1216, false));
    library.add("Le Comte de Monte-Cristo", Book("Alexandre Dumas", "Novel", 1500, false));

    cout << "Original library:\n" << library << endl;

    Book* BookPtr = library.find("Le Comte de Monte-Cristo");
    BookPtr->borrowed = true;
    BookPtr->nop = 1499;

    cout << "Modified library:\n" << library << endl;
}
