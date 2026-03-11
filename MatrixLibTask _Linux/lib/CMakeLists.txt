# Минимальная версия CMake
cmake_minimum_required(VERSION 3.10)

# Название проекта 
project(MatrixLib)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Тип сборки (Debug или Release)
set(CMAKE_BUILD_TYPE Debug)

# Опция для двойной точности (включена, как в исходном проекте)
set(MATH_USE_DOUBLE_PRECISION ON)

# Список исходных файлов (пути относительно этой папки)
set(target_sources
    src/Matrix.cpp
    src/matrix.h
    src/export.h
    src/c/c_api.h
    src/c/c_api.cpp
)

# Подключаем модуль для генерации export-заголовков
include(GenerateExportHeader)

# Создаём динамическую библиотеку
add_library(shared-matrixlib SHARED ${target_sources})

# Добавляем директории для поиска заголовочных файлов
target_include_directories(shared-matrixlib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
)

# Определяем макросы
target_compile_definitions(shared-matrixlib PUBLIC
    "$<$<BOOL:${MATH_USE_DOUBLE_PRECISION}>:MATH_DOUBLE_PREC_DEFINE>"
)

# Генерируем заголовок экспорта export_shared.h (он появится в папке сборки)
generate_export_header(shared-matrixlib
    EXPORT_FILE_NAME "${CMAKE_CURRENT_BINARY_DIR}/export_shared.h"
    BASE_NAME matrixlib
)

