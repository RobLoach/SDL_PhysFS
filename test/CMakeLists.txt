# The SDL3 fetch in cmake/FindSDL3.cmake uses OVERRIDE_FIND_PACKAGE, which
# needs CMake 3.24. The library itself only needs the root's minimum.
if (CMAKE_VERSION VERSION_LESS 3.24)
    message(FATAL_ERROR "Building the SDL_PhysFS tests requires CMake 3.24 or newer (found ${CMAKE_VERSION}). Configure with -DBUILD_TESTING=OFF to skip them.")
endif()

# CMAKE Modules
set(CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# The header is compiled as C++ as well, to make sure it stays valid C++.
enable_language(CXX)

# Dependencies
find_package(SDL3 REQUIRED)
find_package(PhysFS REQUIRED)

# Warnings applied to every test target. -Wstrict-prototypes is C only, and
# catches unprototyped declarations like `bool SDL_PhysFS_Quit();`.
set(SDL_PhysFS_TestWarnings
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wconversion;-Wsign-conversion>
    $<$<C_COMPILER_ID:MSVC>:/W4>
    $<$<AND:$<NOT:$<C_COMPILER_ID:MSVC>>,$<COMPILE_LANGUAGE:C>>:-Wstrict-prototypes>
)

# SDL_physfs_test
add_executable(SDL_PhysFS_Test
    SDL_PhysFS_Test.c
)

# Compile checks: each one builds the header a different way, and makes a few
# calls so that the linker has to resolve them.
add_executable(SDL_PhysFS_Test_MultiTU
    compile/implementation.c
    compile/header_only.c
)

add_executable(SDL_PhysFS_Test_CXX
    compile/implementation.cpp
    compile/header_only.cpp
)

add_executable(SDL_PhysFS_Test_Static
    compile/static.c
)

# Strict ISO C99, so the header does not lean on compiler extensions.
add_executable(SDL_PhysFS_Test_C99
    compile/implementation.c
    compile/header_only.c
)
set_target_properties(SDL_PhysFS_Test_C99 PROPERTIES
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
)
target_compile_options(SDL_PhysFS_Test_C99 PRIVATE
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-pedantic-errors>
)

# In SDL_PHYSFS_STATIC mode the whole API is internal to the one translation
# unit, so anything this check does not call is legitimately unused.
target_compile_options(SDL_PhysFS_Test_Static PRIVATE
    $<$<NOT:$<C_COMPILER_ID:MSVC>>:-Wno-unused-function>
)

foreach(target
    SDL_PhysFS_Test
    SDL_PhysFS_Test_MultiTU
    SDL_PhysFS_Test_CXX
    SDL_PhysFS_Test_Static
    SDL_PhysFS_Test_C99
)
    target_compile_options(${target} PRIVATE ${SDL_PhysFS_TestWarnings})
    target_link_libraries(${target} PRIVATE
        SDL3::SDL3-static
        physfs-static
        SDL_PhysFS::SDL_PhysFS
    )
    add_test(NAME ${target} COMMAND ${target})
endforeach()

# SDL_PhysFS_Test writes into a fresh "write" directory under its working
# directory, the build tree, rather than the real user pref path.
set(SDL_PhysFS_TestWriteDir "${CMAKE_CURRENT_BINARY_DIR}/write")
add_test(NAME SDL_PhysFS_Test_Clean
    COMMAND ${CMAKE_COMMAND} -E remove_directory "${SDL_PhysFS_TestWriteDir}"
)
set_tests_properties(SDL_PhysFS_Test_Clean PROPERTIES FIXTURES_SETUP SDL_PhysFS_WriteDir)
set_tests_properties(SDL_PhysFS_Test PROPERTIES
    FIXTURES_REQUIRED SDL_PhysFS_WriteDir
)

# Resources
file(GLOB resources resources/*)
set(test_resources)
list(APPEND test_resources ${resources})
file(COPY ${test_resources} DESTINATION "resources/")
