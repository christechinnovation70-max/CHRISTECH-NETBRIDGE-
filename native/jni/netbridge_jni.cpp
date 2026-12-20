// JNI entry points for the CHRISTECH NETBRIDGE native engine.
// The Kotlin side is `com.christech.netbridge.vpn.NativeBridge`.
//
// At this stage the library exposes the native version string as a smoke test
// of the NDK/CMake/Gradle/JNI integration. Real tunnel, transport and pairing
// functions arrive with milestones M1-M4 (see documentation/development/roadmap.md).

#include <jni.h>

#include <string>

#include "netbridge/common/version.h"

extern "C" {

/// Returns the native component version (e.g. "0.1.0") from netbridge_common.
JNIEXPORT jstring JNICALL
Java_com_christech_netbridge_vpn_NativeBridge_nativeVersion(JNIEnv* env, jobject /*thiz*/) {
    const std::string version = netbridge::common::version();
    return env->NewStringUTF(version.c_str());
}

/// Returns "libnetbridge.so" (the Android JNI library name) when running on
/// Android, or "libnetbridge.so (host)" when the same sources are built for the
/// host JVM. Lets tests prove which artifact answered the call.
JNIEXPORT jstring JNICALL
Java_com_christech_netbridge_vpn_NativeBridge_nativeLibraryName(JNIEnv* env, jobject /*thiz*/) {
#ifdef __ANDROID__
    const std::string name = "libnetbridge.so";
#else
    const std::string name = "libnetbridge.so (host)";
#endif
    return env->NewStringUTF(name.c_str());
}

}  // extern "C"
