cmake_minimum_required(VERSION 4.0)
project(CoursesSelectionSystem C)

set(CMAKE_C_STANDARD 11)

add_executable(CoursesSelectionSystem main.c
        lib/cmd.c
        lib/cmd.h
        lib/log.c
        lib/log.h
        lib/based.c
        lib/based.h
        lib/files.c
        lib/files.h
        lib/menus.c
        lib/menus.h
        pages/login.c
        pages/login.h
        pages/admin.c
        pages/admin.h
        pages/student.c
        pages/student.h
)

target_include_directories(CoursesSelectionSystem PRIVATE lib)

set_target_properties(CoursesSelectionSystem PROPERTIES
        OUTPUT_NAME "选课终端"
        VERSION 1.0.0
)

set_property(TARGET CoursesSelectionSystem PROPERTY RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})