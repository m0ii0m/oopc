#ifndef MATRIX_EXCEPTIONS_H
#define MATRIX_EXCEPTIONS_H

#include <exception>
#include <string>

class MatrixException : public std::exception {
  public:
	explicit MatrixException(const std::string& message);
	const char* what() const noexcept override;

  private:
	std::string message;
};

class InvalidDimensionsException : public MatrixException {
  public:
	InvalidDimensionsException(unsigned int rows, unsigned int cols);
};

class IndexOutOfRangeException : public MatrixException {
  public:
	IndexOutOfRangeException(unsigned int row, unsigned int col,
							 unsigned int rows, unsigned int cols);
};

class DimensionMismatchException : public MatrixException {
  public:
	DimensionMismatchException(const std::string& operation, unsigned int rows1,
							   unsigned int cols1, unsigned int rows2,
							   unsigned int cols2);
};

class FileOpenException : public MatrixException {
  public:
	explicit FileOpenException(const std::string& path);
};

class InvalidFormatException : public MatrixException {
  public:
	explicit InvalidFormatException(const std::string& details);
};

#endif
