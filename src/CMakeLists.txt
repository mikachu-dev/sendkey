cmake_minimum_required(VERSION 3.10)
project(ki)

# include_directories(".")


add_executable(ki main.cpp
                  timer.cpp
                  timer.hpp
                  threadexecutionstate.cpp
                  threadexecutionstate.hpp
                  )

#target_compile_definitions(ki PRIVATE -D_)


target_link_libraries(ki user32
                         )

