# JNI bridge exposing the native engine to the Android vpn-service module.
# Built for the Android ABIs through Gradle externalNativeBuild (ANDROID set by
# the NDK toolchain) and, for JVM unit tests, for the host machine through
# scripts/build-host-jni.sh (NETBRIDGE_BUILD_HOST_JNI=ON).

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
# On the host the library is dlopen'ed by the JVM; network libraries keep the
# build portable across the GitHub runner and small development machines.
if(NOT ANDROID AND UNIX AND NOT APPLE)
    target_link_libraries(netbridge PRIVATE dl)
endif()
netbridge_enable_warnings(netbridge)
netbridge_enable_sanitizers(netbridge)
