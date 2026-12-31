/*
 * SPDX-FileCopyrightText: 2016 The Android Open Source Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "android.hardware.ir-service.xiaomi_sdm660"

#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include "ConsumerIr.h"

using ::aidl::android::hardware::ir::ConsumerIr;

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    auto hal = ::ndk::SharedRefBase::make<ConsumerIr>();
    const std::string instance = std::string(ConsumerIr::descriptor) + "/default";
    CHECK_EQ(STATUS_OK, AServiceManager_addService(hal->asBinder().get(), instance.c_str()));

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;  // should not reach
}
