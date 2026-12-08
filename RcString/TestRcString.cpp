/*
 * Exercice d'entraînement : RcString (comptage de références + copie à
 * l'écriture).
 *
 * À écrire : RcString.h et RcString.cpp, pour que ce fichier compile sans
 * avertissement avec `make` et que `make run` passe sans fuite sous valgrind.
 *
 * Spécification
 * -------------
 * Une classe RcString qui stocke une chaîne de caractères. Les copies
 * partagent le même tampon et ne le dupliquent qu'au moment d'une
 * modification (copie à l'écriture).
 *
 *   RcString();                         chaîne vide ""
 *   RcString(const char* s);            NON explicit (RcString s = "abc";)
 *   RcString(const RcString& other);    partage les données (refCount++)
 *   ~RcString();
 *   RcString& operator=(const RcString& other);  partage les données
 *
 *   unsigned int length() const;
 *   unsigned int getRefCount() const;
 *
 *   char operator[](unsigned int i) const;        lecture sur un objet const
 *   ??? operator[](unsigned int i);               lecture ET écriture :
 *       - lire s[i] ne doit PAS détacher les données,
 *       - écrire s[i] = 'x' doit détacher les données (si elles sont partagées).
 *       -> il faut une classe proxy imbriquée (comme ElementRef dans Matrix)
 *          avec : operator char() const, operator=(char),
 *                 operator=(const Proxy&).
 *   Un indice >= length() lève std::out_of_range (lecture et écriture).
 *   Une écriture hors limites ne doit rien détacher.
 *
 *   RcString& operator+=(const RcString& other);  détache puis concatène
 *   RcString operator+(const RcString& a, const RcString& b);
 *   bool operator==(const RcString& a, const RcString& b);
 *   bool operator!=(const RcString& a, const RcString& b);
 *   std::ostream& operator<<(std::ostream& os, const RcString& s);
 *       affiche simplement les caractères, sans saut de ligne
 *
 * Conseil : une structure privée (ex. `struct StringData { char* chars;
 * unsigned int size; unsigned int refCount; };`) et deux méthodes privées
 * detach() et release(), comme dans Matrix.
 */

#include "RcString.h"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

string toString(const RcString& s)
{
	ostringstream os;
	os << s;
	return os.str();
}

// ---------------------------------------------------------------------------
// Basic behaviour
// ---------------------------------------------------------------------------

void testDefaultConstructorIsEmpty()
{
	cout << "=== testDefaultConstructorIsEmpty ===" << endl;
	RcString s;
	assert(s.length() == 0);
	assert(s.getRefCount() == 1);
	assert(toString(s) == "");
}


void testConstructorFromCString()
{
	cout << "=== testConstructorFromCString ===" << endl;
	RcString s("hello");
	RcString implicitConv = "world";
	RcString empty("");
	cout << s << " " << implicitConv << endl;
	assert(s.length() == 5);
	assert(implicitConv.length() == 5);
	assert(empty.length() == 0);
	assert(toString(s) == "hello");
	assert(toString(implicitConv) == "world");
}

void testConstructorCopiesTheCString()
{
	cout << "=== testConstructorCopiesTheCString ===" << endl;
	char buffer[] = "abc";
	RcString s(buffer);
	buffer[0] = 'X';
	assert(toString(s) == "abc");
}

void testConstIndexRead()
{
	cout << "=== testConstIndexRead ===" << endl;
	const RcString s("abc");
	assert(s[0] == 'a');
	assert(s[1] == 'b');
	assert(s[2] == 'c');
}

void testIndexWrite()
{
	cout << "=== testIndexWrite ===" << endl;
	RcString s("cat");
	s[0] = 'b';
	assert(toString(s) == "bat");
	s[2] = s[0];
	assert(toString(s) == "bab");
	char c = s[1];
	assert(c == 'a');
}

void testEquality()
{
	cout << "=== testEquality ===" << endl;
	RcString a("abc");
	RcString b("abc");
	RcString c("abd");
	RcString d("ab");
	assert(a == b);
	assert(!(a != b));
	assert(a != c);
	assert(a != d);
	assert(a == "abc");
	assert("abc" == a);
	assert(RcString() == "");
}

void testConcatenation()
{
	cout << "=== testConcatenation ===" << endl;
	RcString a("foo");
	RcString b("bar");
	RcString c = a + b;
	assert(c == "foobar");
	assert(c.length() == 6);
	assert(a == "foo");
	assert(b == "bar");

	assert(a + "!" == "foo!");
	assert(RcString() + a == "foo");
	assert(a + RcString() == "foo");
}

void testPlusEquals()
{
	cout << "=== testPlusEquals ===" << endl;
	RcString s("ab");
	s += "cd";
	assert(s == "abcd");
	s += RcString();
	assert(s == "abcd");
	(s += "e") += "f";
	assert(s == "abcdef");
	assert(s.length() == 6);
}

void testPlusEqualsWithItself()
{
	cout << "=== testPlusEqualsWithItself ===" << endl;
	RcString s("ab");
	s += s;
	assert(s == "abab");
	assert(s.length() == 4);
}

void testOutOfRange()
{
	cout << "=== testOutOfRange ===" << endl;
	RcString s("abc");
	const RcString& cs = s;

	bool thrown = false;
	try {
		char c = cs[3];
		(void)c;
	}
	catch (const out_of_range&) {
		thrown = true;
	}
	assert(thrown);

	thrown = false;
	try {
		s[10] = 'x';
	}
	catch (const out_of_range&) {
		thrown = true;
	}
	assert(thrown);

	thrown = false;
	try {
		RcString empty;
		char c = empty[0];
		(void)c;
	}
	catch (const out_of_range&) {
		thrown = true;
	}
	assert(thrown);
	assert(s == "abc");
}

// ---------------------------------------------------------------------------
// Copies are independent (as seen from the outside)
// ---------------------------------------------------------------------------

void testCopyIsIndependent()
{
	cout << "=== testCopyIsIndependent ===" << endl;
	RcString a("hello");
	RcString b(a);
	RcString c = a;
	b[0] = 'j';
	c[4] = '!';
	assert(a == "hello");
	assert(b == "jello");
	assert(c == "hell!");
}

void testAssignment()
{
	cout << "=== testAssignment ===" << endl;
	RcString a("short");
	RcString b("a much longer string");
	a = b;
	assert(a == "a much longer string");
	b = "x";
	assert(b == "x");
	assert(a == "a much longer string");
	a = RcString();
	assert(a.length() == 0);
}

void testSelfAssignment()
{
	cout << "=== testSelfAssignment ===" << endl;
	RcString a("abc");
	RcString& alias = a;
	a = alias;
	assert(a == "abc");
	assert(a.getRefCount() == 1);
}

void testChainedAssignment()
{
	cout << "=== testChainedAssignment ===" << endl;
	RcString a;
	RcString b("b");
	RcString c("ccc");
	a = b = c;
	assert(a == "ccc" && b == "ccc");
	b[0] = 'X';
	assert(a == "ccc" && c == "ccc" && b == "Xcc");
}

RcString shout(RcString s)
{
	s += "!";
	return s;
}

void testPassAndReturnByValue()
{
	cout << "=== testPassAndReturnByValue ===" << endl;
	RcString a("hey");
	RcString b = shout(a);
	assert(a == "hey");
	assert(b == "hey!");
	assert(a.getRefCount() == 1);
}

void testCopyOutlivesOriginal()
{
	cout << "=== testCopyOutlivesOriginal ===" << endl;
	RcString* original = new RcString("persistent");
	RcString copy(*original);
	assert(copy.getRefCount() == 2);
	delete original;
	assert(copy.getRefCount() == 1);
	assert(copy == "persistent");
}

// ---------------------------------------------------------------------------
// Reference counting
// ---------------------------------------------------------------------------

void testCopySharesData()
{
	cout << "=== testCopySharesData ===" << endl;
	RcString a("shared");
	assert(a.getRefCount() == 1);

	RcString b(a);
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);

	{
		RcString c = b;
		assert(a.getRefCount() == 3);
	}
	assert(a.getRefCount() == 2);
}

void testAssignmentSharesData()
{
	cout << "=== testAssignmentSharesData ===" << endl;
	RcString a("first");
	RcString b("second");
	RcString bCopy(b);
	assert(b.getRefCount() == 2);

	b = a;
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);
	assert(bCopy.getRefCount() == 1);
	assert(bCopy == "second");

	RcString c;
	RcString d;
	c = d = a;
	assert(a.getRefCount() == 4);
}

void testSelfAssignmentWhileShared()
{
	cout << "=== testSelfAssignmentWhileShared ===" << endl;
	RcString a("abc");
	RcString b(a);
	b = b;
	assert(a.getRefCount() == 2);
	b = a;
	assert(a.getRefCount() == 2);
}

void testReadDoesNotDetach()
{
	cout << "=== testReadDoesNotDetach ===" << endl;
	RcString a("read me");
	RcString b(a);

	char c = b[0];
	assert(c == 'r');
	assert(b[1] == 'e');
	cout << "b[2] = " << b[2] << endl;
	unsigned int spaces = 0;
	for (unsigned int i = 0; i < b.length(); i++) {
		if (b[i] == ' ') {
			spaces++;
		}
	}
	assert(spaces == 1);
	assert(a == b);
	assert(toString(b) == "read me");
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);
}

void testWriteDetaches()
{
	cout << "=== testWriteDetaches ===" << endl;
	RcString a("abc");
	RcString b(a);
	RcString c(a);
	assert(a.getRefCount() == 3);

	b[0] = 'X';
	assert(b.getRefCount() == 1);
	assert(a.getRefCount() == 2);
	assert(c.getRefCount() == 2);

	b[1] = 'Y';
	assert(b.getRefCount() == 1);
	assert(b == "XYc");

	c[2] = 'Z';
	assert(a.getRefCount() == 1);
	assert(c.getRefCount() == 1);
	assert(a == "abc");
	assert(c == "abZ");
}

void testProxyToProxyAssignment()
{
	cout << "=== testProxyToProxyAssignment ===" << endl;
	RcString a("abc");
	RcString b(a);

	b[0] = a[2];
	assert(b == "cbc");
	assert(a == "abc");
	assert(a.getRefCount() == 1);
	assert(b.getRefCount() == 1);

	RcString c(a);
	c[0] = c[1];
	assert(c == "bbc");
	assert(a == "abc");
}

void testFailedWriteDoesNotDetach()
{
	cout << "=== testFailedWriteDoesNotDetach ===" << endl;
	RcString a("abc");
	RcString b(a);
	try {
		b[3] = 'x';
		assert(false);
	}
	catch (const out_of_range&) {
	}
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);
}

void testPlusEqualsDetaches()
{
	cout << "=== testPlusEqualsDetaches ===" << endl;
	RcString a("abc");
	RcString b(a);
	b += "def";
	assert(a == "abc");
	assert(b == "abcdef");
	assert(a.getRefCount() == 1);
	assert(b.getRefCount() == 1);

	RcString c(a);
	c += c;
	assert(c == "abcabc");
	assert(a == "abc");
	assert(a.getRefCount() == 1);
}

void testConcatenationDoesNotTouchOperands()
{
	cout << "=== testConcatenationDoesNotTouchOperands ===" << endl;
	RcString a("left");
	RcString aCopy(a);
	RcString b("right");
	RcString c = a + b;
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 1);
	assert(c.getRefCount() == 1);
	assert(c == "leftright");
}

int main()
{
	testDefaultConstructorIsEmpty();
	testConstructorFromCString();
	testConstructorCopiesTheCString();
	testConstIndexRead();
	testIndexWrite();

	testEquality();
	testConcatenation();
	testPlusEquals();
	testPlusEqualsWithItself();
	testOutOfRange();

	testCopyIsIndependent();
	testAssignment();
	testSelfAssignment();
	testChainedAssignment();
	testPassAndReturnByValue();
	testCopyOutlivesOriginal();

	testCopySharesData();
	testAssignmentSharesData();
	testSelfAssignmentWhileShared();
	testReadDoesNotDetach();
	testWriteDetaches();
	testProxyToProxyAssignment();
	testFailedWriteDoesNotDetach();
	testPlusEqualsDetaches();
	testConcatenationDoesNotTouchOperands();



	cout << endl << "All tests passed." << endl;
	return 0;
}
