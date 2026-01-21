#include <thread>
#include <cassert>
#include <iostream>
#include <ostream>
#include <atomic>
#include "../include/jungle_jobs/spsc_ring.h"
#include "../src/Job.h"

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

static void inc_counter(void* p) {
    auto* c = static_cast<std::atomic<uint64_t>*>(p);
    c->fetch_add(1, std::memory_order_relaxed);
}

void job_two_threads_test() {
    spsc_ring::SPSCRing<Job> q;

    constexpr uint64_t N = 100'000;
    std::atomic<uint64_t> counter{0};

    std::thread producer([&] {
        for (uint64_t i = 0; i < N; ++i) {
            const Job j{&inc_counter, &counter};
            while (!q.enqueue(j)) {
                std::this_thread::yield();
            }
        }
    });

    std::thread consumer([&] {
        uint64_t executed = 0;
        Job j;

        while (executed < N) {
            if (q.dequeue(j)) {
                j.execute();
                ++executed;
            } else {
                std::this_thread::yield();
            }
        }
    });

    producer.join();
    consumer.join();

    assert(counter.load(std::memory_order_relaxed) == N);

    Job dummy;
    assert(!q.dequeue(dummy)); // queue should be empty
}

int main() {
    std::cout << "Starting single_thread_test..." << std::endl;
    single_thread_test();
    std::cout << "Starting two_threads_test..." << std::endl;
    two_threads_test();
    std::cout << "Starting job_two_threads_test..." << std::endl;
    job_two_threads_test();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}