# System architecture (environment stage)

> At the environment stage the modules contain **minimal, testable
> foundations** (placeholder facades, a working JNI call into `libnetbridge.so`
> and genuine low-level utilities). Nothing here claims a complete NETBRIDGE
> feature.

## Module map

```
android/app                Application shell, UX, orchestration
├── android/gateway        Exposes this device as an authorised gateway
├── android/receiver       Accepts authorised peer connections
└── android/vpn-service    VpnService + JNI bridge (loads libnetbridge.so)
        │ JNI (native/jni)
        ▼
native/common              Version, Status (no-exception error type)
native/networking          Endpoint validation, FrameCodec, ReconnectPolicy
native/transport           Transport error mapping (TLS/Noise layer TBD)
native/tunnel              Tunnel session state machine enum

cloud/authentication       Future: OAuth2/OIDC-style cloud auth
cloud/coordination         Future: device registry & coordination API client
cloud/relay                Future: optional relay (E2E encrypted payloads only)

backend/api                Future: HTTP API (auth, coordination)
backend/database           Future: PostgreSQL schema + migrations
```

## Layering rules

1. Kotlin code in `android/gateway`, `android/receiver` may depend on
   `android/vpn-service` (the shared JNI/engine facade) but not on `android/app`.
2. `android/app` depends on all feature libraries.
3. Native modules follow a strict dependency direction:
   `common` ← `networking` ← `transport` ← `tunnel` ← `jni`.
   No native module depends on Android except `native/jni`.
4. Native code never throws across the JNI boundary; errors are returned via
   `netbridge::common::Status`.
5. `cloud/` and `backend/` are independent services; they communicate over the
   documented APIs only.

## Android component responsibilities

| Module | Namespace | Current contents |
|---|---|---|
| `android/app` | `com.christech.netbridge.app` | Manifest, app name resource, dependency wiring |
| `android/gateway` | `com.christech.netbridge.gateway` | `GatewayModule` placeholder facade + test |
| `android/receiver` | `com.christech.netbridge.receiver` | `ReceiverModule` placeholder facade + test |
| `android/vpn-service` | `com.christech.netbridge.vpn` | `NativeBridge` (JNI declarations, `System.loadLibrary("netbridge")`) + `BridgeEngine` calling `nativeVersion()`/`nativeLibraryName()` + JNI test, CMake/NDK integration producing `libnetbridge.so` |

## Native component responsibilities

| Target | Type | Contents |
|---|---|---|
| `netbridge_common` | static | `version()`, `Status` |
| `netbridge_networking` | static | `Endpoint::parse` (strict `host:port` validation: RFC 1123 DNS labels, IPv4, bracketed RFC 4291 IPv6), `FrameCodec` (4-byte BE length prefix, 1 MiB cap enforced on encode and decode, `Status`-based errors), `ReconnectPolicy` (capped exponential backoff) |
| `netbridge_transport` | static | Error-code → message mapping placeholder |
| `netbridge_tunnel` | static | `TunnelState` enum + `toString` |
| `netbridge` (JNI) | shared | `Java_com_christech_netbridge_vpn_NativeBridge_nativeVersion`, `..._nativeLibraryName`; built for Android ABIs by Gradle and for the host JVM by `scripts/build-host-jni.sh` |

## Build topology

- One Gradle root (`settings.gradle.kts`) includes the four Android modules.
- `android/vpn-service` points AGP's `externalNativeBuild.cmake` at
  `native/CMakeLists.txt`; AGP invokes the NDK toolchain for `armeabi-v7a` and
  `arm64-v8a` and packages `libnetbridge.so` (and `libc++_shared.so`, because
  `ANDROID_STL=c++_shared`).
- The same `native/CMakeLists.txt` builds static libraries and GoogleTest
  binaries on the host when `NETBRIDGE_BUILD_TESTS=ON`.

## Resource constraints (design for low-end devices)

- AbiFilters only `armeabi-v7a` + `arm64-v8a` (no x86/x86_64 in the APK).
- `c++_shared` keeps native code size down; no exceptions-heavy libraries.
- `isMinifyEnabled = true` for release builds; JNI entry points kept via
  ProGuard rules.
- Gradle daemon JVM capped at 2 GiB in `gradle.properties` so builds work on
  small runners and avoid CI OOM.
