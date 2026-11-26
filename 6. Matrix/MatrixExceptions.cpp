#include "MatrixExceptions.h"

using namespace std;

static string sizeToString(unsigned int rows, unsigned int cols)
{
	return to_string(rows) + "x" + to_string(cols);
}

MatrixException::MatrixException(const string& message) : message(message) {}

const char* MatrixException::what() const noexcept
{
	return message.c_str();
}

InvalidDimensionsException::InvalidDimensionsException(unsigned int rows,
													   unsigned int cols)
	: MatrixException("invalid dimensions " + sizeToString(rows, cols) +
					  ", only the empty matrix 0x0 can have zero rows or "
					  "zero columns")
{
}

IndexOutOfRangeException::IndexOutOfRangeException(unsigned int row,
												   unsigned int col,
												   unsigned int rows,
												   unsigned int cols)
	: MatrixException("index (" + to_string(row) + ", " + to_string(col) +
					  ") out of range for a " + sizeToString(rows, cols) +
					  " matrix")
{
}

DimensionMismatchException::DimensionMismatchException(const string& operation,
													   unsigned int rows1,
													   unsigned int cols1,
													   unsigned int rows2,
													   unsigned int cols2)
	: MatrixException("cannot compute " + operation + " of a " +
					  sizeToString(rows1, cols1) + " matrix and a " +
					  sizeToString(rows2, cols2) + " matrix")
{
}

FileOpenException::FileOpenException(const string& path)
	: MatrixException("cannot open file \"" + path + "\"")
{
}

InvalidFormatException::InvalidFormatException(const string& details)
	: MatrixException("invalid matrix format: " + details)
{
}
