package me.novaroot.app.magica;

import android.app.ZygotePreload;
import android.content.pm.ApplicationInfo;
import android.util.Log;

import androidx.annotation.NonNull;

import java.io.File;

public class AppZygotePreload implements ZygotePreload {
    public static final String TAG = "NovaRootMagica";

    private static native void forkDontCareAndExecNovad(String novadPath, String packageName);

    @Override
    public void doPreload(@NonNull ApplicationInfo appInfo) {
        File f = new File(appInfo.nativeLibraryDir, "libnovad.so");
        try {
            System.loadLibrary("novaroot");
            Log.d(TAG, "executing magica ...");
            forkDontCareAndExecNovad(f.getAbsolutePath(), appInfo.packageName);
        } catch (Throwable t) {
            Log.e(TAG, "failed to late load", t);
        }
    }
}
