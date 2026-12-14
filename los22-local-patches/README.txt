LineageOS 22.2 (Android 15) for Sony Xperia X Performance (dora) - step144 reproduction snapshot.

Repositories on https://github.com/sbot110:
- android_device_sony_dora          -> device/sony/dora            (branch: Lineageos-22.2)
- android_device_sony_tone-common   -> device/sony/tone-common     (branch: Lineageos-22.2)
- android_vendor_sony               -> vendor/sony                 (branch: Lineageos-22.2)
- android_hardware_sony_thermanager -> hardware/sony/thermanager   (branch: Lineageos-22.2)
- android_kernel_sony_msm8996       -> kernel/sony/msm8996-4.19    (branch: kernel-4.19-701905467803253630)
  (Note: device/sony/dora/BoardConfig.mk uses TARGET_FORCE_PREBUILT_KERNEL=true with
   device/sony/dora/prebuilt/kernel419/Image.gz-dtb, which matches the tip of
   branch kernel-4.19-701905467803253630 built with tone_dora_defconfig.)

Additional setup to reproduce a full build on LineageOS 22.2:
1. Place local_manifests/*.xml into .repo/local_manifests/ before repo sync.
2. Apply all tracked git patches listed in modified-projects.tsv:
   Check each project HEAD matches the recorded SHA in modified-projects.tsv,
   then run `git apply --check <patch>` and `git apply <patch>`.
3. Build with: source build/envsetup.sh && breakfast dora && mka bacon
