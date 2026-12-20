LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE := AIPedController
LOCAL_SRC_FILES := main.cpp
LOCAL_LDLIBS := -llog
LOCAL_C_INCLUDES := $(LOCAL_PATH)

# Jika kamu pakai aml-psdk, sesuaikan path-nya
# LOCAL_C_INCLUDES += $(LOCAL_PATH)/../aml-psdk

include $(BUILD_SHARED_LIBRARY)
