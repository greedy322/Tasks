cmake_minimum_required(VERSION 3.10)
project(Tasks CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(task1_kommivoyazhora)
add_subdirectory(task1_prostoy_klass)
add_subdirectory(task2_bm_poisk)
add_subdirectory(task2_dynamic_array)
add_subdirectory(task2_dynamic_array_template)
add_subdirectory(task3_shell_sort)
add_subdirectory(task3_bolev_vector)
add_subdirectory(task4_heap_sort)
add_subdirectory(task5_quick_sort)
add_subdirectory(task6_bitwise_sort)

