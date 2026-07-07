#pragma once
#include <cinttypes>
#include <cstdint>
#include <cstdio>
#include <functional>

static void print_binary(const char *suffix, uint64_t n) {
    for (int i = sizeof(n) * 8 - 1; i >= 0; i--) {
        printf("%lu", (n >> i) & 1);
    }

    printf("\n");
}

using rng = std::function<uint64_t(void)>;
static int example(rng func) {
    uint64_t a = func();
    uint64_t b = func();

#define X_TABLE                                                                \
    X(a)                                                                       \
    X(b)

#define X(val)                                                                 \
    printf("\n====== VALUE " #val " ======\n\n");                              \
    printf("Hex: %" PRIx64 "\n", (val));                                       \
    printf("Integer: %" PRIu64 "\n", (val));                                   \
    print_binary("Binary: ", (val));

    X_TABLE

#undef X

    return 0;
}
