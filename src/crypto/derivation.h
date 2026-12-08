// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_CRYPTO_DERIVATION_H_
#define SRC_CRYPTO_DERIVATION_H_

#include <array>
#include <cstdint>
#include <expected>
#include <span>
#include <string_view>
#include <vector>

namespace doccraft::crypto {

std::expected<std::vector<uint8_t>, std::string_view> EncodePassword(
    std::string_view utf8_password);
std::expected<std::array<uint8_t, 20>, std::string_view> HashPassword(
    std::string_view utf8_password, std::span<const uint8_t, 16> salt);
std::vector<uint8_t> DeriveRc4Key(std::span<const uint8_t, 20> password_hash,
                                  uint32_t block, uint32_t key_bits);
std::array<uint8_t, 5> LegacyPasswordHash(
    std::span<const uint8_t> utf16_password, std::span<const uint8_t, 16> salt);
std::array<uint8_t, 16> DeriveLegacyRc4Key(
    std::span<const uint8_t, 5> password_hash, uint32_t block);

}  // namespace doccraft::crypto
#endif  // SRC_CRYPTO_DERIVATION_H_
