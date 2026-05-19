cmake_minimum_required(VERSION 3.10)
project(cube LANGUAGES CXX)

# Стандарт C++17 (рекомендуется для SFML)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Путь к установленным библиотекам
set(CMAKE_PREFIX_PATH "C:/libs/SFML-install" "C:/libs/eigen-install")

# Используем статические библиотеки SFML
set(SFML_STATIC_LIBRARIES ON)

# Поиск Eigen (header-only библиотека)
find_package(Eigen3 REQUIRED NO_MODULE)

# Поиск SFML (компилируемая библиотека)
# SFML 3.x использует компоненты с заглавными буквами
find_package(SFML REQUIRED COMPONENTS Graphics Window System)

# Создание исполняемого файла
add_executable(cube main.cpp)

# Подключение заголовков и линковка библиотек
# Eigen3::Eigen — импортированная цель (header-only)
# SFML 3.x использует цели с префиксом SFML::
target_link_libraries(cube PRIVATE
    Eigen3::Eigen
    SFML::Graphics
    SFML::Window
    SFML::System
)
