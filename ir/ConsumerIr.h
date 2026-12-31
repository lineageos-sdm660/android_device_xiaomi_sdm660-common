/*
 * SPDX-FileCopyrightText: 2016 The Android Open Source Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/android/hardware/ir/BnConsumerIr.h>
#include <hardware/consumerir.h>

namespace aidl {
namespace android {
namespace hardware {
namespace ir {

class ConsumerIr : public BnConsumerIr {
  public:
    ConsumerIr();
    ~ConsumerIr();

    ::ndk::ScopedAStatus getCarrierFreqs(std::vector<ConsumerIrFreqRange>* _aidl_return) override;
    ::ndk::ScopedAStatus transmit(int32_t carrierFreqHz,
                                  const std::vector<int32_t>& pattern) override;

  private:
    consumerir_device_t* mDevice = nullptr;
};

}  // namespace ir
}  // namespace hardware
}  // namespace android
}  // namespace aidl
