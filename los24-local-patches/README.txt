LineageOS 24.0 (Android 17, CP2A.260605.016) for Sony Xperia X Performance (dora) - kernel 4.19 port.

Repositories on https://github.com/sbot110:
- android_device_sony_dora          -> device/sony/dora            (branch: Lineageos-24.0)
- android_device_sony_tone-common   -> device/sony/tone-common     (branch: Lineageos-24.0)
- android_vendor_sony               -> vendor/sony                 (branch: Lineageos-24.0)
- android_hardware_sony_thermanager -> hardware/sony/thermanager   (branch: Lineageos-24.0)
- android_kernel_sony_msm8996       -> kernel/sony/msm8996-4.19    (branch: kernel-4.19-701905467803253630)

Reproduction steps on LineageOS 24.0 (lineage-24.0):
1. Copy local_manifests/*.xml into .repo/local_manifests/ before repo sync.
2. Apply all tracked git patches listed in modified-projects.tsv using git apply.
3. Build with: source build/envsetup.sh && breakfast dora && mka bacon
