cmake_minimum_required(VERSION 3.20)
project(SuperMario64PC VERSION 0.1.0 LANGUAGES C)

if(NOT WIN32)
    message(FATAL_ERROR "This starter currently targets Windows only.")
endif()

add_executable(SuperMario64PC WIN32
    src/main.c
)

target_compile_features(SuperMario64PC PRIVATE c_std_11)
target_compile_definitions(SuperMario64PC PRIVATE
    WIN32_LEAN_AND_MEAN
    UNICODE
    _UNICODE
)
target_link_libraries(SuperMario64PC PRIVATE
    user32
    gdi32
    opengl32
)

if(MSVC)
    target_compile_options(SuperMario64PC PRIVATE /W4)
endif()
