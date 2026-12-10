plugins {
    id("com.android.application")
    id("org.jetbrains.kotlin.android")
}

val runNumber = (System.getenv("GITHUB_RUN_NUMBER") ?: "1").toInt()

android {
    namespace = "app.amma.tutor"
    compileSdk = 35
    defaultConfig {
        applicationId = "app.amma.tutor"
        minSdk = 26          // Poco C31 is Android 10 (API 29)
        targetSdk = 34
        versionCode = runNumber
        versionName = "0.1.$runNumber"
    }
    buildTypes {
        getByName("debug") { isMinifyEnabled = false }
    }
    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
    kotlinOptions { jvmTarget = "17" }
}

dependencies {
    implementation("androidx.core:core:1.13.1")   // FileProvider, so the camera can hand us a full-size photo
}
