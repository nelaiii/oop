cmake_minimum_required(VERSION 3.20)
project(oop)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(student_task student.cpp)
add_executable(ball_task Ball.cpp)

# Три контрольные точки
add_executable(vkr_version_1 vkr/vkr1.cpp)
add_executable(vkr_version_2 vkr/vkr2.cpp)
add_executable(vkr_version_3 vkr/vkr3.cpp)

# Расширенная модель
add_executable(expanded_model vkr/expanded_model.cpp)

# Задачи для творческого рейтинга
add_executable(grid_path algorithms/grid_path.cpp)
add_executable(course_schedule algorithms/course_schedule.cpp)
add_executable(bus_routes algorithms/bus_routes.cpp)
