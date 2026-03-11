cmake_minimum_required(VERSION 3.10)
project(MatrixUserExe)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Путь к папке с файлами библиотеки
set(MATRIX_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/libs/matrixlib)

# Импортированная библиотека
add_library(matrixlib SHARED IMPORTED)

if(WIN32)
    # Для Windows
    set_target_properties(matrixlib PROPERTIES
        IMPORTED_IMPLIB ${MATRIX_LIB_DIR}/shared-matrixlib.lib
        IMPORTED_LOCATION ${MATRIX_LIB_DIR}/shared-matrixlib.dll
    )
elseif(UNIX)
    # Для Linux 
    set_target_properties(matrixlib PROPERTIES
        IMPORTED_LOCATION ${MATRIX_LIB_DIR}/libshared-matrixlib.so
    )
endif()

# Исполняемый файл
add_executable(matrix_user_exe main.cpp)
target_link_libraries(matrix_user_exe PRIVATE matrixlib)

# Копирование библиотеки в папку с исполняемым файлом (для удобства)
if(WIN32)
    add_custom_command(TARGET matrix_user_exe POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${MATRIX_LIB_DIR}/shared-matrixlib.dll
            $<TARGET_FILE_DIR:matrix_user_exe>
        COMMENT "Copying DLL"
    )
elseif(UNIX)
    add_custom_command(TARGET matrix_user_exe POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${MATRIX_LIB_DIR}/libshared-matrixlib.so
            $<TARGET_FILE_DIR:matrix_user_exe>
        COMMENT "Copying shared library"
    )
endif()
