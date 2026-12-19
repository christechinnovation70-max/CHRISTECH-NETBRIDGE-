plugins {
    alias(libs.plugins.android.library)
}

// Versions come from gradle/libs.versions.toml (single source of truth).
private val compileSdkVersion = libs.versions.compileSdk.get().toInt()
private val minSdkVersion = libs.versions.minSdk.get().toInt()

android {
    namespace = "com.christech.netbridge.receiver"
    compileSdk = compileSdkVersion

    defaultConfig {
        minSdk = minSdkVersion
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
}

kotlin {
    compilerOptions {
        jvmTarget = org.jetbrains.kotlin.gradle.dsl.JvmTarget.JVM_17
    }
}

dependencies {
    implementation(project(":android:vpn-service"))
    testImplementation(libs.junit)
}
