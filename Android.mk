LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := jigglesa
LOCAL_SRC_FILES := main.cpp

# Jika kamu punya header AML (mis. mod.h) di folder include/ atau aml/,
# tambahkan path-nya di LOCAL_C_INCLUDES.
LOCAL_C_INCLUDES := $(LOCAL_PATH)

LOCAL_CFLAGS := -Wall -Wextra -fvisibility=hidden -O2
LOCAL_CPPFLAGS := -std=c++17

LOCAL_LDLIBS := -llog

include $(BUILD_SHARED_LIBRARY)
