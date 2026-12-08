// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_CRYPTO_RC4_H_
#define SRC_CRYPTO_RC4_H_

#include <cstdint>
#include <span>

namespace doccraft::crypto {

class Rc4 {
 public:
  explicit Rc4(std::span<const uint8_t> key);
  void Xor(std::span<uint8_t> data);

 private:
  uint8_t state_[256] = {};
  uint8_t i_ = 0;
  uint8_t j_ = 0;
};

}  // namespace doccraft::crypto
#endif  // SRC_CRYPTO_RC4_H_
