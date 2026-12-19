plugins {
    alias(libs.plugins.android.library)
}

// Versions come from gradle/libs.versions.toml (single source of truth).
private val compileSdkVersion = libs.versions.compileSdk.get().toInt()
private val minSdkVersion = libs.versions.minSdk.get().toInt()
private val ndkVersionPinned = libs.versions.ndk.get()
private val cmakeVersion = libs.versions.cmake.get()

android {
    namespace = "com.christech.netbridge.vpn"
    compileSdk = compileSdkVersion
    ndkVersion = ndkVersionPinned

    defaultConfig {
        minSdk = minSdkVersion
        consumerProguardFiles("consumer-rules.pro")

        ndk {
            // ARMv7 and ARM64 cover the target low-end Android smartphones.
            abiFilters += listOf("armeabi-v7a", "arm64-v8a")
        }

        externalNativeBuild {
            cmake {
                // C++17 flags for all native targets built through Gradle.
                arguments += listOf("-DANDROID_STL=c++_shared")
                cppFlags += listOf("-std=c++17", "-fexceptions", "-frtti")
            }
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }

    externalNativeBuild {
        cmake {
            path = file("../../native/CMakeLists.txt")
            version = cmakeVersion
        }
    }
}

kotlin {
    compilerOptions {
        jvmTarget = org.jetbrains.kotlin.gradle.dsl.JvmTarget.JVM_17
    }
}

dependencies {
    implementation(libs.androidx.core.ktx)
    testImplementation(libs.junit)
}
