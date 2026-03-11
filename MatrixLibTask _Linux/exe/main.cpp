// Подключаем стандартный заголовок для ввода-вывода
#include <iostream>

// Объявляем непрозрачный тип Matrix (структура, определённая в библиотеке).
// Это необходимо, чтобы компилятор знал, что такой тип существует, но не требовал его определения.
struct Matrix;

// Для Windows используем __declspec(dllimport) для импорта функций из DLL.
// Для других ОС можно оставить пустым, но в нашем случае целевая платформа – Windows.
#ifdef _WIN32
  #define IMPORT __declspec(dllimport)
#else
  #define IMPORT
#endif

// Объявляем функции, которые экспортируются библиотекой.
// Все они помечены макросом IMPORT, который раскроется в нужный атрибут.
// Обратите внимание: порядок объявлений должен точно соответствовать сигнатурам в библиотеке.
// Сигнатуры мы знаем из c_api.h (см. предыдущий шаг).
extern "C" {   // Блок extern "C" гарантирует, что имена функций не будут искажаться (как в C)
    IMPORT Matrix* math_createMatrix(int rows, int cols);
    IMPORT void    math_deleteMatrix(Matrix* M);
    IMPORT void    math_set(Matrix* M, int row, int col, double val);   // здесь real = double, т.к. мы собирали с двойной точностью
    IMPORT void    math_print(Matrix* M);
    // При желании можно добавить и другие функции: math_add, math_subtract, math_dot, math_get
    // Но для примера ограничимся основными.
}

int main() {
    // Создаём матрицу 3x3
    Matrix* m = math_createMatrix(3, 3);
    if (!m) {
        std::cerr << "Ошибка: не удалось создать матрицу" << std::endl;
        return 1;
    }

    // Заполняем диагональные элементы
    math_set(m, 0, 0, 1.0);
    math_set(m, 1, 1, 1.0);
    math_set(m, 2, 2, 1.0);   // сделаем единичную матрицу

    // Выводим матрицу на экран
    std::cout << "New Matrix:" << std::endl;
    math_print(m);

    // Удаляем матрицу, освобождаем память
    math_deleteMatrix(m);

    return 0;
}