#pragma once
#include <map>
#include "definitions.h"

class Bus; 

struct CacheLine {
    State state = State::Invalid;
};

class Cache {
public:
    Cache(int id, Bus* bus);

    void cpu_read(unsigned long long address);
    void cpu_write(unsigned long long address);
    void snoop(BusOp op, unsigned long long address);
    int get_id() const;

    // Public members for easy aggregation of stats
    unsigned int invalidations = 0;
    unsigned int write_backs = 0;

private:
    int id;
    Bus* bus;
    std::map<unsigned long long, CacheLine> lines;
};