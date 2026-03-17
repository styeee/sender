#pragma once
#include <thread>

#include "meas.h"

class saver
{
    std::thread th;
    table& self;
public:
    saver(table& self)
    :
        self(self)
    {
        while(true)
            self.save(self.name().c_str());
    }
};
