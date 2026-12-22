add_library(netbridge_transport STATIC
    src/transport_placeholder.cpp
)
target_include_directories(netbridge_transport PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
target_link_libraries(netbridge_transport PUBLIC netbridge_common netbridge_networking)
netbridge_enable_warnings(netbridge_transport)
netbridge_enable_sanitizers(netbridge_transport)
