#include <jni.h>

extern "C"
JNIEXPORT jstring JNICALL
Java_com_zako_libz_NativeBridge_nativeVersion(JNIEnv* env, jobject /* thiz */) {
    return env->NewStringUTF("libZ native core 0.1.0");
}
