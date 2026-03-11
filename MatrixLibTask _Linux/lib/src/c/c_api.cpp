#include "c_api.h"
#include "src/matrix.h"   // используем кавычки (путь уже в include)

struct Matrix : public math::Matrix
{
public:
    Matrix(const math::Matrix& M) : math::Matrix(M) {}
};

// Макрос перед типом во всех определениях
MATRIXLIB_EXPORT Matrix* math_createMatrix(int rows, int cols)
{
    return new Matrix(math::Matrix(rows, cols));
}

MATRIXLIB_EXPORT void math_deleteMatrix(Matrix* M)
{
    delete M;
}

MATRIXLIB_EXPORT real math_get(const Matrix* M, int row, int col)   // имя исправлено
{
    return (*M)(row, col);
}

MATRIXLIB_EXPORT void math_set(Matrix* M, int row, int col, real val)
{
    (*M)(row, col) = val;
}

MATRIXLIB_EXPORT Matrix* math_add(const Matrix* A, const Matrix* B)
{
    return new Matrix(*A + *B);
}

MATRIXLIB_EXPORT Matrix* math_subtract(const Matrix* A, const Matrix* B)
{
    return new Matrix(*A - *B);
}

MATRIXLIB_EXPORT Matrix* math_dot(const Matrix* A, const Matrix* B)
{
    return new Matrix(*A * *B);
}

MATRIXLIB_EXPORT void math_print(const Matrix* M)
{
    M->print();
}