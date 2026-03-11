#include "matrix.h"
#include <iostream>
#include <stdexcept>
#include <cmath> // для floor

using namespace math;

// Неконстантный оператор доступа (позволяет изменять элемент)
Matrix::real& Matrix::operator()(int row, int col)
{
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return mvec_[cols_ * row + col];
}

// Константный оператор доступа (только чтение)
const Matrix::real& Matrix::operator()(int row, int col) const
{
    if (row >= rows_ || col >= cols_) {
        throw std::out_of_range("Matrix index out of range");
    }
    return mvec_[cols_ * row + col];
}

void Matrix::print() const
{
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            std::cout << (*this)(i, j) << " ";
        }
        std::cout << std::endl;
    }
}

// Оператор сложения
Matrix math::operator+(const Matrix& A, const Matrix& B)
{
    if (A.rows_ != B.rows_ || A.cols_ != B.cols_) {
        std::cerr << "Matrix: Matrices can't be added!" << std::endl;
        return Matrix();
    }
    Matrix result(A.rows_, A.cols_);
    for (int i = 0; i < A.rows_; ++i) {
        for (int j = 0; j < A.cols_; ++j) {
            result(i, j) = A(i, j) + B(i, j);
        }
    }
    return result;
}

// Оператор вычитания
Matrix math::operator-(const Matrix& A, const Matrix& B)
{
    if (A.rows_ != B.rows_ || A.cols_ != B.cols_) {
        std::cerr << "Matrix: Matrices can't be subtracted!" << std::endl;
        return Matrix();
    }
    Matrix result(A.rows_, A.cols_);
    for (int i = 0; i < A.rows_; ++i) {
        for (int j = 0; j < A.cols_; ++j) {
            result(i, j) = A(i, j) - B(i, j);
        }
    }
    return result;
}

// Оператор умножения матриц
Matrix math::operator*(const Matrix& A, const Matrix& B)
{
    if (A.cols_ != B.rows_) {
        std::cerr << "Matrix: Matrices can't be multiplied!" << std::endl;
        return Matrix();
    }
    Matrix M(A.rows_, B.cols_);
    // Обнуляем результат (конструктор уже заполнил нулями, но на всякий случай)
    for (int pos = 0; pos < M.mvec_.size(); ++pos) {
        M.mvec_[pos] = 0;
    }
    for (int i = 0; i < A.rows_; ++i) {
        for (int k = 0; k < A.cols_; ++k) {
            for (int j = 0; j < B.cols_; ++j) {
                M(i, j) += A(i, k) * B(k, j);
            }
        }
    }
    return M;
}