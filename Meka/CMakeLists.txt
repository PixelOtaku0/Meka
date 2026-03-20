
add_library(Meka STATIC)

file(GLOB SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

target_sources(Meka PRIVATE "${SRC}")

target_include_directories(Meka PUBLIC

    # project includes
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_SOURCE_DIR}/extern/"
    "${CMAKE_SOURCE_DIR}/"

    # external includes
    "${CMAKE_SOURCE_DIR}/extern/cgltf/"
    "${CMAKE_SOURCE_DIR}/extern/freetype2/include/"
    "${CMAKE_SOURCE_DIR}/extern/ReactPhysics3D/include/"
    "${CMAKE_SOURCE_DIR}/extern/assimp/include/"
)

# GLM
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE
    "${CMAKE_SOURCE_DIR}/extern/glm" glm
)

# GLAD
add_library(glad STATIC
    "${CMAKE_SOURCE_DIR}/extern/glad/src/glad.c"
)
target_include_directories(glad PUBLIC
    "${CMAKE_SOURCE_DIR}/extern/glad/include"
)

# Link external libraries.
target_link_libraries(Meka PUBLIC
    glad
    glfw
    freetype
    glm
    reactphysics3d
    assimp
)