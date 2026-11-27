#pragma once

#include <cstdint>
#include <deque>
#include <vector>

// Hands out indices in [0, capacity). Freed indices go to a pending list tagged with a fence value
// and become reusable only once Reclaim() sees that value completed, so the GPU never reads a slot
// that has been overwritten while a frame using it is still in flight.
class IndexAllocator {
public:
    static constexpr uint32_t kInvalid = UINT32_MAX;

    explicit IndexAllocator(uint32_t capacity = 0) { Reset(capacity); }

    void Reset(uint32_t capacity);

    uint32_t Allocate();  // kInvalid when full
    void Free(uint32_t index, uint64_t retireFenceValue);
    void Reclaim(uint64_t completedFenceValue);

    uint32_t Capacity() const { return m_capacity; }
    uint32_t AllocatedCount() const { return m_allocated; }

private:
    struct Pending {
        uint32_t index;
        uint64_t fenceValue;
    };

    uint32_t m_capacity = 0;
    uint32_t m_next = 0;       // indices >= m_next have never been handed out
    uint32_t m_allocated = 0;  // includes pending indices
    std::vector<uint32_t> m_free;
    std::deque<Pending> m_pending;
    std::vector<bool> m_live;
};
