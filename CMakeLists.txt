cmake_minimum_required(VERSION 3.20)
project(oop)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(student_task student.cpp)
add_executable(ball_task Ball.cpp)

# три контрольные точки
add_executable(vkr_version_1 vkr/vkr1.cpp)
add_executable(vkr_version_2 vkr/vkr2.cpp)
add_executable(vkr_version_3 vkr/vkr3.cpp)

# расширенная модель предметной области
add_executable(expanded_model vkr/expanded_model.cpp)

# задачи для творческого рейтинга
add_executable(grid_path algorithms/grid_path.cpp)
add_executable(bus_routes algorithms/bus_routes.cpp)
add_executable(task_manager algorithms/task_manager.cpp)
add_executable(liquidity_optimizer algorithms/liquidity_optimizer.cpp)

 
# Автоматические тесты алгоритмических задач
enable_testing()

add_executable(grid_path_tests algorithms/grid_path_tests.cpp)
add_test(NAME grid_path_tests COMMAND grid_path_tests)

add_executable(task_manager_tests algorithms/task_manager_tests.cpp)
add_test(NAME task_manager_tests COMMAND task_manager_tests)

add_executable(bus_routes_tests algorithms/bus_routes_tests.cpp)
add_test(NAME bus_routes_tests COMMAND bus_routes_tests)

add_executable(liquidity_optimizer_tests algorithms/liquidity_optimizer_tests.cpp)
add_test(NAME liquidity_optimizer_tests COMMAND liquidity_optimizer_tests)
