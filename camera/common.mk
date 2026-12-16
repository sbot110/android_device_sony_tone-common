common_deps :=
kernel_includes :=
common_header_libraries :=

ifeq ($(TARGET_COMPILE_WITH_MSM_KERNEL),true)
    common_header_libraries += generated_kernel_headers
endif
