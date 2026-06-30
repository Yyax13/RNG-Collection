#pragma once

#include <cstdint>

class LCGInstance {
  private:
    uint64_t seed = 0;
    const uint64_t a;
    const uint64_t c;

  public:
    LCGInstance(uint64_t s, uint64_t _a, uint64_t _c) : seed(s), a(_a), c(_c) {}
    inline uint64_t next() {
        seed = (a * seed + c);

        uint64_t z = seed ^ (seed >> 32);

        z ^= z >> 37;
        z *= 0xbf58476d1ce4e5b9ULL;
        z ^= z >> 19;

        return z;
    }
};
