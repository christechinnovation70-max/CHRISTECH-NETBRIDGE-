plugins {
    alias(libs.plugins.android.application)
}

// Versions come from gradle/libs.versions.toml (single source of truth).
private val compileSdkVersion = libs.versions.compileSdk.get().toInt()
private val minSdkVersion = libs.versions.minSdk.get().toInt()
private val targetSdkVersion = libs.versions.targetSdk.get().toInt()

android {
    namespace = "com.christech.netbridge.app"
    compileSdk = compileSdkVersion

    defaultConfig {
        applicationId = "com.christech.netbridge"
        minSdk = minSdkVersion
        targetSdk = targetSdkVersion
        versionCode = 1
        versionName = "0.1.0"
    }

    buildTypes {
        debug {
            isMinifyEnabled = false
        }
        release {
            isMinifyEnabled = true
            proguardFiles(getDefaultProguardFile("proguard-android-optimize.txt"), "proguard-rules.pro")
        }
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }

    buildFeatures {
        buildConfig = false
    }
}

kotlin {
    compilerOptions {
        jvmTarget = org.jetbrains.kotlin.gradle.dsl.JvmTarget.JVM_17
    }
}

dependencies {
    implementation(project(":android:gateway"))
    implementation(project(":android:receiver"))
    implementation(project(":android:vpn-service"))
    implementation(libs.androidx.core.ktx)
    testImplementation(libs.junit)
}
