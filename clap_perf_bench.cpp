/*
 * Minimal, standalone before/after benchmark harness for the maddy parser.
 *
 * Parses bench/benchmark_test.md a fixed number of times through
 * maddy::Parser and reports the total wall-clock time spent in the parse
 * loop as a single machine-parseable line:
 *
 *   PERF_TIME_SEC=<float seconds>
 *
 * This file is intentionally identical between the "before" and "after"
 * trees being compared -- only include/maddy/*.h differs between them.
 */
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "maddy/parser.h"

#ifndef CLAP_PERF_ITERATIONS
#define CLAP_PERF_ITERATIONS 1000
#endif

int main()
{
  static const std::string markdownFile =
    std::string(CURRENT_FILE_PATH) + "/bench/benchmark_test.md";
  std::stringstream buffer;

  {
    std::ifstream file(markdownFile);

    if (!file.good() || !file.is_open())
    {
      std::cout << "could not read file at " << markdownFile << std::endl;
      return 1;
    }

    buffer << file.rdbuf();
    file.close();
  }

  if (!buffer.good() || buffer.str().empty())
  {
    std::cout << "buffer is invalid" << std::endl;
    return 2;
  }

  const std::string markdownContent = buffer.str();
  std::shared_ptr<maddy::Parser> parser = std::make_shared<maddy::Parser>();

  // Warmup (not timed) to avoid measuring one-time allocator/cache effects.
  for (int i = 0; i < 10; ++i)
  {
    std::stringstream warmup(markdownContent);
    volatile size_t sz = parser->Parse(warmup).size();
    (void)sz;
  }

  const auto start = std::chrono::steady_clock::now();

  for (int i = 0; i < CLAP_PERF_ITERATIONS; ++i)
  {
    std::stringstream input(markdownContent);
    volatile size_t sz = parser->Parse(input).size();
    (void)sz;
  }

  const auto end = std::chrono::steady_clock::now();
  const double seconds =
    std::chrono::duration<double>(end - start).count();

  std::printf("PERF_TIME_SEC=%.6f\n", seconds);

  return 0;
}
