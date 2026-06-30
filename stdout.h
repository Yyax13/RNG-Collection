#pragma once

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <unistd.h>
#include <vector>

class stdoutFiller {
  public:
    using rng = std::function<uint64_t(void)>;

    static void fill(rng func) {
        constexpr uint64_t N = 1 << 26;
        uint64_t *buf = (uint64_t *)malloc(N * sizeof(uint64_t));

        while (true) {
            for (uint64_t i = 0; i < N; i++)
                buf[i] = func();

            write(STDOUT_FILENO, buf, N * sizeof(uint64_t));
        }
    }
};
