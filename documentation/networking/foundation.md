# Networking foundation

This document describes what exists now, the protocols planned, and the
constraints that apply. No custom cryptography will be implemented.

## Implemented primitives (C++17, `native/networking`)

### Endpoint parsing (`Endpoint::parse`)
- Strict `host:port` syntax; rejects empty input, over-long hosts (>253 chars),
  invalid characters, missing/zero/out-of-range ports, non-numeric ports.
- Accepts bracketed IPv6 literals (`[2001:db8::1]:443`).
- Intended as the first validation gate for any address received from cloud
  coordination or a peer device.

### Framing (`FrameCodec`)
- Wire format: 4-byte big-endian payload length, then payload.
- Hard cap `kMaxFrameBytes = 1 MiB`; oversized lengths are rejected **before**
  allocation (DoS protection on constrained devices).
- Decoding reports `consumed` bytes so stream parsers can handle coalesced
  frames.

### Reconnection policy (`ReconnectPolicy`)
- Pure exponential backoff with a cap (default 1 s → 60 s, 10 attempts).
- No jitter built in (callers apply jitter with a CSPRNG); no clocks or I/O.
- Used by the future connection manager for automatic reconnection.

### JNI bridge (`native/jni`, `libnetbridge.so`)
- Built for Android ABIs `armeabi-v7a` and `arm64-v8a` by Gradle/NDK and for the
  host JVM by `scripts/build-host-jni.sh` (used by unit tests).
- Exposes `NativeBridge.nativeVersion()` and `NativeBridge.nativeLibraryName()`
  only — enough to prove the Kotlin → JNI → C++17 path end to end. No tunnel,
  transport or pairing functions are exposed yet.

### Tunnel session state (`netbridge::tunnel::TunnelState`)
- `stopped → starting → connected → (reconnecting) → stopping | failed`.
- Mirrors the Android `VpnService` lifecycle so the Kotlin layer can map states
  1:1 over JNI.

## Planned (not implemented — tracked in the roadmap)

| Capability | Approach |
|---|---|
| Secure device pairing | Out-of-band code + device identity keys in Android Keystore; explicit authorisation record |
| Device authentication | Mutual authentication using the paired keys (e.g. Noise XX/IK or TLS 1.3 client/server certs) |
| Encrypted communication | Audited protocol only: Android platform TLS 1.3 (Conscrypt) and/or an audited Noise implementation. **Do not invent ciphers.** |
| Remote gateway connectivity | Gateway advertises authorised services; receiver connects with pinning |
| Connection monitoring | Heartbeats, idle timeouts, state metrics |
| Automatic reconnection | `ReconnectPolicy` + jitter; resumable sessions where the protocol permits |
| Bandwidth measurement | Token-bucket counters in native transport; surfaced to UI |
| Network error handling | Transport error codes mapped via `transport::describeError`; never leak internals to peers |
| Traffic isolation | `VpnService` per-app rules; no global routes unless user opts in |
| Key management | Keystore-backed keys, rotation and revocation, no plaintext export |

## Compliance constraint (non-negotiable)

The project must **not** attempt to bypass MTN Zambia billing, access controls
or network restrictions. Any zero-rated or sponsored connectivity must be
implemented only through an authorised operator agreement or a documented
access mechanism. This is enforced at design review and code review.

## Threading and resource considerations

- Native code is free of global mutable state; one engine instance per JNI
  handle (future).
- Frame decoding is allocation-bounded (1 MiB cap) to protect low-RAM devices.
- ARMv7 (`armeabi-v7a`) is a first-class target; avoid alignment-sensitive tricks.
