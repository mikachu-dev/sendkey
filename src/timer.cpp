#include "timer.hpp"

static
std::string
GetLastErrorMessage()
{
    DWORD err = ::GetLastError();

    std::ostringstream os;

    os << err;

    return os.str();
}

static
void
CALLBACK onTick(LPVOID arg,
                DWORD timerLow,
                DWORD timerHigh)
{
    Timer* timer = (Timer*)arg;

#ifdef DEBUG
    std::cout << "tick" << std::endl;
#endif

    if (timer->ontick != nullptr)
    {
        if (!timer->ontick(timer))
        {
            timer->stop();
        }
    }
}

Timer::Timer() :
    hTimer(nullptr),
    tick(10000),
    ontick(nullptr)
{
    hTimer = ::CreateWaitableTimer(
        nullptr, // security attributes
        true,    // manual reset
        nullptr  // timer name
    );

#ifdef DEBUG
    std::cout << "open" << std::endl;
#endif
}

Timer::~Timer()
{
    stop();

    if (hTimer != nullptr)
    {
#ifdef DEBUG
        std::cout << "close" << std::endl;
#endif
        ::CloseHandle(hTimer);
    }
}

void
Timer::setTick(unsigned int ms)
{
    tick = ms;
}

bool
Timer::start()
{
    return start(0);
}

bool
Timer::start(unsigned int ms)
{
    if (hTimer == nullptr)
    {
        return false;
    }

    if (ms > 0)
    {
        ::SleepEx(ms, true);
    }

    __int64 signalAt = -1;
    LARGE_INTEGER due = { 0 };
    due.LowPart = signalAt & 0xFFFFFFFF;
    due.HighPart = signalAt >> 32;

    bool result = ::SetWaitableTimer(
        hTimer,
        &due,   // when the time will be signalled
        tick,   // interval
        onTick, // callback
        this,   // callback argument
        true    // restore a suspended state
    );

    if (!result)
    {
        return false;
    }

#ifdef DEBUG
    std::cout << "start" << std::endl;
#endif

    return true;
}

void
Timer::stop()
{
    if (hTimer != nullptr)
    {
#ifdef DEBUG
        std::cout << "stop" << std::endl;
#endif

        ::CancelWaitableTimer(hTimer);
    }
}