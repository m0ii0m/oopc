#include "Matrix.h"

#include <fstream>
#include <iomanip>

using namespace std;

double** Matrix::allocate(unsigned int rows, unsigned int cols)
{
	if (rows == 0 || cols == 0) {
		return nullptr;
	}
	double** values = new double*[rows];
	try {
		values[0] = new double[rows * cols]();
	}
	catch (...) {
		delete[] values;
		throw;
	}
	for (unsigned int i = 1; i < rows; i++) {
		values[i] = values[i - 1] + cols;
	}
	return values;
}

void Matrix::deallocate(double** values)
{
	if (values != nullptr) {
		delete[] values[0];
		delete[] values;
	}
}

Matrix::Matrix() : values(nullptr), rows(0), cols(0) {}

Matrix::Matrix(unsigned int rows, unsigned int cols, double value)
	: values(nullptr), rows(rows), cols(cols)
{
	if ((rows == 0) != (cols == 0)) {
		throw InvalidDimensionsException(rows, cols);
	}
	values = allocate(rows, cols);
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] = value;
	}
}

Matrix::Matrix(const Matrix& other)
	: values(allocate(other.rows, other.cols)), rows(other.rows),
	  cols(other.cols)
{
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] = other.values[0][i];
	}
}

Matrix::~Matrix()
{
	deallocate(values);
}

Matrix& Matrix::operator=(const Matrix& other)
{
	if (this == &other) {
		return *this;
	}
	double** tmp = allocate(other.rows, other.cols);
	for (unsigned int i = 0; i < other.rows * other.cols; i++) {
		tmp[0][i] = other.values[0][i];
	}
	deallocate(values);
	values = tmp;
	rows = other.rows;
	cols = other.cols;
	return *this;
}

Matrix Matrix::identity(unsigned int size)
{
	Matrix m(size, size);
	for (unsigned int i = 0; i < size; i++) {
		m.values[i][i] = 1.0;
	}
	return m;
}

Matrix Matrix::fromFile(const string& path)
{
	ifstream file(path);
	if (!file.is_open()) {
		throw FileOpenException(path);
	}
	Matrix m;
	file >> m;
	return m;
}

unsigned int Matrix::getRows() const
{
	return rows;
}

unsigned int Matrix::getCols() const
{
	return cols;
}

bool Matrix::isEmpty() const
{
	return rows == 0 || cols == 0;
}

void Matrix::checkIndex(unsigned int row, unsigned int col) const
{
	if (row >= rows || col >= cols) {
		throw IndexOutOfRangeException(row, col, rows, cols);
	}
}

void Matrix::checkSameSize(const Matrix& other, const string& operation) const
{
	if (rows != other.rows || cols != other.cols) {
		throw DimensionMismatchException(operation, rows, cols, other.rows,
										 other.cols);
	}
}

double& Matrix::operator()(unsigned int row, unsigned int col)
{
	checkIndex(row, col);
	return values[row][col];
}

double Matrix::operator()(unsigned int row, unsigned int col) const
{
	checkIndex(row, col);
	return values[row][col];
}

Matrix& Matrix::operator+=(const Matrix& other)
{
	checkSameSize(other, "sum");
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] += other.values[0][i];
	}
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& other)
{
	checkSameSize(other, "difference");
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] -= other.values[0][i];
	}
	return *this;
}

Matrix& Matrix::operator*=(const Matrix& other)
{
	if (cols != other.rows) {
		throw DimensionMismatchException("product", rows, cols, other.rows,
										 other.cols);
	}
	double** res = allocate(rows, other.cols);
	for (unsigned int i = 0; i < rows; i++) {
		for (unsigned int j = 0; j < other.cols; j++) {
			double sum = 0.0;
			for (unsigned int k = 0; k < cols; k++) {
				sum += values[i][k] * other.values[k][j];
			}
			res[i][j] = sum;
		}
	}
	unsigned int newCols = other.cols;
	deallocate(values);
	values = res;
	cols = newCols;
	return *this;
}

Matrix& Matrix::operator*=(double scalar)
{
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] *= scalar;
	}
	return *this;
}

bool Matrix::operator==(const Matrix& other) const
{
	if (rows != other.rows || cols != other.cols) {
		return false;
	}
	for (unsigned int i = 0; i < rows * cols; i++) {
		if (values[0][i] != other.values[0][i]) {
			return false;
		}
	}
	return true;
}

bool Matrix::operator!=(const Matrix& other) const
{
	return !(*this == other);
}

ostream& operator<<(ostream& os, const Matrix& m)
{
	if (m.isEmpty()) {
		return os << "[ empty ]" << endl;
	}
	for (unsigned int i = 0; i < m.rows; i++) {
		os << "[";
		for (unsigned int j = 0; j < m.cols; j++) {
			os << " " << setw(8) << m.values[i][j];
		}
		os << " ]" << endl;
	}
	return os;
}

istream& operator>>(istream& is, Matrix& m)
{
	int rows, cols;
	if (!(is >> rows >> cols)) {
		throw InvalidFormatException("cannot read the dimensions");
	}
	if (rows <= 0 || cols <= 0) {
		throw InvalidFormatException("dimensions must be positive, got " +
									 to_string(rows) + "x" + to_string(cols));
	}

	Matrix tmp(rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (!(is >> tmp.values[i][j])) {
				throw InvalidFormatException(
					"expected " + to_string(rows * cols) +
					" numeric values, could read only " +
					to_string(i * cols + j));
			}
		}
	}
	m = tmp;
	return is;
}

Matrix operator+(const Matrix& m1, const Matrix& m2)
{
	Matrix res = m1;
	return res += m2;
}

Matrix operator-(const Matrix& m1, const Matrix& m2)
{
	Matrix res = m1;
	return res -= m2;
}

Matrix operator*(const Matrix& m1, const Matrix& m2)
{
	Matrix res = m1;
	return res *= m2;
}

Matrix operator*(const Matrix& m, double scalar)
{
	Matrix res = m;
	return res *= scalar;
}

Matrix operator*(double scalar, const Matrix& m)
{
	return m * scalar;
}
