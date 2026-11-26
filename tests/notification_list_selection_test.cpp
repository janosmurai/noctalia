#include "shell/control_center/tabs/notification_list_selection.h"
#include "tests/test_check.h"

#include <cstdint>
#include <optional>
#include <vector>

namespace sel = notification_list_selection;

int main() {
  // No selection yet: any move selects the first row.
  TEST_CHECK(sel::step(std::nullopt, 1, 3) == std::optional<std::size_t>{0});
  TEST_CHECK(sel::step(std::nullopt, -1, 3) == std::optional<std::size_t>{0});
  TEST_CHECK(!sel::step(std::nullopt, 1, 0).has_value());
  TEST_CHECK(!sel::step(std::optional<std::size_t>{2}, 1, 0).has_value());

  // Moves are clamped to the list bounds.
  TEST_CHECK(sel::step(std::optional<std::size_t>{0}, 1, 3) == std::optional<std::size_t>{1});
  TEST_CHECK(sel::step(std::optional<std::size_t>{2}, 1, 3) == std::optional<std::size_t>{2});
  TEST_CHECK(sel::step(std::optional<std::size_t>{0}, -1, 3) == std::optional<std::size_t>{0});
  TEST_CHECK(sel::step(std::optional<std::size_t>{1}, -100, 3) == std::optional<std::size_t>{0});
  TEST_CHECK(sel::step(std::optional<std::size_t>{1}, 100, 3) == std::optional<std::size_t>{2});
  // A stale index past the end is clamped before moving.
  TEST_CHECK(sel::step(std::optional<std::size_t>{9}, -1, 3) == std::optional<std::size_t>{1});

  const std::vector<std::uint64_t> keys{10, 20, 30};
  // The selected key is followed when rows move.
  TEST_CHECK(sel::reconcile(keys, 30, 0) == std::optional<std::size_t>{2});
  // A vanished key keeps the position, clamped to the new length.
  TEST_CHECK(sel::reconcile(keys, 99, 1) == std::optional<std::size_t>{1});
  TEST_CHECK(sel::reconcile(keys, 99, 7) == std::optional<std::size_t>{2});
  TEST_CHECK(!sel::reconcile(std::vector<std::uint64_t>{}, 10, 0).has_value());
  return 0;
}
