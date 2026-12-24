#include <jni.h>
#include <android/log.h>
#include <cstdint>
#include <cmath>

#define LOG_TAG "libjigglesa"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

// Catatan: Ganti definisi di bawah dengan header AML resmi milikmu
// bila sudah mengintegrasikan hook/patcher AML ke repo.
extern "C" {
    __attribute__((visibility("default")))
    const char* GetAMLModName() {
        return "JiggleSA";
    }

    __attribute__((visibility("default")))
    const char* GetAMLModVersion() {
        return "0.1.0-alpha";
    }

    __attribute__((visibility("default")))
    const char* GetAMLModAuthor() {
        return "Dio";
    }
}

namespace {

struct JiggleState {
    float stiffness = 140.0f;
    float damping   = 14.0f;
    float velocity  = 0.0f;
    float offset    = 0.0f;
    bool enabled    = true;
};

JiggleState g_jiggle;

void StepJigglePhysics(float dt, float target) {
    if (!g_jiggle.enabled || dt <= 0.0f) {
        return;
    }

    // Clamp delta time agar tetap stabil saat frame drop / thermal throttle
    if (dt > 0.05f) {
        dt = 0.05f;
    }

    float displacement = g_jiggle.offset - target;
    float accel = (-g_jiggle.stiffness * displacement) - (g_jiggle.damping * g_jiggle.velocity);
    g_jiggle.velocity += accel * dt;
    g_jiggle.offset += g_jiggle.velocity * dt;
}

} // namespace

// Dipanggil saat shared library dimuat oleh linker Android / AML
__attribute__((constructor))
void OnLibraryLoaded() {
    LOGI("libjigglesa.so loaded (arm64-v8a). Waiting for game symbols/hooks.");
}

// Entry point opsional jika dipanggil lewat JNI bridge
extern "C" JNIEXPORT void JNICALL
Java_com_jigglesa_Bridge_tickPhysics(JNIEnv*, jclass, jfloat dt, jfloat target) {
    StepJigglePhysics(dt, target);
}
