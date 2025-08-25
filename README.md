# MESI Cache Coherence Simulator

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS%20%7C%20Windows-orange.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

A C++ based, interactive command-line simulator for the MESI cache coherence protocol. This project models a snoopy-bus-based multiprocessor system to provide a deep, hands-on understanding of cache states, coherence traffic, and performance challenges in modern computer architecture.

## 🌟 Key Features

* **💻 Interactive Simulation:** Manually input memory read/write instructions from multiple processors in real-time to test specific scenarios and immediately see their impact on the cache states.
* **📈 Detailed Coherence Traffic Analysis:** The simulator tracks key performance metrics, including the number of bus reads, bus read-exclusives (writes/upgrades), and cache line invalidations.
* **📊 Final Statistics Report:** Upon quitting, a full summary report is generated, providing a quantitative analysis of the entire simulation session. This is crucial for comparing the efficiency of different workloads.
* **🚀 Advanced Protocol Modeling:**
    * **Cache-to-Cache Transfers:** Correctly models the optimization where a cache with a 'Modified' line directly serves data to another cache, reducing memory latency.
    * **False Sharing Demonstration:** The tool can be used to clearly illustrate the performance-killing effects of false sharing, a critical concept in parallel programming.

## 🧠 Core Concepts Demonstrated

This project showcases a practical understanding of fundamental computer architecture concepts, including:
* **MESI Protocol States:** (Modified, Exclusive, Shared, Invalid) and their state transitions.
* **Snoopy Bus Architecture:** Modeling how caches "snoop" on a shared bus to maintain coherence.
* **Write-Back Cache Policies:** Understanding how dirty cache lines are managed and written back to memory.
* **Cache Coherence Issues:** Practical demonstration of problems like invalidation storms and false sharing.

## ⚙️ Getting Started

### Prerequisites

* A C++ compiler that supports C++17 (e.g., GCC/g++, Clang, MSVC).
* Git for cloning the repository.

### Installation & Execution

1.  **Clone the repository:**
    ```sh
    git clone [https://github.com/YourUsername/mesi-simulator.git](https://github.com/YourUsername/mesi-simulator.git)
    cd mesi-simulator
    ```

2.  **Compile the project:**
    ```sh
    g++ main.cpp Bus.cpp Cache.cpp -o mesi_simulator -std=c++17
    ```

3.  **Run the simulator:**
    * On macOS or Linux:
        ```sh
        ./mesi_simulator
        ```
    * On Windows:
        ```sh
        mesi_simulator.exe
        ```

## 📝 How to Use

The simulator runs in an interactive loop. Enter commands in the following format:

`[Processor_ID] [Operation] [Memory_Address_in_Hex]`

* **Processor_ID:** The integer ID of the processor initiating the request (e.g., `0`, `1`).
* **Operation:** `r` for a memory read, `w` for a memory write.
* **Memory Address:** The hexadecimal address to access (e.g., `100`, `2A0`).

**Example Commands:**
* `0 w 100` (Processor 0 writes to address 0x100)
* `1 r 2A0` (Processor 1 reads from address 0x2A0)

Type `q` and press Enter to quit the simulation and view the final statistics report.

### Example: Demonstrating False Sharing

Here is a sample interaction showing how two processors writing to different addresses on the same cache line (`0x100` and `0x104`) cause the line to "ping-pong" between them, generating high bus traffic.

```
> 0 w 100
Instruction: P0 w 100
P0: Write Miss on 100

> 1 w 104
Instruction: P1 w 104
P1: Write Miss on 104
  P0: Snoop Hit for BusRdX. Invalidating line 104.

> 0 w 100
Instruction: P0 w 100
P0: Write Miss on 100
  P1: Snoop Hit for BusRdX. Invalidating line 100.

> q
------------------------------------------------------------
--- FINAL SIMULATION STATS ---
Bus Reads (BusRd):      0
Bus Read Exclusives (BusRdX): 3
Cache Invalidations:    2
Cache Write-Backs:      0
------------------------------------------------------------
Simulator finished.
```
