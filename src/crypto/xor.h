// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_CRYPTO_XOR_H_
#define SRC_CRYPTO_XOR_H_

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <string_view>

namespace doccraft::crypto {

struct XorKey {
  uint32_t verifier;
  std::array<uint8_t, 16> mask;
};

std::expected<XorKey, std::string_view> DeriveXorKey(std::string_view password);
void XorTransform(std::span<uint8_t> bytes, size_t plain_prefix,
                  const std::array<uint8_t, 16>& mask);

}  // namespace doccraft::crypto
#endif  // SRC_CRYPTO_XOR_H_
