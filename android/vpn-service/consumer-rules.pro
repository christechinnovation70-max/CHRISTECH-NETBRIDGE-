# Consumer ProGuard rules for the vpn-service module.
# Keep JNI entry points for the future native bridge.
-keepclasseswithmembernames class * { native <methods>; }
