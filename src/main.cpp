#include <cstdlib>
#include <iostream>
#include <functional>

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

    ThreadExecutionState
        es = ThreadExecution::Continuous
        | ThreadExecution::SystemRequired
           | ThreadExecution::DisplayRequired
        | ThreadExecution::AwayModeRequired;

    timer.ontick = [&es](Timer* t)
        {
            ::keybd_event(VK_F16, 0, KEYEVENTF_EXTENDEDKEY, 0);

            return true;
        };

    while (true) {
        ::SleepEx(INFINITE, true);
    }

    timer.stop();

    return EXIT_SUCCESS;
}