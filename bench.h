#pragma once

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <inttypes.h>

class Bench {
  public:
    using rng = std::function<uint64_t(void)>;

    static void bench(uint64_t rounds, rng func) {
        uint64_t sum = 0;
        auto start = std::chrono::high_resolution_clock::now();

        for (uint64_t i = 0; i < rounds; i++) {
            sum ^= func();
        }

        auto end = std::chrono::high_resolution_clock::now();

        double seconds = std::chrono::duration<double>(end - start).count();
        double bytes = rounds * sizeof(uint64_t);

        printf("\nRNG Benchmark\n\n");
        printf("checksum: %" PRIx64 "\n", sum);
        printf("rounds: %" PRIu64 "\n", rounds);
        printf("time: %.5f s\n", seconds);
        printf("throughput: %.5f GB/s\n\n", bytes / seconds / 1e9);
    }
};
