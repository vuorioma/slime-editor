#include "core/IndexAllocator.h"

#include <doctest/doctest.h>

TEST_CASE("allocates every index once, then reports full") {
    IndexAllocator allocator(3);
    CHECK(allocator.Allocate() == 0);
    CHECK(allocator.Allocate() == 1);
    CHECK(allocator.Allocate() == 2);
    CHECK(allocator.Allocate() == IndexAllocator::kInvalid);
    CHECK(allocator.AllocatedCount() == 3);
}

TEST_CASE("freed index is not reused before its fence completes") {
    IndexAllocator allocator(2);
    uint32_t a = allocator.Allocate();
    allocator.Allocate();
    allocator.Free(a, 5);

    allocator.Reclaim(4);
    CHECK(allocator.Allocate() == IndexAllocator::kInvalid);
    CHECK(allocator.AllocatedCount() == 2);

    allocator.Reclaim(5);
    CHECK(allocator.AllocatedCount() == 1);
    CHECK(allocator.Allocate() == a);
}

TEST_CASE("reclaim stops at the first pending index that is still in flight") {
    IndexAllocator allocator(4);
    for (int i = 0; i < 4; ++i) allocator.Allocate();
    allocator.Free(0, 1);
    allocator.Free(1, 2);
    allocator.Free(2, 3);

    allocator.Reclaim(2);
    CHECK(allocator.AllocatedCount() == 2);
    uint32_t first = allocator.Allocate();
    uint32_t second = allocator.Allocate();
    CHECK(((first == 0 && second == 1) || (first == 1 && second == 0)));
    CHECK(allocator.Allocate() == IndexAllocator::kInvalid);
}

TEST_CASE("reset forgets every allocation") {
    IndexAllocator allocator(2);
    allocator.Allocate();
    allocator.Free(0, 1);
    allocator.Reset(2);
    CHECK(allocator.AllocatedCount() == 0);
    CHECK(allocator.Allocate() == 0);
}
