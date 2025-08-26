#include "threadexecutionstate.hpp"


ThreadExecutionState::ThreadExecutionState(const int& state) :
    previous(0)
{
    previous = ::SetThreadExecutionState(state);

#ifdef DEBUG
    std::cout << "previous: " << previous << std::endl;
#endif
}

void
ThreadExecutionState::reset()
{
    if (previous != 0)
    {
        ::SetThreadExecutionState(previous);

        previous = 0;
    }
}

// void
// ThreadExecutionState::operator=(const int& state)
// {
//     previous = ::SetThreadExecutionState(state);
// }
