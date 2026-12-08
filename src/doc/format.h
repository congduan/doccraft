// Copyright 2026 The doccraft Authors. All Rights Reserved.
//
// SPDX-License-Identifier: MIT
//
// Full license text: see the LICENSE file in the repository root.

#ifndef SRC_DOC_FORMAT_H_
#define SRC_DOC_FORMAT_H_
#include <cstddef>
#include <cstdint>
#include <expected>
#include <limits>
#include <optional>
#include <span>
#include <vector>

#include "doc/fib.h"
#include "model/document.h"
namespace doccraft::doc {
inline constexpr size_t kMaxDocumentImageBytes = 256 * 1024 * 1024;
std::expected<model::Document, Error> ParseFormatted(
    std::span<const uint8_t> word, std::span<const uint8_t> table,
    const Fib& fib, std::span<const uint8_t> data = {});

std::expected<model::Image, Error> ReadInlinePicture(
    std::span<const uint8_t> data, uint32_t offset,
    size_t budget = std::numeric_limits<size_t>::max());

std::expected<model::Image, Error> ReadLegacyPicture(
    std::span<const uint8_t> word, uint32_t offset,
    size_t budget = std::numeric_limits<size_t>::max());

std::expected<model::Shape, Error> ReadInlineShape(
    std::span<const uint8_t> data, uint32_t offset,
    std::vector<std::string>* warnings = nullptr);

std::expected<std::optional<model::Image>, Error> ReadOlePresentation(
    std::span<const uint8_t> stream,
    size_t budget = std::numeric_limits<size_t>::max());

struct FloatingPicture {
  uint32_t cp = 0;
  model::Image image;
  std::optional<model::Shape> shape;
};
std::expected<std::vector<FloatingPicture>, Error> ReadFloatingPictures(
    std::span<const uint8_t> word, std::span<const uint8_t> table,
    const Fib& fib, std::vector<std::string>* warnings = nullptr);
}  // namespace doccraft::doc

#endif  // SRC_DOC_FORMAT_H_
