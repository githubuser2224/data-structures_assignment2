#include "Chrono.hpp"

// A new Chrono starts counting right away, so elapsedNanos() is always defined.
Chrono::Chrono()
{
    startPoint = std::chrono::steady_clock::now();
}

void Chrono::start()
{
    startPoint = std::chrono::steady_clock::now();
}

// The cast to nanoseconds is what gives us the precision required by the
// assignment. The real resolution depends on the machine, so every measurement
// is printed together with the number of elements it covers.
long long Chrono::elapsedNanos()
{
    std::chrono::steady_clock::time_point endPoint = std::chrono::steady_clock::now();
    std::chrono::nanoseconds elapsed =
        std::chrono::duration_cast<std::chrono::nanoseconds>(endPoint - startPoint);

    return (long long)elapsed.count();
}
