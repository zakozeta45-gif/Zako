#include <jni.h>
#include <android/native_window_jni.h>
#include <dlfcn.h>
#include <mutex>
#include <string>
#include <android/log.h>
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR,"ZAKO_BRIDGE",__VA_ARGS__)
namespace {
void* lib=nullptr;
using Attach=int(*)(JNIEnv*,jobject);
using Render=void(*)(float);
using Touch=void(*)(float,float,int,int);
using Detach=void(*)();
Attach attachFn=nullptr; Render renderFn=nullptr; Touch touchFn=nullptr; Detach detachFn=nullptr;
std::mutex m;
bool load(){
 if(lib && attachFn && renderFn && touchFn && detachFn) return true;
 lib=dlopen("libzako_kuro_engine.so",RTLD_NOW|RTLD_LOCAL);
 if(!lib){LOGE("dlopen engine failed: %s",dlerror());return false;}
 attachFn=(Attach)dlsym(lib,"zke_attach_surface");
 renderFn=(Render)dlsym(lib,"zke_render_surface");
 touchFn=(Touch)dlsym(lib,"zke_surface_touch");
 detachFn=(Detach)dlsym(lib,"zke_detach_surface");
 if(!attachFn||!renderFn||!touchFn||!detachFn){LOGE("engine API symbols missing");return false;}
 return true;
}
}
extern "C" JNIEXPORT jboolean JNICALL Java_com_zako_overlay_NativeBridge_attach(JNIEnv* e,jclass,jobject s){
 std::lock_guard<std::mutex> g(m); if(!load())return JNI_FALSE; return attachFn(e,s)?JNI_TRUE:JNI_FALSE;
}
extern "C" JNIEXPORT void JNICALL Java_com_zako_overlay_NativeBridge_render(JNIEnv*,jclass,jfloat dt){
 std::lock_guard<std::mutex> g(m); if(load())renderFn(dt);
}
extern "C" JNIEXPORT void JNICALL Java_com_zako_overlay_NativeBridge_touch(JNIEnv*,jclass,jfloat x,jfloat y,jint a,jint p){
 std::lock_guard<std::mutex> g(m); if(load())touchFn(x,y,a,p);
}
extern "C" JNIEXPORT void JNICALL Java_com_zako_overlay_NativeBridge_detach(JNIEnv*,jclass){
 std::lock_guard<std::mutex> g(m); if(detachFn)detachFn();
}
