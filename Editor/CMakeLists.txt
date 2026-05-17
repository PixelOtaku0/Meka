
add_executable(Editor)

file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)
target_sources(Editor PRIVATE
    "${SRC}"
)
target_include_directories(Editor PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/tiny-gizmo/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"
    "${CMAKE_SOURCE_DIR}/"
)

# Make 'tiny-gizmo' static library
add_library(tiny_gizmo STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/tiny-gizmo/tiny-gizmo.cpp"
)
target_include_directories(tiny_gizmo PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/tiny-gizmo/"
)

target_link_libraries(Editor PRIVATE
    Meka
    tiny_gizmo
)