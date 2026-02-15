
add_executable(UITest)

file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

target_sources(UITest PRIVATE "${SRC}")

# target_include_directories(UITest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include/")

target_link_libraries(UITest PRIVATE
    Meka
)