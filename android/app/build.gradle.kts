plugins {
    alias(libs.plugins.android.application)
}

// Versions come from gradle/libs.versions.toml (single source of truth).
private val catalogCompileSdk = libs.versions.compileSdk.get().toInt()
private val catalogMinSdk = libs.versions.minSdk.get().toInt()
private val catalogTargetSdk = libs.versions.targetSdk.get().toInt()

android {
    namespace = "com.christech.netbridge.app"
    compileSdk = catalogCompileSdk

    defaultConfig {
        applicationId = "com.christech.netbridge"
        minSdk = catalogMinSdk
        targetSdk = catalogTargetSdk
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
