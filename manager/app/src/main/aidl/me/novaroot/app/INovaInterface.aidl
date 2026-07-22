// INovaInterface.aidl
package me.novaroot.app;

import android.content.pm.PackageInfo;
import rikka.parcelablelist.ParcelableListSlice;

interface INovaInterface {
    ParcelableListSlice<PackageInfo> getPackages(int flags);

    int[] getUserIds();
}
