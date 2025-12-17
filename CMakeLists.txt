cmake_minimum_required(VERSION 3.10)
project(PolynomialEvaluation CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Опции компиляции
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")

# Исходные файлы
set(SOURCES
    src/main.cpp
    src/polynomial.cpp
)

# Заголовочные файлы
set(HEADERS
    include/polynomial.h
)

# Создаем исполняемый файл
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Указываем директорию для заголовочных файлов
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

# Опционально: создаем target для запуска
add_custom_target(run
    COMMAND ${PROJECT_NAME}
    DEPENDS ${PROJECT_NAME}
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Запуск программы ${PROJECT_NAME}"
)

# Опционально: создаем target для очистки
add_custom_target(clean-all
    COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_BINARY_DIR}
    COMMENT "Очистка всех сгенерированных файлов"
)

# Опционально: создаем target для сборки и запуска
add_custom_target(build-and-run
    COMMAND ${CMAKE_COMMAND} --build ${CMAKE_BINARY_DIR} --target run
    DEPENDS ${PROJECT_NAME}
    COMMENT "Сборка и запуск программы"
)

# Информация о проекте
message(STATUS "=========================================")
message(STATUS "Проект: ${PROJECT_NAME}")
message(STATUS "Версия C++: ${CMAKE_CXX_STANDARD}")
message(STATUS "Компилятор: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "=========================================")