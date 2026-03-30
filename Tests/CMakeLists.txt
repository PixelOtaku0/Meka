
add_executable(Tests)

file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

target_sources(Tests PRIVATE "${SRC}")

target_include_directories(Tests PRIVATE
    "${CMAKE_SOURCE_DIR}/"
)

target_link_libraries(Tests PRIVATE
    Meka
)