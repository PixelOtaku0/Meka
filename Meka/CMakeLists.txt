# ==============================================================================
# EXTERNAL DEPENDENCY CONFIGURATIONS
# ==============================================================================

# Assimp Options
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INJECT_DEBUG_POSTFIX OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_OBJ_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_IMPORTER ON CACHE BOOL "" FORCE)

# Jolt Physics Options
set(DEBUG_RENDERER_IN_DEBUG_AND_RELEASE ON CACHE BOOL "" FORCE)
set(TARGET_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(TARGET_HELLO_WORLD OFF CACHE BOOL "" FORCE)
# set(USE_AVX2 ON CACHE BOOL "" FORCE)
# set(USE_SSE4_2 ON CACHE BOOL "" FORCE)

# yaml-cpp Options
set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)

# ==============================================================================
# ADD EXTERNAL LIBRARIES
# ==============================================================================

# GLM (Header-only target)
add_library(glm INTERFACE)
target_include_directories(glm INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/extern/glm")

# GLAD
add_library(glad STATIC "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/src/glad.c")
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/include")

# ImGui
add_library(ImGui STATIC)
file(GLOB ImGuiSrc CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/extern/ImGui/src/*.cpp")
target_sources(ImGui PRIVATE ${ImGuiSrc})
target_include_directories(ImGui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/extern/ImGui/include")

# Subdirectory Third-Party Builds
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/glfw")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/freetype2")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/yaml-cpp")
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/extern/assimp")

# Include Jolt CMake configuration AFTER setting variables
set(PHYSICS_REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/extern/JoltPhysics")
include("${PHYSICS_REPO_ROOT}/Jolt/Jolt.cmake")

# Connect GLFW include path to ImGui
target_link_libraries(ImGui PRIVATE glfw)

# ==============================================================================
# DEFINE MEKA STATIC LIBRARY
# ==============================================================================

add_library(Meka STATIC)
target_compile_features(Meka PUBLIC cxx_std_20)
set_target_properties(Meka PROPERTIES
    CMAKE_CXX_STANDARD 20
    CMAKE_CXX_STANDARD_REQUIRED ON
)

# Source Files Discovery
file(GLOB MekaSrc CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/systems/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/graphics/*.cpp"
)
target_sources(Meka PRIVATE ${MekaSrc})

# Include Directories
target_include_directories(Meka PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern"
    
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glm/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glad/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/ImGui/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/glfw/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/assimp/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/freetype2/include/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/yaml-cpp/include/yaml-cpp/"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/JoltPhysics/Jolt"
    "${CMAKE_CURRENT_SOURCE_DIR}/extern/fontAwesome/"
)

# Global Defines & SIMD Math Speedups
target_compile_definitions(Meka PUBLIC
    GLM_FORCE_RADIANS
    GLM_FORCE_CTOR_INIT
    GLM_ENABLE_EXPERIMENTAL
    GLM_FORCE_INLINE
    # GLM_FORCE_DEFAULT_ALIGNED_GENTYPES
    # GLM_FORCE_SIMD_AVX2
    YAML_CPP_STATIC_DEFINE
    JPH_DEBUG_RENDERER
)

# Debug vs Release Flag Setup
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(Meka PUBLIC __DEBUG__)
    # target_compile_options(Meka PRIVATE -g )
else()
    # target_compile_options(Meka PRIVATE -s )
endif()

# Precompiled Header
# target_precompile_headers(Meka PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src/mekaPCH.hpp")

# ==============================================================================
# DEPENDENCY OPTIMIZER & TARGET LINKING
# ==============================================================================

# Force optimization on third-party libraries so debug runs remain fast
function(optimize_third_party target_name)
    if(TARGET ${target_name})
        if (MSVC)
            target_compile_options(${target_name} PRIVATE $<$<CONFIG:Release>:/02>)
        else()
            target_compile_options(${target_name} PRIVATE $<$<CONFIG:Release>:-02>)
        endif()
    endif()
endfunction()

optimize_third_party(Jolt)
optimize_third_party(assimp)
optimize_third_party(freetype)
optimize_third_party(yaml-cpp)

# Link all dependencies to Meka
target_link_libraries(Meka PUBLIC
    glm
    glad
    ImGui
    glfw
    assimp
    freetype
    yaml-cpp
    Jolt::Jolt
)