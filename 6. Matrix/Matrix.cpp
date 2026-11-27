#include "Matrix.h"

#include <fstream>
#include <iomanip>

using namespace std;

Matrix::MatrixData::MatrixData(unsigned int rows, unsigned int cols)
	: values(nullptr), rows(rows), cols(cols), refCount(1)
{
	if (rows == 0 || cols == 0) {
		return;
	}
	values = new double*[rows];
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
}

Matrix::MatrixData::MatrixData(const MatrixData& other)
	: MatrixData(other.rows, other.cols)
{
	for (unsigned int i = 0; i < rows * cols; i++) {
		values[0][i] = other.values[0][i];
	}
}

Matrix::MatrixData::~MatrixData()
{
	if (values != nullptr) {
		delete[] values[0];
		delete[] values;
	}
}

Matrix::ElementRef::ElementRef(Matrix& m, unsigned int row, unsigned int col)
	: matrix(m), row(row), col(col)
{
}

Matrix::ElementRef::operator double() const
{
	return matrix.read(row, col);
}

Matrix::ElementRef& Matrix::ElementRef::operator=(double value)
{
	matrix.write(row, col, value);
	return *this;
}

Matrix::ElementRef& Matrix::ElementRef::operator=(const ElementRef& other)
{
	return *this = static_cast<double>(other);
}

Matrix::ElementRef& Matrix::ElementRef::operator+=(double value)
{
	return *this = matrix.read(row, col) + value;
}

Matrix::ElementRef& Matrix::ElementRef::operator-=(double value)
{
	return *this = matrix.read(row, col) - value;
}

Matrix::ElementRef& Matrix::ElementRef::operator*=(double value)
{
	return *this = matrix.read(row, col) * value;
}

Matrix::Matrix() : data(new MatrixData(0, 0)) {}

Matrix::Matrix(unsigned int rows, unsigned int cols, double value)
	: data(nullptr)
{
	if ((rows == 0) != (cols == 0)) {
		throw InvalidDimensionsException(rows, cols);
	}
	data = new MatrixData(rows, cols);
	for (unsigned int i = 0; i < rows * cols; i++) {
		data->values[0][i] = value;
	}
}

Matrix::Matrix(const Matrix& other) : data(other.data)
{
	data->refCount++;
}

Matrix::~Matrix()
{
	release();
}

Matrix& Matrix::operator=(const Matrix& other)
{
	MatrixData* newData = other.data;
	newData->refCount++;
	release();
	data = newData;
	return *this;
}

Matrix Matrix::identity(unsigned int size)
{
	Matrix m(size, size);
	for (unsigned int i = 0; i < size; i++) {
		m.data->values[i][i] = 1.0;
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

void Matrix::release()
{
	data->refCount--;
	if (data->refCount == 0) {
		delete data;
	}
	data = nullptr;
}

void Matrix::detach()
{
	if (data->refCount == 1) {
		return;
	}
	MatrixData* copy = new MatrixData(*data);
	data->refCount--;
	data = copy;
}

unsigned int Matrix::getRows() const
{
	return data->rows;
}

unsigned int Matrix::getCols() const
{
	return data->cols;
}

unsigned int Matrix::getRefCount() const
{
	return data->refCount;
}

bool Matrix::isEmpty() const
{
	return data->rows == 0 || data->cols == 0;
}

void Matrix::checkIndex(unsigned int row, unsigned int col) const
{
	if (row >= data->rows || col >= data->cols) {
		throw IndexOutOfRangeException(row, col, data->rows, data->cols);
	}
}

void Matrix::checkSameSize(const Matrix& other, const string& operation) const
{
	if (data->rows != other.data->rows || data->cols != other.data->cols) {
		throw DimensionMismatchException(operation, data->rows, data->cols,
										 other.data->rows, other.data->cols);
	}
}

double Matrix::read(unsigned int row, unsigned int col) const
{
	checkIndex(row, col);
	return data->values[row][col];
}

void Matrix::write(unsigned int row, unsigned int col, double value)
{
	checkIndex(row, col);
	detach();
	data->values[row][col] = value;
}

Matrix::ElementRef Matrix::operator()(unsigned int row, unsigned int col)
{
	checkIndex(row, col);
	return ElementRef(*this, row, col);
}

double Matrix::operator()(unsigned int row, unsigned int col) const
{
	return read(row, col);
}

Matrix& Matrix::operator+=(const Matrix& other)
{
	checkSameSize(other, "sum");
	detach();
	for (unsigned int i = 0; i < data->rows * data->cols; i++) {
		data->values[0][i] += other.data->values[0][i];
	}
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& other)
{
	checkSameSize(other, "difference");
	detach();
	for (unsigned int i = 0; i < data->rows * data->cols; i++) {
		data->values[0][i] -= other.data->values[0][i];
	}
	return *this;
}

Matrix& Matrix::operator*=(const Matrix& other)
{
	if (data->cols != other.data->rows) {
		throw DimensionMismatchException("product", data->rows, data->cols,
										 other.data->rows, other.data->cols);
	}
	MatrixData* res = new MatrixData(data->rows, other.data->cols);
	for (unsigned int i = 0; i < res->rows; i++) {
		for (unsigned int j = 0; j < res->cols; j++) {
			double sum = 0.0;
			for (unsigned int k = 0; k < data->cols; k++) {
				sum += data->values[i][k] * other.data->values[k][j];
			}
			res->values[i][j] = sum;
		}
	}
	release();
	data = res;
	return *this;
}

Matrix& Matrix::operator*=(double scalar)
{
	detach();
	for (unsigned int i = 0; i < data->rows * data->cols; i++) {
		data->values[0][i] *= scalar;
	}
	return *this;
}

bool Matrix::operator==(const Matrix& other) const
{
	if (data == other.data) {
		return true;
	}
	if (data->rows != other.data->rows || data->cols != other.data->cols) {
		return false;
	}
	for (unsigned int i = 0; i < data->rows * data->cols; i++) {
		if (data->values[0][i] != other.data->values[0][i]) {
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
	for (unsigned int i = 0; i < m.data->rows; i++) {
		os << "[";
		for (unsigned int j = 0; j < m.data->cols; j++) {
			os << " " << setw(8) << m.data->values[i][j];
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
			if (!(is >> tmp.data->values[i][j])) {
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
