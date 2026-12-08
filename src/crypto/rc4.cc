// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#include "crypto/rc4.h"

#include <algorithm>
#include <cstddef>

namespace doccraft::crypto {

Rc4::Rc4(std::span<const uint8_t> key) {
  for (size_t n = 0; n < 256; ++n)
    state_[n] = static_cast<uint8_t>(n);
  if (key.empty())
    return;
  uint8_t j = 0;
  for (size_t n = 0; n < 256; ++n) {
    j = static_cast<uint8_t>(j + state_[n] + key[n % key.size()]);
    std::swap(state_[n], state_[j]);
  }
}

void Rc4::Xor(std::span<uint8_t> data) {
  for (uint8_t& byte : data) {
    i_ = static_cast<uint8_t>(i_ + 1);
    j_ = static_cast<uint8_t>(j_ + state_[i_]);
    std::swap(state_[i_], state_[j_]);
    byte ^= state_[static_cast<uint8_t>(state_[i_] + state_[j_])];
  }
}

}  // namespace doccraft::crypto
