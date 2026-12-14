cmake_minimum_required(VERSION 3.20)
project(oop)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Каждая учебная версия содержит собственную функцию main(),
# поэтому собирается в отдельную программу.
add_executable(student_task student.cpp)
add_executable(ball_task Ball.cpp)

add_executable(vkr_version_1 vkr/vkr1.cpp)
add_executable(vkr_version_2 vkr/vkr2.cpp)
add_executable(vkr_version_3 vkr/vkr3.cpp)

# Расширенная модель предприятия.
add_executable(expanded_model vkr/expanded_model.cpp)

# Дополнительные алгоритмические задачи.
add_executable(lru_cache algorithms/lru_cache.cpp)
add_executable(twitter_design algorithms/twitter.cpp)
