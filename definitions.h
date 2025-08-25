#pragma once // Prevents the file from being included multiple times

// Defines the four states of a cache line
enum class State {
    Modified,
    Exclusive,
    Shared,
    Invalid
};

// Defines the operations that can occur on the bus
enum class BusOp {
    BusRd,      // Bus Read
    BusRdX,     // Bus Read Exclusive (for writing)
};