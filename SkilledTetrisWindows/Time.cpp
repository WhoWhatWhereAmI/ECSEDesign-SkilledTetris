#include "Time.h"
#include <chrono>

unsigned long millis()
{
    static auto start = std::chrono::steady_clock::now();

    auto now = std::chrono::steady_clock::now();

    return (unsigned long)
        std::chrono::duration_cast<std::chrono::milliseconds>(
            now - start
        ).count();
}