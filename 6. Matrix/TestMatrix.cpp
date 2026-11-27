#include "Matrix.h"

#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// m = [ 1 2 3 ]
//     [ 4 5 6 ]
Matrix makeA()
{
	Matrix m(2, 3);
	m(0, 0) = 1;
	m(0, 1) = 2;
	m(0, 2) = 3;
	m(1, 0) = 4;
	m(1, 1) = 5;
	m(1, 2) = 6;
	return m;
}

// m = [  7  8 ]
//     [  9 10 ]
//     [ 11 12 ]
Matrix makeB()
{
	Matrix m(3, 2);
	m(0, 0) = 7;
	m(0, 1) = 8;
	m(1, 0) = 9;
	m(1, 1) = 10;
	m(2, 0) = 11;
	m(2, 1) = 12;
	return m;
}

string toString(const Matrix& m)
{
	ostringstream os;
	os << m;
	return os.str();
}

void testDefaultConstructorCreatesEmptyMatrix()
{
	cout << "=== testDefaultConstructorCreatesEmptyMatrix ===" << endl;
	Matrix m;
	cout << m;
	assert(m.isEmpty());
	assert(m.getRows() == 0);
	assert(m.getCols() == 0);
}

void testZeroByZeroIsEmptyMatrix()
{
	cout << "=== testZeroByZeroIsEmptyMatrix ===" << endl;
	Matrix m(0, 0);
	Matrix id = Matrix::identity(0);
	assert(m.isEmpty());
	assert(id.isEmpty());
	assert(m == Matrix());
	assert(id == Matrix());
	assert(m + Matrix() == Matrix());
	assert(m * Matrix() == Matrix());
	assert(toString(m) == "[ empty ]\n");
}

void testConstructorFillsWithValue()
{
	cout << "=== testConstructorFillsWithValue ===" << endl;
	Matrix zeros(2, 3);
	Matrix sevens(3, 2, 7.5);
	cout << zeros << sevens;
	assert(zeros.getRows() == 2 && zeros.getCols() == 3);
	assert(sevens.getRows() == 3 && sevens.getCols() == 2);
	for (unsigned int i = 0; i < 2; i++) {
		for (unsigned int j = 0; j < 3; j++) {
			assert(zeros(i, j) == 0.0);
			assert(sevens(j, i) == 7.5);
		}
	}
}

void testIdentity()
{
	cout << "=== testIdentity ===" << endl;
	Matrix id = Matrix::identity(3);
	cout << id;
	for (unsigned int i = 0; i < 3; i++) {
		for (unsigned int j = 0; j < 3; j++) {
			assert(id(i, j) == (i == j ? 1.0 : 0.0));
		}
	}
}

void testElementReadAndWrite()
{
	cout << "=== testElementReadAndWrite ===" << endl;
	Matrix m = makeA();
	cout << m;
	assert(m(0, 0) == 1);
	assert(m(1, 2) == 6);

	m(1, 2) = -3.5;
	double x = m(1, 2);
	assert(x == -3.5);

	m(0, 0) = m(1, 1);
	assert(m(0, 0) == 5);

	m(0, 1) += 10;
	m(0, 2) -= 1;
	m(1, 0) *= 2;
	assert(m(0, 1) == 12);
	assert(m(0, 2) == 2);
	assert(m(1, 0) == 8);
	cout << m;
}

void testConstElementAccess()
{
	cout << "=== testConstElementAccess ===" << endl;
	const Matrix m = makeA();
	assert(m(0, 1) == 2);
	assert(m(1, 0) == 4);
}

void testStreamInsertion()
{
	cout << "=== testStreamInsertion ===" << endl;
	Matrix m(2, 2);
	m(0, 0) = 1;
	m(0, 1) = -2.5;
	m(1, 0) = 30;
	m(1, 1) = 0;
	cout << m;
	assert(toString(m) == "[        1     -2.5 ]\n"
						  "[       30        0 ]\n");
	assert(toString(Matrix()) == "[ empty ]\n");
}

void testCopyConstructorIsIndependent()
{
	cout << "=== testCopyConstructorIsIndependent ===" << endl;
	Matrix a = makeA();
	Matrix b(a);
	Matrix c = a;
	assert(b == a);
	assert(c == a);

	b(0, 0) = 100;
	c(1, 2) = -1;
	assert(a == makeA());
	assert(b(0, 0) == 100 && c(0, 0) == 1);
	assert(c(1, 2) == -1 && b(1, 2) == 6);
}

void testCopyOfEmptyMatrix()
{
	cout << "=== testCopyOfEmptyMatrix ===" << endl;
	Matrix empty;
	Matrix copy(empty);
	assert(copy.isEmpty());
	assert(copy == empty);
}

void testAssignmentIsIndependent()
{
	cout << "=== testAssignmentIsIndependent ===" << endl;
	Matrix a = makeA();
	Matrix b(2, 3, 9.0);
	b = a;
	assert(b == a);

	b(1, 1) = 0;
	a(0, 0) = -7;
	assert(a(1, 1) == 5);
	assert(b(0, 0) == 1);
}

void testAssignmentChangesSize()
{
	cout << "=== testAssignmentChangesSize ===" << endl;
	Matrix a = makeA();
	Matrix b = makeB();

	a = b;
	assert(a.getRows() == 3 && a.getCols() == 2);
	assert(a == makeB());

	Matrix big(10, 10, 1.0);
	big = makeA();
	assert(big == makeA());

	Matrix empty;
	empty = makeB();
	assert(empty == makeB());

	b = Matrix();
	assert(b.isEmpty());
	assert(b == Matrix());
}

void testSelfAssignment()
{
	cout << "=== testSelfAssignment ===" << endl;
	Matrix a = makeA();
	Matrix& alias = a;
	a = alias;
	assert(a == makeA());

	Matrix empty;
	Matrix& emptyAlias = empty;
	empty = emptyAlias;
	assert(empty.isEmpty());
}

void testChainedAssignment()
{
	cout << "=== testChainedAssignment ===" << endl;
	Matrix a;
	Matrix b(1, 1);
	Matrix c = makeA();
	a = b = c;
	assert(a == c && b == c);

	b(0, 0) = 50;
	assert(a(0, 0) == 1 && c(0, 0) == 1);
}

void testCopyOutlivesOriginal()
{
	cout << "=== testCopyOutlivesOriginal ===" << endl;
	Matrix* original = new Matrix(makeA());
	Matrix copy(*original);
	Matrix assigned;
	assigned = *original;

	delete original;
	assert(copy == makeA());
	assert(assigned == makeA());
	copy(0, 0) = 42;
	assert(copy(0, 0) == 42);
}

Matrix modifyCopy(Matrix m)
{
	m(0, 0) = -1;
	return m;
}

void testPassAndReturnByValue()
{
	cout << "=== testPassAndReturnByValue ===" << endl;
	Matrix a = makeA();
	Matrix b = modifyCopy(a);
	assert(a == makeA());
	assert(b(0, 0) == -1);
	assert(b(1, 2) == 6);
}

void testCopyConstructorSharesData()
{
	cout << "=== testCopyConstructorSharesData ===" << endl;
	Matrix a = makeA();
	assert(a.getRefCount() == 1);

	Matrix b(a);
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);

	Matrix c = b;
	assert(a.getRefCount() == 3);

	{
		Matrix d(c);
		assert(a.getRefCount() == 4);
	}
	assert(a.getRefCount() == 3);
}

void testAssignmentSharesData()
{
	cout << "=== testAssignmentSharesData ===" << endl;
	Matrix a = makeA();
	Matrix b = makeB();
	Matrix bCopy(b);
	assert(b.getRefCount() == 2);

	b = a;
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);
	assert(bCopy.getRefCount() == 1);
	assert(bCopy == makeB());

	Matrix empty;
	empty = a;
	assert(a.getRefCount() == 3);
}

void testSelfAssignmentKeepsRefCount()
{
	cout << "=== testSelfAssignmentKeepsRefCount ===" << endl;
	Matrix a = makeA();
	Matrix& alias = a;
	a = alias;
	assert(a.getRefCount() == 1);

	Matrix b(a);
	b = a;
	assert(a.getRefCount() == 2);
	b = b;
	assert(a.getRefCount() == 2);
	assert(b == makeA());
}

void testChainedAssignmentSharesData()
{
	cout << "=== testChainedAssignmentSharesData ===" << endl;
	Matrix a;
	Matrix b;
	Matrix c = makeA();
	a = b = c;
	assert(c.getRefCount() == 3);
}

void testReadDoesNotDetach()
{
	cout << "=== testReadDoesNotDetach ===" << endl;
	Matrix a = makeA();
	Matrix b(a);

	double sum = 0.0;
	for (unsigned int i = 0; i < b.getRows(); i++) {
		for (unsigned int j = 0; j < b.getCols(); j++) {
			sum += b(i, j);
		}
	}
	assert(sum == 21);
	double x = b(1, 1);
	assert(x == 5);
	cout << "b(0, 2) = " << b(0, 2) << endl;
	assert(b(0, 0) == 1);
	assert(a.getRefCount() == 2);
	assert(b.getRefCount() == 2);
}

void testWriteDetaches()
{
	cout << "=== testWriteDetaches ===" << endl;
	Matrix a = makeA();
	Matrix b(a);
	Matrix c(a);
	assert(a.getRefCount() == 3);

	b(0, 0) = 100;
	assert(b.getRefCount() == 1);
	assert(a.getRefCount() == 2);
	assert(b(0, 0) == 100);
	assert(a(0, 0) == 1);
	assert(c(0, 0) == 1);

	b(1, 1) = 200;
	assert(b.getRefCount() == 1);
	assert(a(1, 1) == 5);

	c(1, 2) += 1;
	assert(c.getRefCount() == 1);
	assert(a.getRefCount() == 1);
	assert(c(1, 2) == 7);
	assert(a(1, 2) == 6);
}

void testElementCopyBetweenSharingMatrices()
{
	cout << "=== testElementCopyBetweenSharingMatrices ===" << endl;
	Matrix a = makeA();
	Matrix b(a);

	b(0, 0) = a(1, 2);
	assert(b(0, 0) == 6);
	assert(a(0, 0) == 1);
	assert(a.getRefCount() == 1);
	assert(b.getRefCount() == 1);
}

void testCopyOutlivesOriginalRefCount()
{
	cout << "=== testCopyOutlivesOriginalRefCount ===" << endl;
	Matrix* original = new Matrix(makeA());
	Matrix copy(*original);
	assert(copy.getRefCount() == 2);

	delete original;
	assert(copy.getRefCount() == 1);
	assert(copy == makeA());
}

Matrix passByValue(Matrix m, unsigned int expectedRefCount)
{
	assert(m.getRefCount() == expectedRefCount);
	return m;
}

void testPassByValueSharesData()
{
	cout << "=== testPassByValueSharesData ===" << endl;
	Matrix a = makeA();
	Matrix b = passByValue(a, 2);
	assert(a.getRefCount() == 2);
	assert(b == a);
}

void testArithmeticDetachesOnlyTheResult()
{
	cout << "=== testArithmeticDetachesOnlyTheResult ===" << endl;
	Matrix a = makeA();
	Matrix shared(a);

	a += makeA();
	assert(a.getRefCount() == 1);
	assert(shared.getRefCount() == 1);
	assert(shared == makeA());

	Matrix c(a);
	c *= 3;
	assert(a == 2.0 * makeA());
	assert(c == 6.0 * makeA());

	Matrix d(a);
	Matrix e(a);
	d *= makeB();
	assert(d.getRefCount() == 1);
	assert(e.getRefCount() == 2);
	assert(e == 2.0 * makeA());

	Matrix sum = a + makeA();
	assert(sum.getRefCount() == 1);
	assert(a.getRefCount() == 2);
}

void testReadReplacesSharedMatrixOnly()
{
	cout << "=== testReadReplacesSharedMatrixOnly ===" << endl;
	Matrix a = makeB();
	Matrix b(a);
	istringstream in("2 3  1 2 3  4 5 6");
	in >> b;
	assert(b == makeA());
	assert(a == makeB());
	assert(a.getRefCount() == 1);
	assert(b.getRefCount() == 1);
}

void testFailuresKeepDataShared()
{
	cout << "=== testFailuresKeepDataShared ===" << endl;
	Matrix a = makeA();
	Matrix b(a);

	try {
		b(9, 9) = 1;
		assert(false);
	}
	catch (const IndexOutOfRangeException& e) {
		cout << "caught IndexOutOfRangeException: " << e.what() << endl;
	}
	assert(a.getRefCount() == 2);

	try {
		b += makeB();
		assert(false);
	}
	catch (const DimensionMismatchException& e) {
		cout << "caught DimensionMismatchException: " << e.what() << endl;
	}
	assert(a.getRefCount() == 2);

	ifstream file("data/missing_values.txt");
	assert(file.is_open());
	try {
		file >> b;
		assert(false);
	}
	catch (const InvalidFormatException& e) {
		cout << "caught InvalidFormatException: " << e.what() << endl;
	}
	assert(a.getRefCount() == 2);
	assert(b == makeA());
}

void demoReferenceCounting()
{
	cout << "=== demoReferenceCounting ===" << endl;
	Matrix a = makeA();
	cout << "a created: refCount " << a.getRefCount() << endl;
	Matrix b(a);
	cout << "b(a): refCount " << a.getRefCount() << endl;
	Matrix c;
	c = a;
	cout << "c = a: refCount " << a.getRefCount() << endl;
	cout << "read c(1, 1) = " << c(1, 1) << ": refCount " << a.getRefCount()
		 << endl;
	c(1, 1) = 0;
	cout << "write c(1, 1) = 0: refCount a " << a.getRefCount() << ", c "
		 << c.getRefCount() << endl;
}

void testAddition()
{
	cout << "=== testAddition ===" << endl;
	Matrix a = makeA();
	Matrix b(2, 3, 1.5);
	Matrix sum = a + b;
	cout << sum;
	for (unsigned int i = 0; i < 2; i++) {
		for (unsigned int j = 0; j < 3; j++) {
			assert(sum(i, j) == a(i, j) + 1.5);
		}
	}

	a += b;
	assert(a == sum);

	a += a;
	assert(a == 2.0 * sum);
}

void testSubtraction()
{
	cout << "=== testSubtraction ===" << endl;
	Matrix a = makeA();
	Matrix b(2, 3, 1.0);
	Matrix diff = a - b;
	cout << diff;
	assert(diff(0, 0) == 0);
	assert(diff(1, 2) == 5);

	a -= b;
	assert(a == diff);

	a -= a;
	assert(a == Matrix(2, 3));
}

void testMultiplication()
{
	cout << "=== testMultiplication ===" << endl;
	Matrix a = makeA();
	Matrix b = makeB();
	Matrix p = a * b;
	cout << p;
	assert(p.getRows() == 2 && p.getCols() == 2);
	assert(p(0, 0) == 58);
	assert(p(0, 1) == 64);
	assert(p(1, 0) == 139);
	assert(p(1, 1) == 154);

	Matrix q = b * a;
	assert(q.getRows() == 3 && q.getCols() == 3);
	assert(q(0, 0) == 39);
	assert(q(2, 2) == 105);

	assert(a * Matrix::identity(3) == a);
	assert(Matrix::identity(2) * a == a);

	a *= b;
	assert(a == p);

	Matrix sq = p;
	sq *= sq;
	assert(sq == p * p);
	assert(sq(0, 0) == 58 * 58 + 64 * 139);
}

void testScalarMultiplication()
{
	cout << "=== testScalarMultiplication ===" << endl;
	Matrix a = makeA();
	Matrix m = a * 2.0;
	cout << m;
	assert(m == 2.0 * a);
	assert(m(1, 2) == 12);
	a *= -1;
	assert(a(0, 0) == -1 && a(1, 2) == -6);
}

void testArithmeticDoesNotModifyOperands()
{
	cout << "=== testArithmeticDoesNotModifyOperands ===" << endl;
	Matrix a = makeA();
	Matrix b = makeB();
	Matrix c(2, 3, 1.0);

	Matrix r1 = a + c;
	Matrix r2 = a - c;
	Matrix r3 = a * b;
	Matrix r4 = a * 3.0;
	assert(a == makeA());
	assert(b == makeB());
	assert(c == Matrix(2, 3, 1.0));
}

void testComparison()
{
	cout << "=== testComparison ===" << endl;
	Matrix a = makeA();
	Matrix b = makeA();
	assert(a == b);
	assert(!(a != b));
	assert(a == a);

	b(1, 1) = 0;
	assert(a != b);
	assert(!(a == b));

	assert(Matrix(2, 3) != Matrix(3, 2));
	assert(Matrix(2, 2) != Matrix(2, 3));
	assert(Matrix() == Matrix());
	assert(Matrix() != Matrix(1, 1));
}

void testReadFromFileStream()
{
	cout << "=== testReadFromFileStream ===" << endl;
	ifstream file("data/A.txt");
	assert(file.is_open());
	Matrix m;
	file >> m;
	cout << m;
	assert(m == makeA());
}

void testReadSeveralMatricesFromOneStream()
{
	cout << "=== testReadSeveralMatricesFromOneStream ===" << endl;
	ifstream file("data/two.txt");
	assert(file.is_open());
	Matrix m1;
	Matrix m2;
	file >> m1 >> m2;
	cout << m1 << m2;
	assert(m1(0, 0) == 1 && m1(1, 1) == 4);
	assert(m2(0, 0) == 5 && m2(1, 1) == 8);
}

void testReadReplacesPreviousContent()
{
	cout << "=== testReadReplacesPreviousContent ===" << endl;
	Matrix m = makeB();
	istringstream in("2 3  1 2 3  4 5 6");
	in >> m;
	assert(m.getRows() == 2 && m.getCols() == 3);
	assert(m == makeA());
}

void testFromFile()
{
	cout << "=== testFromFile ===" << endl;
	Matrix a = Matrix::fromFile("data/A.txt");
	Matrix b = Matrix::fromFile("data/B.txt");
	assert(a == makeA());
	assert(b == makeB());
	cout << a * b;
}

void assertInvalidDimensions(unsigned int rows, unsigned int cols)
{
	try {
		Matrix m(rows, cols);
		assert(false);
	}
	catch (const InvalidDimensionsException& e) {
		cout << "caught InvalidDimensionsException: " << e.what() << endl;
	}
}

void assertIndexOutOfRange(const Matrix& m, unsigned int row, unsigned int col)
{
	try {
		m(row, col);
		assert(false);
	}
	catch (const IndexOutOfRangeException& e) {
		cout << "caught IndexOutOfRangeException: " << e.what() << endl;
	}
}

void assertInvalidFormat(const string& path)
{
	try {
		Matrix::fromFile(path);
		assert(false);
	}
	catch (const InvalidFormatException& e) {
		cout << "caught InvalidFormatException: " << e.what() << endl;
	}
}

void testInvalidDimensionsThrows()
{
	cout << "=== testInvalidDimensionsThrows ===" << endl;
	assertInvalidDimensions(0, 3);
	assertInvalidDimensions(3, 0);
	assertInvalidDimensions(0, 1);
}

void testIndexOutOfRangeThrows()
{
	cout << "=== testIndexOutOfRangeThrows ===" << endl;
	Matrix m = makeA();
	assertIndexOutOfRange(m, 2, 0);
	assertIndexOutOfRange(m, 0, 3);
	assertIndexOutOfRange(m, 0, -1);
	assertIndexOutOfRange(Matrix(), 0, 0);

	try {
		m(5, 5) = 1;
		assert(false);
	}
	catch (const IndexOutOfRangeException& e) {
		cout << "caught IndexOutOfRangeException: " << e.what() << endl;
	}

	assert(m == makeA());
}

void testDimensionMismatchThrows()
{
	cout << "=== testDimensionMismatchThrows ===" << endl;
	Matrix a = makeA();
	Matrix b = makeB();

	try {
		a + b;
		assert(false);
	}
	catch (const DimensionMismatchException& e) {
		cout << "caught DimensionMismatchException: " << e.what() << endl;
	}

	try {
		a -= b;
		assert(false);
	}
	catch (const DimensionMismatchException& e) {
		cout << "caught DimensionMismatchException: " << e.what() << endl;
	}

	try {
		a* a;
		assert(false);
	}
	catch (const DimensionMismatchException& e) {
		cout << "caught DimensionMismatchException: " << e.what() << endl;
	}

	try {
		a *= Matrix(2, 2);
		assert(false);
	}
	catch (const DimensionMismatchException& e) {
		cout << "caught DimensionMismatchException: " << e.what() << endl;
	}

	assert(a == makeA());
	assert(b == makeB());
}

void testFileOpenThrows()
{
	cout << "=== testFileOpenThrows ===" << endl;
	try {
		Matrix::fromFile("data/does_not_exist.txt");
		assert(false);
	}
	catch (const FileOpenException& e) {
		cout << "caught FileOpenException: " << e.what() << endl;
	}
}

void testInvalidFormatThrows()
{
	cout << "=== testInvalidFormatThrows ===" << endl;
	assertInvalidFormat("data/bad_dims.txt");
	assertInvalidFormat("data/negative_dims.txt");
	assertInvalidFormat("data/missing_values.txt");
	assertInvalidFormat("data/not_number.txt");
}

void testFailedReadLeavesMatrixUnchanged()
{
	cout << "=== testFailedReadLeavesMatrixUnchanged ===" << endl;
	Matrix m = makeA();
	ifstream file("data/missing_values.txt");
	assert(file.is_open());
	try {
		file >> m;
		assert(false);
	}
	catch (const InvalidFormatException& e) {
		cout << "caught InvalidFormatException: " << e.what() << endl;
	}
	assert(m == makeA());
}

void testCatchByBaseClass()
{
	cout << "=== testCatchByBaseClass ===" << endl;
	int caught = 0;
	try {
		Matrix(0, 1);
	}
	catch (const MatrixException& e) {
		cout << "caught MatrixException: " << e.what() << endl;
		caught++;
	}
	try {
		makeA() * makeA();
	}
	catch (const exception& e) {
		cout << "caught std::exception: " << e.what() << endl;
		caught++;
	}
	assert(caught == 2);
}

int main()
{
	testDefaultConstructorCreatesEmptyMatrix();
	testZeroByZeroIsEmptyMatrix();
	testConstructorFillsWithValue();
	testIdentity();
	testElementReadAndWrite();
	testConstElementAccess();
	testStreamInsertion();

	testCopyConstructorIsIndependent();
	testCopyOfEmptyMatrix();
	testAssignmentIsIndependent();
	testAssignmentChangesSize();
	testSelfAssignment();
	testChainedAssignment();
	testCopyOutlivesOriginal();
	testPassAndReturnByValue();

	testCopyConstructorSharesData();
	testAssignmentSharesData();
	testSelfAssignmentKeepsRefCount();
	testChainedAssignmentSharesData();
	testReadDoesNotDetach();
	testWriteDetaches();
	testElementCopyBetweenSharingMatrices();
	testCopyOutlivesOriginalRefCount();
	testPassByValueSharesData();
	testArithmeticDetachesOnlyTheResult();
	testReadReplacesSharedMatrixOnly();
	testFailuresKeepDataShared();
	demoReferenceCounting();

	testAddition();
	testSubtraction();
	testMultiplication();
	testScalarMultiplication();
	testArithmeticDoesNotModifyOperands();
	testComparison();

	testReadFromFileStream();
	testReadSeveralMatricesFromOneStream();
	testReadReplacesPreviousContent();
	testFromFile();

	testInvalidDimensionsThrows();
	testIndexOutOfRangeThrows();
	testDimensionMismatchThrows();
	testFileOpenThrows();
	testInvalidFormatThrows();
	testFailedReadLeavesMatrixUnchanged();
	testCatchByBaseClass();

	cout << "All tests passed" << endl;
	return 0;
}
