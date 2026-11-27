cmake_minimum_required(VERSION 3.16)
project(nexora LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# ---- Aplicacion NEXORA (Modelo + Vista + Controlador) ----
add_executable(nexora
    src/main.cpp
    src/VistaPOS.cpp
    include/VistaPOS.h
    include/ControladorPOS.h
    include/Inventario.h
    include/producto.h
    include/producto_unitario.h
    include/producto_perecible.h
    include/ProductoFactory.h
)
target_include_directories(nexora PRIVATE include)
target_link_libraries(nexora PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# ---- Pruebas del Modelo (no usan Qt ni ventanas) ----
enable_testing()
add_executable(test_modelo tests/test_modelo.cpp)
target_include_directories(test_modelo PRIVATE include)
add_test(NAME modelo COMMAND test_modelo)
