add_library(netbridge_tunnel STATIC
    src/tunnel_placeholder.cpp
)
target_include_directories(netbridge_tunnel PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(netbridge_tunnel PUBLIC netbridge_common netbridge_networking netbridge_transport)
netbridge_enable_warnings(netbridge_tunnel)
netbridge_enable_sanitizers(netbridge_tunnel)
