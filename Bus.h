#pragma once
#include <vector>
#include "definitions.h"

class Cache; 

class Bus {
public:
    void add_cache(Cache* cache);
    void broadcast(int source_id, BusOp op, unsigned long long address);
    
    // New method to print bus statistics
    void print_stats() const;

private:
    std::vector<Cache*> connected_caches;
    
    // Counters for bus traffic
    unsigned int bus_reads = 0;
    unsigned int bus_read_exclusives = 0;
};