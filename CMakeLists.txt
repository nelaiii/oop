cmake_minimum_required(VERSION 3.20)
project(oop)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(student_task student.cpp)
add_executable(ball_task Ball.cpp)

# Три версии, которые выполнялись и защищались последовательно.
add_executable(vkr_version_1 vkr/vkr1.cpp)
add_executable(vkr_version_2 vkr/vkr2.cpp)
add_executable(vkr_version_3 vkr/vkr3.cpp)

# Финансовая модель с производственным заказом и рисками.
add_executable(expanded_model vkr/expanded_model.cpp)

# Более сложные алгоритмические задачи.
add_executable(lfu_cache algorithms/lfu_cache.cpp)
add_executable(in_memory_file_system algorithms/in_memory_file_system.cpp)
