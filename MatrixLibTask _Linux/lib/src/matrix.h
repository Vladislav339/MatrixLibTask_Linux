#pragma once
#include <vector>
#include <iostream>

namespace math
{
    class Matrix
    {
        typedef float real;
    private:
        int cols_;
        int rows_;
        std::vector<real> mvec_;
    public:
        Matrix() : cols_(0), rows_(0) {}
        Matrix(int rows, int cols) : cols_(cols), rows_(rows), mvec_(rows * cols) {}

        int getRows() const { return rows_; }
        int getCols() const { return cols_; }

        // Неконстантный оператор: возвращает ссылку (можно изменять элемент)
        real& operator()(int row, int col);

        // Константный оператор: возвращает константную ссылку (только чтение)
        const real& operator()(int row, int col) const;

        void print() const;

        // Дружественные операторы
        friend Matrix operator+(const Matrix& A, const Matrix& B);
        friend Matrix operator-(const Matrix& A, const Matrix& B);
        friend Matrix operator*(const Matrix& A, const Matrix& B);
    };
}