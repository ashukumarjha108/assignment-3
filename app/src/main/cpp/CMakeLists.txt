cmake_minimum_required(VERSION 3.10.2)

project(matrix_calculator)

add_library( # Sets the name of the library.
        matrix_calculator

        # Sets the library as a shared library.
        SHARED

        # Provides a relative path to your source file(s).
        matrix_calculator.cpp )

# Include the NDK libraries if needed
find_library( # Sets the name of the path variable.
        log-lib

        # Specifies the name of the NDK library.
        log )

# Links your native library against the log library
target_link_libraries( # Specifies the target library.
        matrix_calculator

        # Links the target library to the log library
        ${log-lib} )
