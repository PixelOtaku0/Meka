# Create the 'ImGui' static library
add_library(ImGui STATIC)

# Get all the source files
file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)
target_sources(ImGui PRIVATE "${SRC}")

# Get all the include files
target_include_directories(ImGui PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/"
)