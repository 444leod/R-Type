#pragma once
#include <cstdlib>
#include <iostream>

#ifndef NDEBUG
#define ENGINE_ASSERT(condition, message)                                                                              \
    do {                                                                                                               \
        if (!(condition)) {                                                                                            \
            std::cerr << "[\033[1;31mASSERT FAILED\033[0m] " << message << "\n"                                        \
                      << "file: " << __FILE__ << "\n"                                                                  \
                      << "line: " << __LINE__ << "\n";                                                                 \
            std::abort();                                                                                              \
        }                                                                                                              \
    } while (false)
#else
#define ENGINE_ASSERT(condition, message)                                                                              \
    do {                                                                                                               \
        (void)(sizeof(condition));                                                                                     \
    } while (0)
#endif

#ifndef NDEBUG
#include <iostream>
// Debug Mode: Check condition, print if false, continue execution.
#define SAFE_ASSERT(condition, message)                                                                                \
    do {                                                                                                               \
        if (!(condition)) {                                                                                            \
            std::cerr << "\033[1;33m[SAFE ASSERT FAILED]\033[0m " << message << "\n\tFile: " << __FILE__               \
                      << "\n\tLine: " << __LINE__ << "\n\tCond: " << #condition << std::endl;                          \
        }                                                                                                              \
    } while (0)
#else
// Release Mode: Compile away completely.
#define SAFE_ASSERT(condition, message) ((void)0)
#endif