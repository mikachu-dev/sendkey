#include "threadexecutionstate.hpp"


ThreadExecutionState&
ThreadExecutionState::operator=(ThreadExecution::State& state)
{
    ::SetThreadExecutionState(ES_CONTINUOUS);

    return *this;
}