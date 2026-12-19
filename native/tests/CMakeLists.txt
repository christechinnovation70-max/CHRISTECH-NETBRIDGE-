# Native unit tests (GoogleTest). Built only for host builds with
# -DNETBRIDGE_BUILD_TESTS=ON; see tests/README.md.

function(netbridge_add_test target)
    add_executable(${target} ${ARGN})
    target_link_libraries(${target} PRIVATE GTest::gtest_main)
    netbridge_enable_warnings(${target})
    netbridge_enable_sanitizers(${target})
    add_test(NAME ${target} COMMAND ${target})
endfunction()

netbridge_add_test(netbridge_common_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../common/tests/version_test.cpp"
)
target_link_libraries(netbridge_common_tests PRIVATE netbridge_common)

netbridge_add_test(netbridge_networking_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../networking/tests/endpoint_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../networking/tests/frame_codec_test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../networking/tests/reconnect_policy_test.cpp"
)
target_link_libraries(netbridge_networking_tests PRIVATE netbridge_networking)

netbridge_add_test(netbridge_transport_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../transport/tests/transport_errors_test.cpp"
)
target_link_libraries(netbridge_transport_tests PRIVATE netbridge_transport)

netbridge_add_test(netbridge_tunnel_tests
    "${CMAKE_CURRENT_SOURCE_DIR}/../tunnel/tests/tunnel_state_test.cpp"
)
target_link_libraries(netbridge_tunnel_tests PRIVATE netbridge_tunnel)
