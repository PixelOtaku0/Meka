#--------------------------------------------------------------------------------#
cmake_minimum_required(VERSION 4.1.0)
project(mineKraft)

#--------------------------------------------------------------------------------#
#                                 GLOBAL SETTINGS                                #
#--------------------------------------------------------------------------------#

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")

#--------------------------------------------------------------------------------#
#                             ADD EXTERNAL LIBRARIES                             #
#--------------------------------------------------------------------------------#

# GLFW
add_subdirectory("extern/glfw")

# GLM
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "extern/glm")

#--------------------------------------------------------------------------------#
#                                CREATE EXECUTABLE                               #
#--------------------------------------------------------------------------------#

# add source files
file(GLOB SRC_FILES CONFIGURE_DEPENDS "src/*.cpp" "src/Game/*.cpp" "src/*.c")
add_executable(mineKraft ${SRC_FILES})

# target include directories.
target_include_directories(mineKraft PRIVATE
    "${CMAKE_SOURCE_DIR}/"
    "${CMAKE_SOURCE_DIR}/extern/"
    "${CMAKE_SOURCE_DIR}/include/"
)

# link the external libraries.
target_link_libraries(mineKraft PRIVATE
    glfw
    glm
)