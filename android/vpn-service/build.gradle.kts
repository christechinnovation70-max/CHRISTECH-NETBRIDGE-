plugins {
    alias(libs.plugins.android.library)
}

// Versions come from gradle/libs.versions.toml (single source of truth).
private val catalogCompileSdk = libs.versions.compileSdk.get().toInt()
private val catalogMinSdk = libs.versions.minSdk.get().toInt()
private val catalogNdkVersion = libs.versions.ndk.get()
private val catalogCmakeVersion = libs.versions.cmake.get()

android {
    namespace = "com.christech.netbridge.vpn"
    compileSdk = catalogCompileSdk
    ndkVersion = catalogNdkVersion

    defaultConfig {
        minSdk = catalogMinSdk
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
            version = catalogCmakeVersion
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
