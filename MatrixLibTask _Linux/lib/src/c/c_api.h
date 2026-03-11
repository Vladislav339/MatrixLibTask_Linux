#pragma once

// Подключаем правильный заголовок экспорта
#ifdef MATH_STATIC_DEFINE
#  include "export_static.h"
#else
#  include "export_shared.h"
#endif

// Определяем тип real в зависимости от точности
#ifdef MATH_DOUBLE_PREC_DEFINE
typedef double real;
#else
typedef float real;
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Matrix Matrix;

// Все функции: макрос ПЕРЕД типом
MATRIXLIB_EXPORT Matrix* math_createMatrix(int rows, int cols);
MATRIXLIB_EXPORT void    math_deleteMatrix(Matrix* M);
MATRIXLIB_EXPORT real    math_get(const Matrix* M, int row, int col);
MATRIXLIB_EXPORT void    math_set(Matrix* M, int row, int col, real val);
MATRIXLIB_EXPORT Matrix* math_add(const Matrix* A, const Matrix* B);
MATRIXLIB_EXPORT Matrix* math_subtract(const Matrix* A, const Matrix* B);
MATRIXLIB_EXPORT Matrix* math_dot(const Matrix* A, const Matrix* B);
MATRIXLIB_EXPORT void    math_print(const Matrix* M);

#ifdef __cplusplus
}
#endif