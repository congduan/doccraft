// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_DOC_ENCRYPTION_H_
#define SRC_DOC_ENCRYPTION_H_

#include <cstdint>
#include <expected>
#include <span>
#include <string_view>

#include "doc/fib.h"

namespace doccraft::doc {

std::expected<std::string_view, Error> DetectRc4Type(
    std::span<const uint8_t> word, std::span<const uint8_t> table);

// Decrypts the three CFB streams in place and parses the resulting FIB.
std::expected<Fib, Error> DecryptRc4(std::span<uint8_t> word,
                                     std::span<uint8_t> table,
                                     std::span<uint8_t> data,
                                     std::string_view password);

std::expected<Fib, Error> DecryptXor(std::span<uint8_t> word,
                                     std::span<uint8_t> table,
                                     std::span<uint8_t> data,
                                     std::string_view password);

}  // namespace doccraft::doc
#endif  // SRC_DOC_ENCRYPTION_H_
