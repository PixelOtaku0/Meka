
add_executable(Game)

file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

target_sources(Game PRIVATE "${SRC}")

target_include_directories(Game PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_SOURCE_DIR}/"
)

target_link_libraries(Game PRIVATE
    Meka
)