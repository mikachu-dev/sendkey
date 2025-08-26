#pragma once

#include "windows.h"

class ThreadExecution
{
public:
    enum State
    {
        Continuous       = 0,
        SystemRequired,
        DisplayRequired,
        UserPresent      = 4,
        AwayModeRequired = 64,
    };
};

class ThreadExecutionState
{
public:
    ThreadExecutionState() = default;
    ThreadExecutionState& operator=(ThreadExecution::State& state);
};