cmake_minimum_required(VERSION 3.15...4.1)
project(MekaEngine C CXX)

# Global Standard Settings
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add Engine and Editor Subdirectories
add_subdirectory(Meka)
add_subdirectory(Editor)
add_subdirectory(Tests)