#ifndef MATRIX_H
#define MATRIX_H

#include "MatrixExceptions.h"

#include <istream>
#include <ostream>
#include <string>

class Matrix {
  public:
	class ElementRef {
	  public:
		operator double() const;
		ElementRef& operator=(double value);
		ElementRef& operator=(const ElementRef& other);
		ElementRef& operator+=(double value);
		ElementRef& operator-=(double value);
		ElementRef& operator*=(double value);

	  private:
		friend class Matrix;
		ElementRef(Matrix& m, unsigned int row, unsigned int col);

		Matrix& matrix;
		unsigned int row;
		unsigned int col;
	};

	Matrix();
	Matrix(unsigned int rows, unsigned int cols, double value = 0.0);
	Matrix(const Matrix& other);
	~Matrix();

	Matrix& operator=(const Matrix& other);

	static Matrix identity(unsigned int size);
	static Matrix fromFile(const std::string& path);

	unsigned int getRows() const;
	unsigned int getCols() const;
	unsigned int getRefCount() const;
	bool isEmpty() const;

	ElementRef operator()(unsigned int row, unsigned int col);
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
	struct MatrixData {
		MatrixData(unsigned int rows, unsigned int cols);
		MatrixData(const MatrixData& other);
		~MatrixData();

		MatrixData& operator=(const MatrixData& other) = delete;

		double** values;
		unsigned int rows;
		unsigned int cols;
		unsigned int refCount;
	};

	void checkIndex(unsigned int row, unsigned int col) const;
	void checkSameSize(const Matrix& other, const std::string& operation) const;
	double read(unsigned int row, unsigned int col) const;
	void write(unsigned int row, unsigned int col, double value);
	void detach();
	void release();

	MatrixData* data;
};

Matrix operator+(const Matrix& m1, const Matrix& m2);
Matrix operator-(const Matrix& m1, const Matrix& m2);
Matrix operator*(const Matrix& m1, const Matrix& m2);
Matrix operator*(const Matrix& m, double scalar);
Matrix operator*(double scalar, const Matrix& m);

#endif
