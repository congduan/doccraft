// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_CRYPTO_MD5_H_
#define SRC_CRYPTO_MD5_H_

#include <array>
#include <cstdint>
#include <span>

namespace doccraft::crypto {
std::array<uint8_t, 16> Md5(std::span<const uint8_t> input);
}  // namespace doccraft::crypto
#endif  // SRC_CRYPTO_MD5_H_
