#ifndef CHRONO_HPP
#define CHRONO_HPP

#include <chrono>

// Chrono measures elapsed time with nanosecond precision, which the assignment
// asks for ("the program will measure and print the time consumed, using
// nanoseconds precision"). It is not a data structure and it does no input or
// output: the caller decides what to print.
//
// steady_clock and not system_clock, because steady_clock never jumps backwards
// when the operating system corrects the wall clock.
class Chrono
{
    std::chrono::steady_clock::time_point startPoint;  // set by start()

public:
    Chrono();

    void start();               // (re)starts the measurement
    long long elapsedNanos();   // nanoseconds since the last start()
};

#endif // CHRONO_HPP
