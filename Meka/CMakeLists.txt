#--------------------------------------------------------------------------------
cmake_minimum_required(VERSION 4.1.0)
project(Meka)

#--------------------------------------------------------------------------------#
#                             ADD EXTERNAL LIBRARIES                             #
#--------------------------------------------------------------------------------#

add_subdirectory("${CMAKE_SOURCE_DIR}/extern/glfw" glfw) # GLFW

add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${CMAKE_SOURCE_DIR}/extern/glm" glm)  # GLM

#--------------------------------------------------------------------------------#
#                              BUILD STATIC LIBRARY                              #
#--------------------------------------------------------------------------------#

# Make the static library 'Meka.lib'
file(GLOB SRC CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
add_library(Meka STATIC "${SRC}")

# Target include directories
target_include_directories(Meka PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_SOURCE_DIR}/extern/glfw/include"
    "${CMAKE_SOURCE_DIR}/extern/glm/glm"
)

# Link external libraries.
target_link_libraries(Meka PRIVATE
    glfw
    glm
)