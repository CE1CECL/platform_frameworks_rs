# LOCAL_UNINSTALLABLE_MODULE := true is used here to ensure that we are
# still building these modules, but without actually install it anywhere,
# as this is intended to be a VENDOR specific module.
# Use LOCAL_PROPRIETARY_MODULE := true to allow the module to be installed
# to /vendor or /system/vendor.
LOCAL_UNINSTALLABLE_MODULE := true
