#--------------------------------------------------------------------------------
cmake_minimum_required(VERSION 4.1.0)
project(Game)

#--------------------------------------------------------------------------------#
#                                BUILD EXCECUTABLE                               #
#--------------------------------------------------------------------------------#

# Get all the required files and add to excecutable
file(GLOB SRC CONFIGURE_DEPENDS "src/*.cpp" "src/*.c")
add_executable(Game ${SRC})

# Target include directories
target_include_directories(Game PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_SOURCE_DIR}/extern/glfw/include"
    "${CMAKE_SOURCE_DIR}/extern/glm/glm"
    "${CMAKE_SOURCE_DIR}/"
)