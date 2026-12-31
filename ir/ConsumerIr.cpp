/*
 * SPDX-FileCopyrightText: 2016 The Android Open Source Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "ConsumerIrService.xiaomi_sdm660"

#include <android-base/logging.h>

#include <hardware/hardware.h>
#include <hardware/consumerir.h>

#include "ConsumerIr.h"

namespace aidl {
namespace android {
namespace hardware {
namespace ir {

typedef struct ir_device {
    const std::string name;
    const std::string device_path;
} ir_device_t;

const static ir_device_t devices[] = {
    {"lirc", "/dev/lirc0"},
    {"spi", "/dev/spidev7.1"},
};

ConsumerIr::ConsumerIr() {
    const hw_module_t *hw_module;
    int ret;

    for (auto& [name, device_path] : devices) {
        hw_module = NULL;
        ret = 0;

        if (access(device_path.c_str(), F_OK) == -1)
            continue;

        ret = hw_get_module_by_class(CONSUMERIR_HARDWARE_MODULE_ID, name.c_str(), &hw_module);
        if (ret != 0) {
            LOG(ERROR) << "hw_get_module " CONSUMERIR_HARDWARE_MODULE_ID " (class "
                       << name << ") failed: " << ret;
            continue;
        }
        ret = hw_module->methods->open(hw_module, CONSUMERIR_TRANSMITTER,
                (hw_device_t **) &mDevice);
        if (ret < 0) {
            LOG(ERROR) << "Can't open consumer IR transmitter (class " << name
                       << "), error: " << ret;
            mDevice = nullptr;
            continue;
        }
        break;
    }

    if (mDevice == nullptr) {
        LOG(FATAL) << "Could not find a working ConsumerIR HAL";
    }
}

ConsumerIr::~ConsumerIr() {
    if (mDevice == nullptr)
        return;

    mDevice->common.close((hw_device_t *) mDevice);
    mDevice = nullptr;
}

::ndk::ScopedAStatus ConsumerIr::getCarrierFreqs(std::vector<ConsumerIrFreqRange>* _aidl_return) {
    int32_t len = mDevice->get_num_carrier_freqs(mDevice);
    if (len < 0) {
        return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
    }

    std::vector<consumerir_freq_range_t> ranges(len);
    if (mDevice->get_carrier_freqs(mDevice, len, ranges.data()) < 0) {
        return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
    }

    _aidl_return->clear();
    for (const auto& range : ranges) {
        _aidl_return->push_back({.minHz = range.min, .maxHz = range.max});
    }

    return ::ndk::ScopedAStatus::ok();
}

::ndk::ScopedAStatus ConsumerIr::transmit(int32_t carrierFreqHz,
                                          const std::vector<int32_t>& pattern) {
    if (carrierFreqHz <= 0) {
        return ::ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }

    if (mDevice->transmit(mDevice, carrierFreqHz, pattern.data(), pattern.size()) != 0) {
        return ::ndk::ScopedAStatus::fromExceptionCode(EX_ILLEGAL_STATE);
    }

    return ::ndk::ScopedAStatus::ok();
}

}  // namespace ir
}  // namespace hardware
}  // namespace android
}  // namespace aidl
