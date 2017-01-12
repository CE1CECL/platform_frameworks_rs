# Only build our tests if we doing a top-level build. Do not build the
# tests if we are just doing an mm or mmm in frameworks/rs.

# TODO(jeanluc) Do we want still these two restrictions?
ifeq (,$(ONE_SHOT_MAKEFILE))

ifneq (true,$(TARGET_BUILD_PDK))
include $(call all-subdir-makefiles)
endif

endif
