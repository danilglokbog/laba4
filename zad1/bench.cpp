#include <benchmark/benchmark.h>
#include <sstream>
#include <iostream>
#include "../zad1/utils.h"
#include "../zad1/mutex.h"
#include "../zad1/semaphore.h"
#include "../zad1/spinlock.h"
#include "../zad1/spinwait.h"
#include "../zad1/monitor.h"
#include "../zad1/barrier.h"
#include "../zad1/notprem.h"

using namespace std;

class OutputDisabler {
    streambuf* originalCoutBuffer;
    stringstream bufferStream;
public:
    OutputDisabler() : originalCoutBuffer(std::cout.rdbuf()) {
        cout.rdbuf(bufferStream.rdbuf());
    }
    ~OutputDisabler() {
        cout.rdbuf(originalCoutBuffer);
    }
};

static void benchmarkMutex(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testMutex(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkMutex)->Args({1, 50})->Args({2,50})->Args({3,50});

static void benchmarkSpinlock(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testSpinlock(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkSpinlock)->Args({1,50})->Args({2,50})->Args({3,50});

static void benchmarkSpinWait(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testSpinwait(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkSpinWait)->Args({1,50})->Args({2,50})->Args({3,50});

static void benchmarkSemaphore(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testSemaphore(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkSemaphore)->Args({1,50})->Args({2,50})->Args({3,50});

static void benchmarkMonitor(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testMonitor(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkMonitor)->Args({1,50})->Args({2,50})->Args({3,50});

static void benchmarkBarrier(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testBarrier(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkBarrier)->Args({1,50})->Args({2,50})->Args({3,50});

static void benchmarkRaceNoSync(benchmark::State& state) {
    for (auto _ : state) {
        OutputDisabler outputDisabler;
        testWithoutPremitive(state.range(0), state.range(1));
    }
}
BENCHMARK(benchmarkRaceNoSync)->Args({1,50})->Args({2,50})->Args({3,50});

BENCHMARK_MAIN();