#ifndef MATRIX_H
#define MATRIX_H

#include "MatrixExceptions.h"

#include <istream>
#include <ostream>
#include <string>

class Matrix {
  public:
	Matrix();
	Matrix(unsigned int rows, unsigned int cols, double value = 0.0);
	Matrix(const Matrix& other);
	~Matrix();

	Matrix& operator=(const Matrix& other);

	static Matrix identity(unsigned int size);
	static Matrix fromFile(const std::string& path);

	unsigned int getRows() const;
	unsigned int getCols() const;
	bool isEmpty() const;

	double& operator()(unsigned int row, unsigned int col);
	double operator()(unsigned int row, unsigned int col) const;

	Matrix& operator+=(const Matrix& other);
	Matrix& operator-=(const Matrix& other);
	Matrix& operator*=(const Matrix& other);
	Matrix& operator*=(double scalar);

	bool operator==(const Matrix& other) const;
	bool operator!=(const Matrix& other) const;

	friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
	friend std::istream& operator>>(std::istream& is, Matrix& m);

  private:
	static double** allocate(unsigned int rows, unsigned int cols);
	static void deallocate(double** values);

	void checkIndex(unsigned int row, unsigned int col) const;
	void checkSameSize(const Matrix& other, const std::string& operation) const;

	double** values;
	unsigned int rows;
	unsigned int cols;
};

Matrix operator+(const Matrix& m1, const Matrix& m2);
Matrix operator-(const Matrix& m1, const Matrix& m2);
Matrix operator*(const Matrix& m1, const Matrix& m2);
Matrix operator*(const Matrix& m, double scalar);
Matrix operator*(double scalar, const Matrix& m);

#endif
