#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

// Pure index math behind keyboard selection in the notifications tab, kept separate so it can be unit tested.
namespace notification_list_selection {

  // Index after moving `delta` rows from `current`. With no current selection, any move selects the first row.
  // The result is clamped to the list; an empty list has no selection.
  [[nodiscard]] inline std::optional<std::size_t>
  step(std::optional<std::size_t> current, std::ptrdiff_t delta, std::size_t count) {
    if (count == 0) {
      return std::nullopt;
    }
    if (!current.has_value()) {
      return std::size_t{0};
    }
    const auto last = static_cast<std::ptrdiff_t>(count - 1);
    const auto from = std::min(static_cast<std::ptrdiff_t>(*current), last);
    return static_cast<std::size_t>(std::clamp(from + delta, std::ptrdiff_t{0}, last));
  }

  // Index of the selected row after the list changed. The row is found by its stable key; when it is gone
  // (removed, or folded into a group) the selection stays at the same position, clamped to the new length.
  [[nodiscard]] inline std::optional<std::size_t>
  reconcile(std::span<const std::uint64_t> keys, std::uint64_t selectedKey, std::size_t indexHint) {
    if (keys.empty()) {
      return std::nullopt;
    }
    if (const auto it = std::ranges::find(keys, selectedKey); it != keys.end()) {
      return static_cast<std::size_t>(it - keys.begin());
    }
    return std::min(indexHint, keys.size() - 1);
  }

} // namespace notification_list_selection
