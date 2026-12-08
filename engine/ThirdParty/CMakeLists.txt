set(THIRD_PARTY_PATH "${ENGINE_ROOT_DIR}/ThirdParty")
set(VENDOR_PATH "${THIRD_PARTY_PATH}/vendor")

include(${ENGINE_ROOT_DIR}/cmake/CPM.cmake)

# ---------------------------------------------------------------------------
# Medium / large dependencies managed via CPM.cmake (pinned commit tags,
# cached via CPM_SOURCE_CACHE).
# ---------------------------------------------------------------------------

# GLFW
CPMAddPackage(
    NAME glfw
    GITHUB_REPOSITORY glfw/glfw
    GIT_TAG dbadda26835ec5089ef922e6c290bcf58cf12056
    OPTIONS
        "GLFW_BUILD_EXAMPLES OFF"
        "GLFW_BUILD_TESTS OFF"
        "GLFW_BUILD_DOCS OFF"
        "GLFW_INSTALL OFF"
)

# Vulkan-Headers (no Vulkan SDK required at configure/build time)
CPMAddPackage(
    NAME Vulkan-Headers
    GITHUB_REPOSITORY KhronosGroup/Vulkan-Headers
    GIT_TAG ad9ce1235e88dc09287e19171dfac384db8ec32c
    OPTIONS
        "VULKAN_HEADERS_ENABLE_TESTS OFF"
        "VULKAN_HEADERS_ENABLE_INSTALL OFF"
        "VULKAN_HEADERS_ENABLE_MODULE OFF"
)

# ImGui is an Editor-only dependency. Standalone Game builds do not configure
# or inherit it through the shared runtime third-party interface.
if(CHIKA_BUILD_EDITOR)
    CPMAddPackage(
        NAME imgui
        GITHUB_REPOSITORY ocornut/imgui
        GIT_TAG f89ef40cb2d0dda03702a9126af11163521f4b2c
        DOWNLOAD_ONLY YES
    )
    include(${THIRD_PARTY_PATH}/imgui.cmake)
endif()

# fmt
CPMAddPackage(
    NAME fmt
    GITHUB_REPOSITORY fmtlib/fmt
    GIT_TAG a9ea225cadc2ad0d0620ddd458310b24d2a1b4b8
    OPTIONS
        "FMT_DOC OFF"
        "FMT_TEST OFF"
        "FMT_INSTALL OFF"
)

# TinyEXR v3
# The upstream CMakeLists is only intended for compile tests and changes global
# compiler settings, so ChikaEngine owns the minimal library target here.
CPMAddPackage(
    NAME tinyexr
    GITHUB_REPOSITORY syoyo/tinyexr
    GIT_TAG 6f470c9ab24bf3992bc512ce07e8ecb00d9bf105
    DOWNLOAD_ONLY YES
)
file(GLOB TINYEXR_V3_SOURCES CONFIGURE_DEPENDS
    "${tinyexr_SOURCE_DIR}/src/*.c"
)
list(FILTER TINYEXR_V3_SOURCES EXCLUDE REGEX
    "/(exr_freestanding|exr_spectral|exr_gpu_cuda|exr_vk_vulkan)\\.c$"
)
add_library(tinyexr STATIC
    ${TINYEXR_V3_SOURCES}
    "${tinyexr_SOURCE_DIR}/deps/zstd/tinyexr_zstd.c"
)
add_library(tinyexr::tinyexr ALIAS tinyexr)
target_include_directories(tinyexr
    PUBLIC
        "${tinyexr_SOURCE_DIR}/include"
    PRIVATE
        "${tinyexr_SOURCE_DIR}/src"
        "${tinyexr_SOURCE_DIR}/deps/zstd"
)
set_target_properties(tinyexr PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF
    FOLDER "ThirdParty"
)
if(MSVC)
    # MSVC's C11 mode does not support the qualifier form `_Atomic T` used by
    # TinyEXR v3. The affected values are runtime backend function pointers;
    # ChikaEngine keeps the upstream set-before-decode contract, so compiling
    # that qualifier out is safe and avoids patching vendored sources.
    target_compile_definitions(tinyexr PRIVATE
        _CRT_SECURE_NO_WARNINGS
        "_Atomic="
    )
    set_source_files_properties(
        "${tinyexr_SOURCE_DIR}/src/exr_jph_simd.c"
        PROPERTIES COMPILE_OPTIONS "/FI${ENGINE_ROOT_DIR}/cmake/TinyExrMsvcCompat.h"
    )
endif()
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
    target_compile_options(tinyexr PRIVATE -Wno-macro-redefined)
endif()

# Jolt
CPMAddPackage(
    NAME JoltPhysics
    GITHUB_REPOSITORY jrouwe/JoltPhysics
    GIT_TAG 3fc829ccf524d9621dd53748881fc5257b8c8c68
    SOURCE_SUBDIR Build
    OPTIONS
        "TARGET_UNIT_TESTS OFF"
        "TARGET_SAMPLES OFF"
        "TARGET_HELLO_WORLD OFF"
        "TARGET_VIEWER OFF"
        "GENERATE_DEBUG_SYMBOLS ON"
        "JPH_USE_DX12 OFF"
        "JPH_USE_VK OFF"
        "JPH_USE_MTL OFF"
        "JPH_USE_CPU_COMPUTE OFF"
        "USE_STATIC_MSVC_RUNTIME_LIBRARY OFF"
)

# pybind11
set(PYBIND11_PYTHON_VERSION 3)
CPMAddPackage(
    NAME pybind11
    GITHUB_REPOSITORY pybind/pybind11
    GIT_TAG 4a77b97725e310903a45e98177ac660e1ad9b5de
    OPTIONS
        "PYBIND11_INSTALL OFF"
)

# ---------------------------------------------------------------------------
# Trimmed lightweight libraries vendored directly in engine/ThirdParty/vendor/
# ---------------------------------------------------------------------------

# volk (dynamic Vulkan loader)
add_library(volk STATIC
    "${VENDOR_PATH}/volk/volk.h"
    "${VENDOR_PATH}/volk/volk.c"
)
add_library(volk::volk ALIAS volk)
target_include_directories(volk PUBLIC "${VENDOR_PATH}/volk")
target_link_libraries(volk PUBLIC Vulkan::Headers)
set_target_properties(volk PROPERTIES FOLDER "ThirdParty")

# VulkanMemoryAllocator (header-only target; implementation in chika_vma)
add_library(VulkanMemoryAllocator INTERFACE)
add_library(GPUOpen::VulkanMemoryAllocator ALIAS VulkanMemoryAllocator)
target_include_directories(VulkanMemoryAllocator INTERFACE "${VENDOR_PATH}/VulkanMemoryAllocator/include")

# nlohmann/json (single-header)
add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE "${VENDOR_PATH}/json/include")

# tinyobjloader
add_library(tinyobjloader STATIC
    "${VENDOR_PATH}/objloader/tiny_obj_loader.h"
    "${VENDOR_PATH}/objloader/tiny_obj_loader.cc"
)
target_include_directories(tinyobjloader PUBLIC "${VENDOR_PATH}/objloader")
set_target_properties(tinyobjloader PROPERTIES FOLDER "ThirdParty")

# stb (sole source of stb_image / stb_image_write in ChikaEngine)
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE "${VENDOR_PATH}/stb")

# tinygltf (header-only target; implementation in chika_tinygltf)
add_library(tinygltf INTERFACE)
target_include_directories(tinygltf INTERFACE "${VENDOR_PATH}/tinygltf")

# SPIRV-Reflect
add_library(spirv-reflect-static STATIC
    "${VENDOR_PATH}/SPIRVReflect/spirv_reflect.h"
    "${VENDOR_PATH}/SPIRVReflect/spirv_reflect.c"
)
target_include_directories(spirv-reflect-static PUBLIC "${VENDOR_PATH}/SPIRVReflect")
set_target_properties(spirv-reflect-static PROPERTIES FOLDER "ThirdParty")

# ---------------------------------------------------------------------------
# Header-only wrappers with one translation unit for required implementations.
# Each library owns its own STATIC target so Runtime modules can link exactly
# the implementation they need instead of a shared OBJECT injection.
# ---------------------------------------------------------------------------

# stb_image / stb_image_write implementation.
add_library(chika_stb STATIC "${CMAKE_CURRENT_SOURCE_DIR}/stb_impl.cpp")
target_link_libraries(chika_stb PUBLIC stb)
set_target_properties(chika_stb PROPERTIES FOLDER "ThirdParty")

# tinygltf implementation, reusing the chika_stb translation unit.
add_library(chika_tinygltf STATIC "${CMAKE_CURRENT_SOURCE_DIR}/tinygltf_impl.cpp")
target_link_libraries(chika_tinygltf PUBLIC tinygltf chika_stb)
set_target_properties(chika_tinygltf PROPERTIES FOLDER "ThirdParty")

# VulkanMemoryAllocator implementation, loaded through volk instead of the
# statically linked Vulkan loader. The defines are PUBLIC because
# `vk_mem_alloc.h` is included from ChikaRHI public headers.
add_library(chika_vma STATIC "${CMAKE_CURRENT_SOURCE_DIR}/vma_Impl.cpp")
target_link_libraries(chika_vma PUBLIC
    GPUOpen::VulkanMemoryAllocator
    volk::volk
)
target_compile_definitions(chika_vma PUBLIC
    VMA_DYNAMIC_VULKAN_FUNCTIONS=1
    VMA_STATIC_VULKAN_FUNCTIONS=0
)
set_target_properties(chika_vma PROPERTIES FOLDER "ThirdParty")
