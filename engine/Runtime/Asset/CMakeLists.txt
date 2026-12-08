set(TARGET_NAME ChikaAsset)

file(GLOB_RECURSE CORE_PUBLIC_HEADERS CONFIGURE_DEPENDS "include/*.h" "include/*.hpp")
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_library(${TARGET_NAME} STATIC
    ${CORE_PUBLIC_HEADERS}
    ${CORE_SOURCES}
)

target_include_directories(${TARGET_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(${TARGET_NAME}
    PUBLIC
        ChikaCore
        ChikaJobs
        # GLTFHelper.hpp exposes tinygltf types in the public API.
        tinygltf
    PRIVATE
        chika_tinygltf
        chika_stb
        nlohmann_json
        tinyobjloader
        tinyexr::tinyexr
        spirv-reflect-static
)

reflection_generator(${TARGET_NAME})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include PREFIX "Header Files" FILES ${CORE_PUBLIC_HEADERS})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "Source Files" FILES ${CORE_SOURCES})
