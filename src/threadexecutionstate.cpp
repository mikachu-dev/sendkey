#include "threadexecutionstate.hpp"


ThreadExecutionState::ThreadExecutionState(const int& state) :
    previous(0)
{
    previous = ::SetThreadExecutionState(state);
}

ThreadExecutionState::~ThreadExecutionState()
{
    if (previous != 0)
    {
        ::SetThreadExecutionState(previous);
    }
}
