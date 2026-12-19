// Root build file for CHRISTECH NETBRIDGE.
// All plugin versions are declared here (apply false) so every module resolves
// the same classpath; see gradle/libs.versions.toml.

plugins {
    alias(libs.plugins.android.application) apply false
    alias(libs.plugins.android.library) apply false
    // AGP 9.x ships built-in Kotlin and aligns KGP to the highest declared
    // Kotlin plugin version, so declaring kotlin-jvm here pins KGP to
    // Kotlin 2.4.21 without applying the (incompatible) kotlin-android plugin.
    alias(libs.plugins.kotlin.jvm) apply false
}
