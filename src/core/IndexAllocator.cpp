#include "core/IndexAllocator.h"

#include <cassert>

void IndexAllocator::Reset(uint32_t capacity) {
    m_capacity = capacity;
    m_next = 0;
    m_allocated = 0;
    m_free.clear();
    m_pending.clear();
    m_live.assign(capacity, false);
}

uint32_t IndexAllocator::Allocate() {
    uint32_t index;
    if (!m_free.empty()) {
        index = m_free.back();
        m_free.pop_back();
    } else if (m_next < m_capacity) {
        index = m_next++;
    } else {
        return kInvalid;
    }
    m_live[index] = true;
    ++m_allocated;
    return index;
}

void IndexAllocator::Free(uint32_t index, uint64_t retireFenceValue) {
    assert(index < m_capacity && m_live[index] && "freeing an index that is not allocated");
    m_live[index] = false;
    // Fence values only grow, so the pending list stays sorted.
    assert(m_pending.empty() || m_pending.back().fenceValue <= retireFenceValue);
    m_pending.push_back({index, retireFenceValue});
}

void IndexAllocator::Reclaim(uint64_t completedFenceValue) {
    while (!m_pending.empty() && m_pending.front().fenceValue <= completedFenceValue) {
        m_free.push_back(m_pending.front().index);
        m_pending.pop_front();
        --m_allocated;
    }
}
