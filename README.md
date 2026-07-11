# High-Performance Thread-Safe LRU Cache (STL-Free)

A custom, low-level implementation of a Least Recently Used (LRU) Cache in Modern C++ (C++17). This project avoids standard containers (`std::list`, `std::unordered_map`) to demonstrate manual memory management, explicit raw pointer manipulation, and concurrent systems programming.

##  Key Features
- **Custom Doubly Linked List:** Manually managed node linking (`prev`/`next` pointers) to achieve $O(1)$ structural updates.
- **Custom Lookup Table:** Implements fixed-bucket hashing with linear probing to handle key collisions safely without external library structures.
- **Thread-Safety:** Wrapped critical execution blocks with `std::lock_guard` and `std::mutex` to prevent data race conditions during concurrent accesses.
- **Memory Efficient:** Zero hidden black-box allocations. Outfitted with a rigorous deep destructor (`~LRUCache`) ensuring proper memory cleanup and no leaks.
- **Generic Design:** Full template parameter support (`template <typename K, typename V>`) allowing any data primitive or object type mapping.

##  Core Architecture
The system coordinates a manual doubly linked list and a custom hash lookup table to maintain strict algorithmic boundaries:
- **`get()`**: Retreives mapped elements in $O(1)$ and brings the node to the head (MRU boundary).
- **`put()`**: Inserts or updates elements in $O(1)$. When maximum capacity is reached, it dynamically evicts the tail node (LRU boundary).

### Prerequisites
- Modern GCC compiler (`g++`) supporting **C++17**.

### Instructions
1. Clone the repository or navigate to the source directory.
2. Compile the application using the following terminal flag configurations:
   ```bash
   g++ -std=c++17 main.cpp -o cache_sim.exe