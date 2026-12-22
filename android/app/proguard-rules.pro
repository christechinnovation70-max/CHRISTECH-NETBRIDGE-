# App-specific ProGuard/R8 rules for CHRISTECH NETBRIDGE.
# Keep JNI entry points used by the future native networking engine.
-keepclasseswithmembernames class * { native <methods>; }
