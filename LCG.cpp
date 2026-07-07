#include "LCG.h"
#include "bench.h"
#include "example.h"
#include "stdout.h"
#include <array>
#include <cinttypes>
#include <cstdio>
#include <string>
#include <unistd.h>
#include <vector>

LCGInstance *LCGMul;
LCGInstance *LCGMix;

void init() {
    LCGMul = new LCGInstance(0x1A4B92C8F3D69421, 0xda942042e4dd58b5ULL, 0);
    LCGMix = new LCGInstance(0x1A4B92C8F3D69421, 6364136223846793005ULL,
                             1442695040888963407ULL);
}

int usage(char *argv0) {
    printf("LCG Implementation by hoWo"
           "\n"
           "Usage:\n\t%s <mode> <rng>"
           "\n\n"
           "\t<mode>:"
           "\n"
           "\t\t\tstdout\t- Fill the stdout with infinite data"
           "\n"
           "\t\t\tbench\t- Runs a throughput benchmark"
           "\n"
           "\t\t\texample\t- Show two examples of the algorithm"
           "\n"
           "\t<rng>:"
           "\n"
           "\t\t\tmul\t- Multiplicative LCG"
           "\n"
           "\t\t\tmix\t- Mixed LCG\n",
           argv0);

    return 0;
}

#define u64_spec "%" PRIu64 ""

int main(int argc, char *argv[]) {
    init();
    stdoutFiller::rng func = NULL;
    if (argc < 3)
        return usage(argv[0]);

    std::string mode = argv[1];
    if (mode != "stdout" && mode != "bench" && mode != "example")
        return usage(argv[0]);

    std::string rng = argv[2];
    if (rng != "mul" && rng != "mix")
        return usage(argv[0]);

    func = rng == "mul" ? [] { return LCGMul->next(); }
                        : [] { return LCGMix->next(); };

    if (mode == "stdout") {
        stdoutFiller::fill(func);
    } else if (mode == "bench") {
        Bench::bench((uint64_t)1 << 32, func);
    } else if (mode == "example") {
        example(func);
    }

    return 0;
}
