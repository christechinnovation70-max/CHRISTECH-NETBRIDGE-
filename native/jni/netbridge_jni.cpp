// Minimal JNI entry point for the CHRISTECH NETBRIDGE native engine.
// The Kotlin side is `com.christech.netbridge.vpn.NativeBridge` (future work).
// For now it only exposes the native version string to prove that the
// NDK/CMake/Gradle integration builds and links correctly.

#include <jni.h>

#include <string>

#include "netbridge/common/version.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_christech_netbridge_vpn_NativeBridge_nativeVersion(JNIEnv* env, jclass /*clazz*/) {
    const std::string version = netbridge::common::version();
    return env->NewStringUTF(version.c_str());
}
