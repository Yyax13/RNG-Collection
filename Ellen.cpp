#include "Ellen.h"
#include "bench.h"
#include "example.h"
#include "stdout.h"
#include <cstdio>
#include <string>
#include <unistd.h>

Ellen *e = new Ellen();

int usage(char *argv0) {
    printf("Xorshift64 Implementation by 0xB0y426"
           "\n"
           "Usage:\n\t%s <mode>"
           "\n\n"
           "\t<mode>:"
           "\n"
           "\t\t\tstdout\t- Fill the stdout with infinite data"
           "\n"
           "\t\t\tbench\t- Runs a throughput benchmark"
           "\n"
           "\t\t\texample\t- Show two examples of the algorithm\n",
           argv0);

    return 0;
}

int main(int argc, char *argv[]) {
    stdoutFiller::rng func = NULL;
    if (argc < 2)
        return usage(argv[0]);

    std::string mode = argv[1];
    if (mode != "stdout" && mode != "bench" && mode != "example")
        return usage(argv[0]);

    func = [&] { return e->rand(); };

    if (mode == "stdout") {
        stdoutFiller::fill(func);
    } else if (mode == "bench") {
        Bench::bench((uint64_t)1 << 32, func);
    } else if (mode == "example") {
        example(func);
    }

    return 0;
}
