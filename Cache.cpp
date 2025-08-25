#include "Cache.h"
#include "Bus.h"
#include <iostream>

Cache::Cache(int id, Bus* bus) : id(id), bus(bus) {}

int Cache::get_id() const {
    return id;
}

void Cache::cpu_read(unsigned long long address) {
    auto it = lines.find(address);
    if (it == lines.end() || it->second.state == State::Invalid) {
        std::cout << "P" << id << ": Read Miss on " << std::hex << address << std::endl;
        bus->broadcast(id, BusOp::BusRd, address);
        lines[address].state = State::Shared;
    } else {
        std::cout << "P" << id << ": Read Hit on " << std::hex << address << std::endl;
    }
}

void Cache::cpu_write(unsigned long long address) {
    auto it = lines.find(address);
    if (it == lines.end() || it->second.state == State::Invalid) {
        std::cout << "P" << id << ": Write Miss on " << std::hex << address << std::endl;
        bus->broadcast(id, BusOp::BusRdX, address);
        lines[address].state = State::Modified;
    } else {
        switch (it->second.state) {
            case State::Modified:
                std::cout << "P" << id << ": Write Hit on " << std::hex << address << " (M)" << std::endl;
                break;
            case State::Exclusive:
                std::cout << "P" << id << ": Write Hit on " << std::hex << address << " (E). Changing to M." << std::endl;
                it->second.state = State::Modified;
                break;
            case State::Shared:
                std::cout << "P" << id << ": Write Hit on " << std::hex << address << " (S). Upgrading to M." << std::endl;
                bus->broadcast(id, BusOp::BusRdX, address);
                it->second.state = State::Modified;
                break;
            case State::Invalid: break; 
        }
    }
}

void Cache::snoop(BusOp op, unsigned long long address) {
    auto it = lines.find(address);
    if (it != lines.end() && it->second.state != State::Invalid) {
        switch (op) {
            case BusOp::BusRd:
                if (it->second.state == State::Modified) {
                    // Feature: Model Cache-to-Cache Transfer
                    std::cout << "  P" << id << ": Snoop Hit (M). Flushing and providing data via Cache-to-Cache Transfer." << std::endl;
                    write_backs++;
                    it->second.state = State::Shared;
                } else if (it->second.state == State::Exclusive) {
                    std::cout << "  P" << id << ": Snoop Hit (E). Changing to S." << std::endl;
                    it->second.state = State::Shared;
                }
                break;
            case BusOp::BusRdX:
                if (it->second.state == State::Modified) {
                    write_backs++;
                }
                std::cout << "  P" << id << ": Snoop Hit for BusRdX. Invalidating line " << std::hex << address << "." << std::endl;
                invalidations++;
                it->second.state = State::Invalid;
                break;
        }
    }
}