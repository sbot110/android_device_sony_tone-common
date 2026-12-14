#include <dlfcn.h>
#include <hidl/HidlTransportSupport.h>
#include <hidl/Static.h>
#include <mutex>

namespace android {
namespace hardware {

namespace {

template <typename MapT>
void copyMap(const char* symName, MapT& dst) {
    auto* srcPtr = reinterpret_cast<details::DoNotDestruct<MapT>*>(dlsym(RTLD_DEFAULT, symName));
    if (!srcPtr) return;

    MapT& src = srcPtr->get();
    auto srcLock = src.lock();
    auto dstLock = dst.lock();
    for (const auto& entry : src) {
        dst.setLocked(entry.first, entry.second);
    }
}

void syncConstructorMaps() {
    static std::once_flag synced;
    std::call_once(synced, []() {
        copyMap("_ZN7android8hardware7details17gBnConstructorMapE",
                details::getBnConstructorMap());
        copyMap("_ZN7android8hardware7details17gBsConstructorMapE",
                details::getBsConstructorMap());
    });
}

}  // namespace

void configureRpcThreadpool(size_t maxThreads, bool callerWillJoin) {
    // Mirror registrations populated by libhidlbase_shim legacy globals into
    // Android 15 libhidlbase's getBnConstructorMap()/getBsConstructorMap().
    syncConstructorMaps();

    using Fn = void (*)(size_t, bool);
    static Fn realFn =
            reinterpret_cast<Fn>(dlsym(RTLD_NEXT, "_ZN7android8hardware22configureRpcThreadpoolEmb"));
    if (realFn) {
        realFn(maxThreads, callerWillJoin);
    }
}

}  // namespace hardware
}  // namespace android
