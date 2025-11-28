#pragma once
#include <cstdlib>
#include <iostream>

#ifndef NDEBUG
#define ENGINE_ASSERT(condition, message)                                                                                                                                                                                                                      \
    do                                                                                                                                                                                                                                                         \
    {                                                                                                                                                                                                                                                          \
        if (!(condition))                                                                                                                                                                                                                                      \
        {                                                                                                                                                                                                                                                      \
            std::cerr << "[\033[1;31mASSERT FAILED\033[0m] " << message << "\n"                                                                                                                                                                                \
                      << "file: " << __FILE__ << "\n"                                                                                                                                                                                                          \
                      << "line: " << __LINE__ << "\n";                                                                                                                                                                                                         \
            std::abort();                                                                                                                                                                                                                                      \
        }                                                                                                                                                                                                                                                      \
    } while (false)
#else
#define ENGINE_ASSERT(condition, message)                                                                                                                                                                                                                      \
    do                                                                                                                                                                                                                                                         \
    {                                                                                                                                                                                                                                                          \
        (void)(sizeof(condition));                                                                                                                                                                                                                             \
    } while (0)
#endif