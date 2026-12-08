// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_DOC_FORMAT_FORMATTED_HELPERS_H_
#define SRC_DOC_FORMAT_FORMATTED_HELPERS_H_

#include <expected>
#include <string>
#include <utility>
#include <vector>

#include "doc/format/internal.h"

namespace doccraft::doc {

// One open complex field ([MS-DOC] §2.5.1 \x13 instruction \x14 result \x15).
enum class FieldMode {
  kPending,
  kHyperlink,  // rewritten as w:hyperlink, no fldChar remains
  kPage,       // rewritten as w:fldSimple
  kGeneric,    // w:fldChar begin/instrText/separate ... end
};

struct FieldFrame {
  std::string instruction;
  bool locked = false, dirty = false;
  bool in_instruction = true;
  FieldMode mode = FieldMode::kPending;
  std::string hyperlink;
  bool page = false;
};

// Reads the section descriptor PLC (SED) and the SEPX of each section. The
// result keeps the original SED index of every surviving section, because
// Word 6/95 header stories are stored in SED order even when an entry's CP is
// damaged and the section itself is dropped.
std::expected<detail::ParsedSections, Error> ReadSections(
    detail::Bytes word, detail::Bytes table, const Fib& fib,
    std::vector<std::string>* warnings = nullptr,
    detail::LegacySepxCorrections* corrected = nullptr);
void ApplyFieldInstruction(const std::string& instruction,
                           std::string* hyperlink, bool* page_field);
void ApplyParagraphSprms(model::Paragraph& para, const detail::FormatRange* pap,
                         detail::Bytes data);
std::expected<void, Error> FinishTableRow(model::Table& table,
                                          std::vector<model::Cell>& row,
                                          model::Paragraph& para,
                                          const detail::FormatRange* pap,
                                          detail::Bytes data,
                                          std::vector<std::string>* warnings);

}  // namespace doccraft::doc

#endif  // SRC_DOC_FORMAT_FORMATTED_HELPERS_H_
