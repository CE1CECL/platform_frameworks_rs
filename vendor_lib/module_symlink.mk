# Create symlinks for legacy devices

include frameworks/rs/vendor_lib/module_suffix.mk

LOCAL_POST_INSTALL_CMD := $(hide) \
	ln -sf /system/bin/bcc $(TARGET_OUT_VENDOR)/bin/bcc$(rs_vendor_suffix); \
	ln -sf /system/bin/ld.mc $(TARGET_OUT_VENDOR)/bin/ld.mc$(rs_vendor_suffix);

system_lib_path := /system/lib
vendor_lib_path := $(TARGET_OUT_VENDOR)/lib
LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libRS_internal.so $(vendor_lib_path)/libRS_internal$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libRSDriver.so $(vendor_lib_path)/libRSDriver$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libRSCpuRef.so $(vendor_lib_path)/libRSCpuRef$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libbcc.so $(vendor_lib_path)/libbcc$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libbcinfo.so $(vendor_lib_path)/libbcinfo$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libblas.so $(vendor_lib_path)/libblas$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libLLVM.so $(vendor_lib_path)/libLLVM$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libcompiler_rt.so $(vendor_lib_path)/libcompiler_rt$(rs_vendor_suffix).so;

LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libclcore.bc $(vendor_lib_path)/libclcore$(rs_vendor_suffix).bc; \
	ln -sf $(system_lib_path)/libclcore_debug.bc $(vendor_lib_path)/libclcore_debug$(rs_vendor_suffix).bc; \
	ln -sf $(system_lib_path)/libclcore_g.bc $(vendor_lib_path)/libclcore_g$(rs_vendor_suffix).bc; \
	ln -sf $(system_lib_path)/libclcore_neon.bc $(vendor_lib_path)/libclcore_neon$(rs_vendor_suffix).bc;

ifeq ($(TARGET_ARCH),x86)
LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libclcore_x86.bc $(vendor_lib_path)/libclcore_x86$(rs_vendor_suffix).bc;
endif

ifeq ($(TARGET_IS_64_BIT),true)
system_lib_path := /system/lib64
vendor_lib_path := $(TARGET_OUT_VENDOR)/lib64
LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libRS_internal.so $(vendor_lib_path)/libRS_internal$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libRSDriver.so $(vendor_lib_path)/libRSDriver$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libRSCpuRef.so $(vendor_lib_path)/libRSCpuRef$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libbcc.so $(vendor_lib_path)/libbcc$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libbcinfo.so $(vendor_lib_path)/libbcinfo$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libblas.so $(vendor_lib_path)/libblas$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libLLVM.so $(vendor_lib_path)/libLLVM$(rs_vendor_suffix).so; \
	ln -sf $(system_lib_path)/libcompiler_rt.so $(vendor_lib_path)/libcompiler_rt$(rs_vendor_suffix).so;

LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libclcore.bc $(vendor_lib_path)/libclcore$(rs_vendor_suffix).bc; \
	ln -sf $(system_lib_path)/libclcore_debug.bc $(vendor_lib_path)/libclcore_debug$(rs_vendor_suffix).bc; \
	ln -sf $(system_lib_path)/libclcore_g.bc $(vendor_lib_path)/libclcore_g$(rs_vendor_suffix).bc;

ifeq ($(TARGET_ARCH),x86_64)
LOCAL_POST_INSTALL_CMD += \
	ln -sf $(system_lib_path)/libclcore_x86.bc $(vendor_lib_path)/libclcore_x86$(rs_vendor_suffix).bc;
endif

endif
