#include <cstdlib>
#include <iostream>

#include <windows.h>

#include "timer.hpp"
#include "threadexecutionstate.hpp"

int
main(int    argc,
    char** argv)
{
    Timer timer;

    HWND hwnd = ::GetForegroundWindow();

    timer.setTick(1000);

    if (!timer.start(5000))
    {
        std::cerr << "start error" << std::endl;

        return EXIT_FAILURE;
    }

    ThreadExecutionState es =
          ThreadExecution::Continuous
        | ThreadExecution::SystemRequired
        | ThreadExecution::AwayModeRequired;

    while (true) {
        ::SleepEx(INFINITE, true);
    }

    timer.stop();

    return EXIT_SUCCESS;
}