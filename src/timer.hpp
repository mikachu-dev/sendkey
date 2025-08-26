#pragma once

#include <string>
#include <sstream>
#include <iostream>
#include <functional>

#include "windows.h"

class Timer
{
private:
    HANDLE hTimer;
    unsigned int tick;

public:
    Timer();
    ~Timer();

    void setTick(unsigned int ms);
    bool start();
    bool start(unsigned int ms);
    void stop();
    std::function<bool(Timer*)> ontick;
};