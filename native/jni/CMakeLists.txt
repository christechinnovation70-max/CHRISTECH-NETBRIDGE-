# JNI bridge exposing the native engine to the Android vpn-service module.
# Only built when targeting Android (ANDROID is set by the NDK toolchain).

add_library(netbridge SHARED
    netbridge_jni.cpp
)
target_include_directories(netbridge PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
target_link_libraries(netbridge PRIVATE
    netbridge_common
    netbridge_networking
    netbridge_transport
    netbridge_tunnel
)
if(ANDROID)
    target_link_libraries(netbridge PRIVATE log)
endif()
netbridge_enable_warnings(netbridge)
netbridge_enable_sanitizers(netbridge)
