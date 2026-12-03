package com.zako.overlay;
import android.view.Surface;
public final class NativeBridge {
  static { System.loadLibrary("zako_overlay_bridge"); }
  private NativeBridge() {}
  public static native boolean attach(Surface surface);
  public static native void render(float dt);
  public static native void touch(float x,float y,int action,int pointerId);
  public static native void detach();
  public static native String lastError();
}