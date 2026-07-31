
# Make the 'Meka' static library
add_library(Meka STATIC)

target_compile_definitions(Meka PUBLIC
    GLM_FORCE_RADIANS
    GLM_FORCE_CTOR_INIT
    GLM_ENABLE_EXPERIMENTAL
    YAML_CPP_STATIC_DEFINE
)

# If the 'CMAKE_BUILD_TYPE' is equal to "Debug", compile and link with the debug stuff enabled.
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(Meka PUBLIC __DEBUG__)
    target_compile_options(Meka PRIVATE -g )
    target_link_options(Meka PRIVATE -g )
else()
    target_compile_options(Meka PRIVATE -s )
    target_link_options(Meka PRIVATE -s )
endif()

# terget the source files
file(GLOB MekaSrc CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/*.cpp"
)
target_sources(Meka PRIVATE "${MekaSrc}")

target_include_directories(Meka PUBLIC

    # project includes
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/"
    "${CMAKE_CURRENT_SOURCE_DIR}/"

    # external includes
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/cgltf/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/freetype2/include/"
    # "${CMAKE_CURRENT_SOURCE_DIR}/extern/ReactPhysics3D/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/assimp/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/fontAwesome/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/yaml-cpp/include/yaml-cpp"
)
    
#=============== External libraries ================
set(ASSIMP_BUILD_TESTS OFF)

# Make 'GLM' static library
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/extern/glm" glm)

# Make 'GLAD' static library
add_library(glad STATIC "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/src/glad.c")
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/include")

# Make 'ImGui' static library
add_library(ImGui STATIC)
file(GLOB ImGuiSrc CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extern/ImGui/src/*.cpp")
target_sources(ImGui PRIVATE "${ImGuiSrc}")
target_include_directories(ImGui PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/ImGui/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glfw/include/"
)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/glfw")                 # Add 'GLFW' as a subdirectory
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/assimp")               # Add 'Assimp' as a subdirectory
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/freetype2")            # Add 'FreeType' as a subdirectory
# add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/reactphysics3d")       # Add 'reactphysics3D' as a subdirectory
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/yaml-cpp")             # Add 'yaml-cpp' as a subdirectory

# Link external libraries.
target_link_libraries(Meka PUBLIC
    glm
    glad
    ImGui
    glfw
    assimp
    freetype
    # reactphysics3d
    yaml-cpp
)

# Hint file (not necessary, at all)
target_sources(Meka PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/MKHints.cpp.hint")