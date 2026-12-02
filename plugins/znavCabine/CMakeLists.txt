if(MSVC)
    set(variables
        CMAKE_CXX_FLAGS_DEBUG
        CMAKE_CXX_FLAGS_RELEASE
        CMAKE_CXX_FLAGS_RELWITHDEBINFO
        CMAKE_CXX_FLAGS_MINSIZEREL
    )
    foreach(variable ${variables})
        if(${variable} MATCHES "/MD")
            string(REPLACE "/MD" "/MT" ${variable} "${${variable}}")
        endif()
    endforeach()
endif()

set(PLUGIN_NAME "znavCabine")
set(RC_COMPANY "znavPlugins")

add_library(${PLUGIN_NAME} SHARED
    "znavCabine.cpp"
)

target_compile_definitions(${PLUGIN_NAME} PRIVATE
    PLUGIN_NAME="${PLUGIN_NAME}"
    PLUGIN_VERSION="1.0.0"
    PLUGIN_AUTHOR="${RC_COMPANY}"
)

if(WIN32 OR MINGW)
    set(RC_DESCRIPTION "znavCabine - Fisica Dinamica de Cabine")
    set(RC_INTERNAL_NAME "${PLUGIN_NAME}.dll")
    set(RC_FILENAME "${PLUGIN_NAME}.dll")
    set(RC_PRODUCT "${PLUGIN_NAME}")
    configure_file(
        "${CMAKE_SOURCE_DIR}/version.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
        @ONLY
    )
    target_sources(${PLUGIN_NAME} PRIVATE
        "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
    )
endif()

target_link_libraries(${PLUGIN_NAME} PRIVATE SPF)

if(MINGW)
    target_link_options(${PLUGIN_NAME} PRIVATE
        -static-libgcc
        -static-libstdc++
    )
endif()

set_target_properties(${PLUGIN_NAME} PROPERTIES
    PREFIX ""
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/${PLUGIN_NAME}"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/plugins/${PLUGIN_NAME}"
)
