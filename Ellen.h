/*
 * Original implementation by 0xB0y426
 * Available under https://raw.githubusercontent.com/0xB0y426/Ellen/44567d4c288566ef043d86d6bd8647c545b80042/ellen.hpp
 */

#pragma once

#include <chrono>
#include <cstdint>
#include <unistd.h>

static uint64_t xorshift64(uint64_t x) {
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 17;
    return x;
}

class Ellen {
  private:
    uint64_t state;

  public:
    uint64_t choice() { return this->rand() % 2; }

    Ellen() {
        state = std::chrono::high_resolution_clock::now()
                    .time_since_epoch()
                    .count() ^
                getpid() ^ 0xdeadbeef ^ 0xCAFEBEBE;
    }

    void seed(uint64_t s) {
        state = s;
        if (s == 0) {
            state = 0xdeadbeef;
        }
    }

    uint64_t rand() {
        state = xorshift64(state);
        return state;
    }
};
