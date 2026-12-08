// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_DOC_TEXT_H_
#define SRC_DOC_TEXT_H_
#include <cstdint>
#include <expected>
#include <span>
#include <string>

#include "doc/fib.h"
namespace doccraft::doc {
std::expected<std::string, Error> ExtractText(std::span<const uint8_t> word,
                                              std::span<const uint8_t> table,
                                              const Fib& fib);
}

#endif  // SRC_DOC_TEXT_H_
