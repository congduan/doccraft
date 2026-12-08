// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_BASE_CHARSET_H_
#define SRC_BASE_CHARSET_H_

#include <cstddef>
#include <cstdint>
#include <string>

#include "base/binary.h"

namespace doccraft::base {

// Compressed ("8-bit") pieces in [MS-DOC] §2.4.1 are encoded in the document's
// ANSI code page, which FibBase.lid selects. These helpers keep that mapping
// and the decoding in one place: no layer below the writer may assume 1252.

// Default ANSI code page used when the LID is unknown or zero.
inline constexpr uint32_t kDefaultCodepage = 1252;

// Maps a Windows LID (FibBase.lid, [MS-DOC] §2.5.1) to its ANSI code page.
uint32_t CodepageForLid(uint16_t lid);

// True when this build can decode `codepage`: always for 1252 (the built-in
// table), and for the other ANSI pages only when the platform decoder of this
// build knows them - iconv on POSIX, MultiByteToWideChar on Windows. A
// WebAssembly build has neither and reports false for everything but 1252.
bool SupportsCodepage(uint32_t codepage);

// Decodes the character at the start of `in` (UTF-8 output appended to `out`).
// Returns the number of input bytes consumed, or 0 when the bytes are not a
// valid character in `codepage` (the caller then emits U+FFFD and skips one).
size_t DecodeAnsiChar(uint32_t codepage, Bytes in, std::string& out);

}  // namespace doccraft::base

#endif  // SRC_BASE_CHARSET_H_
