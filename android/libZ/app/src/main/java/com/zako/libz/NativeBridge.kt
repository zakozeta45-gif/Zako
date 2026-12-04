package com.zako.libz

object NativeBridge {
    init { System.loadLibrary("Z") }
    external fun nativeVersion(): String
}
