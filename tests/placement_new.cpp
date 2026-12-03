#include <catch2/catch.hpp>
#include <tl/expected.hpp>

namespace {
struct ConstValue {
  explicit ConstValue(int value = 0) : value(value) {}
  ~ConstValue() {}
  int value;
};

struct DeletedPlacementNew {
  explicit DeletedPlacementNew(int value) : value(value) {}
  ~DeletedPlacementNew() {}
  static void *operator new(std::size_t, void *) = delete;
  int value;
};
} // namespace

TEST_CASE("Construct const values from another expected", "[issues.77]") {
  tl::expected<ConstValue, int> source(tl::in_place, 42);
  tl::expected<const ConstValue, int> copied(source);
  REQUIRE(copied->value == 42);

  tl::expected<const ConstValue, int> moved(std::move(source));
  REQUIRE(moved->value == 42);
}

TEST_CASE("Use global placement new for stored values", "[issues.77]") {
  tl::expected<DeletedPlacementNew, int> source(tl::in_place, 42);
  auto copied = source;
  REQUIRE(copied->value == 42);

  auto moved = std::move(copied);
  REQUIRE(moved->value == 42);

  tl::expected<DeletedPlacementNew, int> assigned(tl::unexpect, 1);
  assigned = source;
  REQUIRE(assigned->value == 42);

  assigned = tl::make_unexpected(2);
  assigned = std::move(source);
  REQUIRE(assigned->value == 42);
}
