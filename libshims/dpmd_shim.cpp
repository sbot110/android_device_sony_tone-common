#include <hwbinder/ProcessState.h>

namespace android {
namespace hardware {

sp<ProcessState> ProcessState::initWithMmapSize(size_t /*mmapSize*/) {
    // Legacy dpmd calls initWithMmapSize(0x2000) after hwbinder ProcessState
    // was already initialized with DEFAULT_BINDER_VM_SIZE; return existing state.
    return ProcessState::self();
}

}  // namespace hardware
}  // namespace android
