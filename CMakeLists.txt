cmake_minimum_required(VERSION 3.20)
project(truespan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(truespan_core
  src/TimeInterval.cpp
  src/Checklist.cpp
  src/WorkBlock.cpp
  src/Calendar.cpp
  src/EffectiveTime.cpp
)
target_include_directories(truespan_core PUBLIC include)
if(MSVC)
  target_compile_options(truespan_core PRIVATE /W4)
else()
  target_compile_options(truespan_core PRIVATE -Wall -Wextra -pedantic)
endif()

enable_testing()
add_executable(test_time_interval tests/test_time_interval.cpp)
target_link_libraries(test_time_interval PRIVATE truespan_core)
add_test(NAME time_interval COMMAND test_time_interval)

add_executable(test_checklist tests/test_checklist.cpp)
target_link_libraries(test_checklist PRIVATE truespan_core)
add_test(NAME checklist COMMAND test_checklist)

add_executable(test_work_block tests/test_work_block.cpp)
target_link_libraries(test_work_block PRIVATE truespan_core)
add_test(NAME work_block COMMAND test_work_block)

add_executable(test_calendar tests/test_calendar.cpp)
target_link_libraries(test_calendar PRIVATE truespan_core)
add_test(NAME calendar COMMAND test_calendar)

add_executable(test_effective_time tests/test_effective_time.cpp)
target_link_libraries(test_effective_time PRIVATE truespan_core)
add_test(NAME effective_time COMMAND test_effective_time)

add_executable(test_finish_block tests/test_finish_block.cpp)
target_link_libraries(test_finish_block PRIVATE truespan_core)
add_test(NAME finish_block COMMAND test_finish_block)

add_executable(test_calendar_time tests/test_calendar_time.cpp)
target_link_libraries(test_calendar_time PRIVATE truespan_core)
add_test(NAME calendar_time COMMAND test_calendar_time)
