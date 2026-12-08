// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#include "doc/text.h"

#include <string>

#include "doc/format/internal.h"

namespace doccraft::doc {

// The CLX piece table has exactly one reader (doc::detail::ReadChars, shared
// with the formatted path). This is its plain-text projection, used by
// `inspect` and by the corpus text baseline.
std::expected<std::string, Error> ExtractText(std::span<const uint8_t> word,
                                              std::span<const uint8_t> table,
                                              const Fib& fib) {
  auto chars = detail::ReadChars(word, table, fib, fib.ccp_text);
  if (!chars)
    return std::unexpected(chars.error());
  std::string out;
  for (const auto& ch : *chars)
    out += ch.text();
  return out;
}

}  // namespace doccraft::doc
