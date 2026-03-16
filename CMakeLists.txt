#--------------------------------------------------------------------------------#
cmake_minimum_required(VERSION 3.15...4.1)
project(MekaEngine)

#--------------------------------------------------------------------------------#
#                                 GLOBAL SETTINGS                                #
#--------------------------------------------------------------------------------#

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")


#--------------------------------------------------------------------------------#
#                               ADD SUB-DIECTORIES                               #
#--------------------------------------------------------------------------------#

# External Libraries
add_subdirectory(extern/glfw)
add_subdirectory(extern/freetype2)
add_subdirectory(extern/reactphysics3d)
add_subdirectory(extern/assimp)

# Project Sub-directories
add_subdirectory(Meka)
add_subdirectory(Game)
add_subdirectory(Tests)