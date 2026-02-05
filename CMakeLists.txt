cmake_minimum_required(VERSION 3.10)
project(LookbackProject)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

# ===========================
# Bibliothèque principale
# ===========================
add_library(lookback_lib
    src/blackscholes.cpp
    src/montecarlo.cpp
    src/lookback.cpp
    src/greeks.cpp
)

# ===========================
# Programme principal (main)
# ===========================
add_executable(main_exec
    src/main.cpp
)

target_link_libraries(main_exec PRIVATE lookback_lib)

# ===========================
# Programme de test
# ===========================
add_executable(test_basic
    tests/test_basic.cpp
)

target_link_libraries(test_basic PRIVATE lookback_lib)

# ===========================
# DLL pour Excel/VBA
# ===========================
add_library(lookback_dll SHARED
    src/api.cpp
)

target_link_libraries(lookback_dll PRIVATE lookback_lib)

target_include_directories(lookback_dll PRIVATE include)
