set(TARGET_NAME ChikaCore)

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
        # Public headers expose fmt (log_system.h), nlohmann json (serialization
        # archives) and pybind11 headers (ScriptBindingRegistry.h).
        fmt::fmt
        nlohmann_json
        pybind11::pybind11
)

# pybind11 is header-only here, so libpython must not be pulled into every
# consumer: CPython's pyconfig.h emits an MSVC auto-link pragma unless
# Py_NO_LINK_LIB is defined. Targets that actually embed Python link
# pybind11::embed explicitly (see ChikaScripts).
target_compile_definitions(${TARGET_NAME} PUBLIC Py_NO_LINK_LIB)

reflection_generator(${TARGET_NAME})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/include PREFIX "Header Files" FILES ${CORE_PUBLIC_HEADERS})
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR}/src PREFIX "Source Files" FILES ${CORE_SOURCES})