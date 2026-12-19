add_library(netbridge_networking STATIC
    src/endpoint.cpp
    src/frame_codec.cpp
    src/reconnect_policy.cpp
)
target_include_directories(netbridge_networking PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(netbridge_networking PUBLIC netbridge_common)
netbridge_enable_warnings(netbridge_networking)
netbridge_enable_sanitizers(netbridge_networking)
