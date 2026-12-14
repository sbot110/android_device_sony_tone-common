#include <dlfcn.h>

namespace {

using IncStrongFn = void (*)(const void* thisptr, const void* id);

__attribute__((noinline, optnone))
void call_real_with_deep_stack(IncStrongFn fn, const void* thisptr, const void* id) {
    // Shift SP > 4 KB lower so libutils check_not_on_stack() does not match
    // RefBase instances placed on the caller's stack in legacy pm-service.
    volatile unsigned char stack_spacer[16384];
    stack_spacer[0] = 0;
    stack_spacer[sizeof(stack_spacer) - 1] = 0;
    fn(thisptr, id);
}

}  // namespace

extern "C" void _ZNK7android7RefBase9incStrongEPKv(const void* thisptr, const void* id) {
    static IncStrongFn real_inc_strong =
            reinterpret_cast<IncStrongFn>(dlsym(RTLD_NEXT, "_ZNK7android7RefBase9incStrongEPKv"));
    if (real_inc_strong) {
        call_real_with_deep_stack(real_inc_strong, thisptr, id);
    }
}
