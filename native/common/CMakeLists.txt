add_library(netbridge_common STATIC
    src/version.cpp
)
target_include_directories(netbridge_common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
netbridge_enable_warnings(netbridge_common)
netbridge_enable_sanitizers(netbridge_common)
