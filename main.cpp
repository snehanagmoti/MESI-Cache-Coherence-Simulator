#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

#include "Cache.h"
#include "Bus.h"

// This function is kept to print the final summary
void print_final_stats(Bus& bus, std::vector<Cache>& caches) {
    std::cout << std::setw(60) << std::setfill('-') << "" << std::setfill(' ') << std::endl;
    std::cout << "--- FINAL SIMULATION STATS ---" << std::endl;
    
    // Print bus-level stats
    bus.print_stats();

    // Aggregate and print cache-level stats
    unsigned int total_invalidations = 0;
    unsigned int total_write_backs = 0;
    for(const auto& cache : caches) {
        total_invalidations += cache.invalidations;
        total_write_backs += cache.write_backs;
    }
    std::cout << "Cache Invalidations:    " << total_invalidations << std::endl;
    std::cout << "Cache Write-Backs:      " << total_write_backs << std::endl;
    std::cout << std::setw(60) << std::setfill('-') << "" << std::setfill(' ') << std::endl;
}


int main() {
    const int NUM_PROCESSORS = 2;

    // --- System Setup ---
    Bus bus;
    std::vector<Cache> caches;
    for (int i = 0; i < NUM_PROCESSORS; ++i) {
        caches.emplace_back(i, &bus);
    }
    for (int i = 0; i < NUM_PROCESSORS; ++i) {
        bus.add_cache(&caches[i]);
    }

    // --- Instructions for the user ---
    std::cout << "MESI Simulator with Statistics Started." << std::endl;
    std::cout << "Enter instructions in the format: [Processor_ID] [r/w] [address_in_hex]" << std::endl;
    std::cout << "Example: 0 w 100" << std::endl;
    std::cout << "To demonstrate false sharing, use addresses on the same line (e.g., 0 w 100 and 1 w 104)." << std::endl;
    std::cout << "Type 'q' to quit and see the final statistics." << std::endl;

    // --- Interactive Simulation Loop ---
    std::string line;
    while (true) {
        std::cout << "\n> ";
        std::getline(std::cin, line);

        if (line == "q") {
            // When the user quits, print the stats
            print_final_stats(bus, caches);
            break;
        }

        std::stringstream ss(line);
        int processor_id;
        char type;
        unsigned long long address;

        // Parse the input line
        if (!(ss >> processor_id >> type >> std::hex >> address)) {
            std::cout << "Invalid input format. Please try again." << std::endl;
            continue;
        }
        
        // Validate input
        if (processor_id >= NUM_PROCESSORS || processor_id < 0) {
            std::cout << "Error: Invalid Processor ID." << std::endl;
            continue;
        }
        
        std::cout << "Instruction: P" << processor_id << " " << type << " " << std::hex << address << std::dec << std::endl;

        if (type == 'r') {
            caches[processor_id].cpu_read(address);
        } else if (type == 'w') {
            caches[processor_id].cpu_write(address);
        } else {
            std::cout << "Error: Invalid operation type '" << type << "'. Use 'r' or 'w'." << std::endl;
        }
    }

    std::cout << "Simulator finished." << std::endl;
    return 0;
}