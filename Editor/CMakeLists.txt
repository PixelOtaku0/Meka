
# create the 'Editor.exe' executable
add_executable(Editor)
target_compile_features(Editor PUBLIC cxx_std_20)
set_target_properties(Editor PROPERTIES
    CMAKE_CXX_STANDARD 20
    CMAKE_CXX_STANDARD_REQUIRED ON
)

# target the source files
file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)
target_sources(Editor PRIVATE
    "${SRC}"
)

# target the include directories
target_include_directories(Editor PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/tiny-gizmo/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
    "${CMAKE_SOURCE_DIR}/"
)

# If the 'CMAKE_BUILD_TYPE' is equal to "Debug", compile and link with the debug stuff enabled.
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(Editor PRIVATE
        -ggdb
    )
    target_link_options(Editor PRIVATE
        -ggdb
        -fno-omit-frame-pointer
    )
endif()

# target the libraries to be linked
target_link_libraries(Editor PRIVATE
    Meka
)
