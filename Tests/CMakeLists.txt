
# create the 'ascii_art_gen.exe' executable
add_executable(ascii_art_gen)
target_compile_features(ascii_art_gen PUBLIC cxx_std_20)
set_target_properties(ascii_art_gen PROPERTIES
    CMAKE_CXX_STANDARD 20
    CMAKE_CXX_STANDARD_REQUIRED ON
)

# target the source files
target_sources(ascii_art_gen PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/ascii_art_gen.cpp" )

# target the include directories
target_include_directories(ascii_art_gen PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
    "${CMAKE_SOURCE_DIR}/"
)

# target the libraries to be linked
target_link_libraries(ascii_art_gen PRIVATE
    Meka
)


# create the 'ray_tracer.exe' executable
add_executable(ray_tracer)
target_compile_features(ray_tracer PUBLIC cxx_std_20)
set_target_properties(ray_tracer PROPERTIES
    CMAKE_CXX_STANDARD 20
    CMAKE_CXX_STANDARD_REQUIRED ON
)

# target the source files
target_sources(ray_tracer PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/ray_tracer.cpp" )

# target the include directories
target_include_directories(ray_tracer PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
    "${CMAKE_SOURCE_DIR}/"
)

# target the libraries to be linked
target_link_libraries(ray_tracer PRIVATE
    Meka
)
