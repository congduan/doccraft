// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_DOCX_WRITER_RUN_H_
#define SRC_DOCX_WRITER_RUN_H_
#include <cstdint>
#include <string>

#include "model/document.h"
#include "third_party/pugixml/pugixml.hpp"
namespace doccraft::docx {

// Resolves a SttbfRMark index to its author name. `document` null, an empty
// table, or an out-of-range index (already warned about at parse time)
// degrades to the historical placeholder author "doccraft".
const std::string& RevisionAuthor(const model::Document* document, int index);

// Formats a [MS-DOC] 2.9.65 DTTM as the ISO-8601 UTC value used by @w:date
// on w:ins / w:del. A DTTM with a zero day or month (including all-zero)
// MUST be ignored and yields an empty string.
std::string RevisionDate(uint32_t dttm);

void RunPr(pugi::xml_node parent, const model::Run& run,
           const model::Document* document);

}  // namespace doccraft::docx

#endif  // SRC_DOCX_WRITER_RUN_H_
