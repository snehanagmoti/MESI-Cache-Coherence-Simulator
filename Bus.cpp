#include "Bus.h"
#include "Cache.h"
#include <iostream>
#include <iomanip>

void Bus::add_cache(Cache* cache) {
    connected_caches.push_back(cache);
}

void Bus::broadcast(int source_id, BusOp op, unsigned long long address) {
    // Increment counters based on the operation
    if (op == BusOp::BusRd) {
        bus_reads++;
    } else if (op == BusOp::BusRdX) {
        bus_read_exclusives++;
    }

    for (Cache* cache : connected_caches) {
        if (cache->get_id() != source_id) {
            cache->snoop(op, address);
        }
    }
}

void Bus::print_stats() const {
    std::cout << "Bus Reads (BusRd):      " << bus_reads << std::endl;
    std::cout << "Bus Read Exclusives (BusRdX): " << bus_read_exclusives << std::endl;
}