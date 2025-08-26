cmake_minimum_required(VERSION 3.10)
project(sendkeys)

# include_directories(".")

option(DEBUG OFF "Compile with DEBUG code.")


add_executable(sendkeys main.cpp
                  timer.cpp
                  timer.hpp
                  threadexecutionstate.cpp
                  threadexecutionstate.hpp
                  )

if (DEBUG)
    target_compile_definitions(sendkeys PRIVATE -DDEBUG)
else ()
    target_compile_definitions(sendkeys PRIVATE -DNDEBUG)
endif()

target_link_libraries(sendkeys user32)

