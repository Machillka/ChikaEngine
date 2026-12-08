cmake_minimum_required(VERSION 3.24)

project(ChikaEngine VERSION 0.0.1 LANGUAGES CXX C)

include(CTest)

option(CHIKA_BUILD_GAME "Build the standalone ChikaGame runtime executable" ON)
option(CHIKA_BUILD_EDITOR "Build the ChikaEditor executable and editor-only UI dependencies" ON)
option(CHIKA_BUILD_TOOLS "Build standalone ChikaEngine tools when tool targets are available" ON)
option(CHIKA_BUILD_BENCHMARKS "Build the deterministic ChikaBenchmark executable" ON)
option(CHIKA_ENABLE_PROFILING "Compile ChikaProfiler instrumentation into engine targets" ON)
option(CHIKA_ENABLE_RUNTIME_SMOKE_TESTS "Run windowed standalone runtime smoke tests through CTest" OFF)
option(CHIKA_UV_OFFLINE "Pass --offline to uv sync during CMake configure" OFF)
option(CHIKA_SKIP_UV_SYNC "Skip uv sync during configure when .venv Python already exists" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_WARN_UNINITIALIZED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PROJECT_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin")

add_compile_definitions($<$<CONFIG:Debug>:CHIKA_DEBUG>)
add_compile_definitions(CHIKA_ENABLE_PROFILING=$<BOOL:${CHIKA_ENABLE_PROFILING}>)

message(STATUS "[ChikaEngine] Build Game: ${CHIKA_BUILD_GAME}")
message(STATUS "[ChikaEngine] Build Editor: ${CHIKA_BUILD_EDITOR}")
message(STATUS "[ChikaEngine] Build Tools: ${CHIKA_BUILD_TOOLS}")
message(STATUS "[ChikaEngine] Build Benchmarks: ${CHIKA_BUILD_BENCHMARKS}")
message(STATUS "[ChikaEngine] Enable Profiling: ${CHIKA_ENABLE_PROFILING}")
message(STATUS "[ChikaEngine] Build Tests: ${BUILD_TESTING}")

# glslc 是可选工具：缺失时运行时 Shader 重编译与相关断言被跳过，
# 预编译的 .spv 资产与全部非渲染单测不受影响。
find_program(CHIKA_GLSLC_EXECUTABLE NAMES glslc)
if(CHIKA_GLSLC_EXECUTABLE)
    message(STATUS "[ChikaEngine] Found glslc: ${CHIKA_GLSLC_EXECUTABLE}")
else()
    message(STATUS "[ChikaEngine] glslc not found: live shader compilation is disabled")
endif()

message(STATUS "[ChikaEngine] Bootstrapping isolated Python environment via uv...")
if(CMAKE_HOST_WIN32)
    set(ISOLATED_PYTHON_EXE "${CMAKE_SOURCE_DIR}/.venv/Scripts/python.exe")
else()
    set(ISOLATED_PYTHON_EXE "${CMAKE_SOURCE_DIR}/.venv/bin/python")
endif()

if(CHIKA_SKIP_UV_SYNC AND EXISTS "${ISOLATED_PYTHON_EXE}")
    message(STATUS "[ChikaEngine] CHIKA_SKIP_UV_SYNC=ON: reusing existing ${ISOLATED_PYTHON_EXE}")
else()
    find_program(UV_EXECUTABLE uv REQUIRED)
    set(CHIKA_UV_SYNC_ARGS sync --locked)
    if(CHIKA_UV_OFFLINE)
        list(APPEND CHIKA_UV_SYNC_ARGS --offline)
    endif()
    execute_process(
        COMMAND ${UV_EXECUTABLE} ${CHIKA_UV_SYNC_ARGS}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE UV_SYNC_RESULT
    )
    if(NOT UV_SYNC_RESULT EQUAL 0)
        message(FATAL_ERROR "uv sync failed! Check your internet connection, pyproject.toml, or pass -DCHIKA_UV_OFFLINE=ON / -DCHIKA_SKIP_UV_SYNC=ON.")
    endif()
endif()

if(NOT EXISTS "${ISOLATED_PYTHON_EXE}")
    message(FATAL_ERROR "Isolated Python executable not found at ${ISOLATED_PYTHON_EXE}. Did uv sync fail?")
endif()
set(Python3_EXECUTABLE "${ISOLATED_PYTHON_EXE}" CACHE FILEPATH "Path to strict isolated Python" FORCE)
set(Python3_FIND_VIRTUALENV FIRST)
set(Python3_FIND_STRATEGY LOCATION)
find_package(Python3 COMPONENTS Interpreter Development.Embed REQUIRED)

message(STATUS "[ChikaEngine] Found Python Include: ${Python3_INCLUDE_DIRS}")
message(STATUS "[ChikaEngine] Found Python Libraries: ${Python3_LIBRARIES}")

if(CMAKE_HOST_WIN32)
    message(STATUS "[ChikaEngine] Resolving Python Runtime DLL for Windows deployment...")
    set(PYTHON_GET_DLL_SCRIPT
        "import sys, os; \
        dll_name = f'python{sys.version_info.major}{sys.version_info.minor}.dll'; \
        path = os.path.join(sys.base_prefix, dll_name); \
        print(path if os.path.exists(path) else '', end='')"
    )
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" -c "${PYTHON_GET_DLL_SCRIPT}"
        OUTPUT_VARIABLE PYTHON_RUNTIME_DLL
        RESULT_VARIABLE PYTHON_DLL_FIND_RESULT
    )
    if(PYTHON_DLL_FIND_RESULT EQUAL 0 AND EXISTS "${PYTHON_RUNTIME_DLL}")
        message(STATUS "[ChikaEngine] Found Python DLL: ${PYTHON_RUNTIME_DLL}")
        # 确保输出目录存在
        file(MAKE_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
        file(COPY "${PYTHON_RUNTIME_DLL}" DESTINATION "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
        message(STATUS "[ChikaEngine] Successfully copied Python DLL to ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
    else()
        message(WARNING "[ChikaEngine] Could not automatically locate the Python DLL. EXE might fail to run.")
    endif()
endif()


# 加入 engine。构建
add_subdirectory(engine)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

target_compile_definitions(ChikaEngine PRIVATE
    JPH_USE_SSE4_1
)
