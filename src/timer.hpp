#pragma once

#include <string>
#include <sstream>
#include <iostream>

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
};