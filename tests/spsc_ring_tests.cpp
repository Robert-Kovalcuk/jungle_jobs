#include <thread>
#include <assert.h>
#include <iostream>
#include <ostream>

#include "../include/jungle_jobs/spsc_ring.h"

void single_thread_test() {
    spsc_ring::SPSCRing<uint64_t> spsc;

    for (uint64_t i = 0; i < spsc_ring::RING_SIZE - 1; ++i) {
        assert(spsc.enqueue(i));
    }

    const auto enqueue_result = spsc.enqueue(11);
    assert(enqueue_result != true);

    uint64_t dequeue_result = 0;
    for (uint64_t i = 0; i < spsc_ring::RING_SIZE - 1; ++i) {
        assert(spsc.dequeue(dequeue_result));
    }
}

void two_threads_test() {
    spsc_ring::SPSCRing<uint64_t> spsc;

    constexpr uint64_t N = 100'000'000;

    std::thread producer([&]() {
        for (uint64_t i = 0; i < N; ++i) {
            while (!spsc.enqueue(i)) {
                std::this_thread::yield();
            }
        }
    });

    std::thread consumer([&]() {
        uint64_t expected = 0;
        uint64_t x = 0;

        while (expected < N) {
            if (spsc.dequeue(x)) {
                assert(x == expected);
                ++expected;
            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    // After consuming N items, the queue should be empty.
    uint64_t dummy = 0;
    assert(!spsc.dequeue(dummy));
}

int main() {
    single_thread_test();
    two_threads_test();

    return 0;
}