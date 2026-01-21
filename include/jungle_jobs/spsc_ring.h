//
// Created by bobok on 19/01/2026.
//

#ifndef JUNGLE_JOBS_SPSC_RING_H
#define JUNGLE_JOBS_SPSC_RING_H
#include <atomic>
#include <vector>

namespace spsc_ring {
    constexpr auto RING_SIZE = 16;

    template<typename T>
    class SPSCRing {
        std::atomic<std::size_t> tail, head;
        std::vector<T> buffer;

    public:
        SPSCRing() {
            buffer.resize(RING_SIZE);

            tail.store(0, std::memory_order::memory_order_relaxed);
            head.store(0, std::memory_order::memory_order_relaxed);
        }

        bool enqueue(T item) {
            const auto h = head.load(std::memory_order::memory_order_acquire);
            const auto t = tail.load(std::memory_order::memory_order_relaxed);

            const auto t_next = t + 1 == RING_SIZE ? 0 : t + 1;

            if (h == t_next) {
                return false;
            }

            buffer[t] = item;
            tail.store(t_next, std::memory_order::memory_order_relaxed);

            return true;
        }

        bool dequeue(T &out) noexcept {
            const auto t = tail.load(std::memory_order::memory_order_acquire);
            const auto h = head.load(std::memory_order::memory_order_relaxed);

            if (t == h) {
                return false;
            }

            out = buffer[h];
            head.store(h + 1 == RING_SIZE ? 0 : h + 1, std::memory_order::memory_order_release);

            return true;
        }
    };
}


#endif //JUNGLE_JOBS_SPSC_RING_H
