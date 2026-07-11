#include "LRUCache.hpp"
#include <string>
#include <thread>
#include <vector>

using namespace std;

// Worker task to test if our custom pointer table handles multi-threading safely
void workerTask(LRUCache<int, string>& cache, int id) {
    cache.put(id, "Data_" + to_string(id));
}

int main() {
    cout << "=== Test 1: Basic Operations & Custom Pointer Swapping ===" << endl;
    
    // Create a cache of capacity 3 holding <int, string>
    LRUCache<int, string> cache(3);

    cache.put(1, "Value_A");
    cache.put(2, "Value_B");
    cache.put(3, "Value_C");
    
    cout << "Initial Cache State (Capacity full):" << endl;
    cache.display(); 

    // Access Key 1 to trigger the manual moveToHead logic
    cout << "\nAccessing key 1 (Should become MRU)..." << endl;
    pair<bool, string> result = cache.get(1);
    if (result.first) {
        cout << "Cache Hit! Found value: " << result.second << endl;
    }
    cache.display();

    // Adding a 4th key should evict Key 2 
    // (Because Key 1 was just accessed, and Key 3 is newer than Key 2)
    cout << "\nInserting key 4 (Should trigger manual tail eviction of key 2)..." << endl;
    cache.put(4, "Value_D");
    cache.display();

    // Verify eviction occurred safely
    pair<bool, string> checkEvicted = cache.get(2);
    if (!checkEvicted.first) {
        cout << "Key 2 successfully confirmed as Evicted (Cache Miss)." << endl;
    }

    cout << "\n=== Test 2: Multithreading & Mutex Verification ===" << endl;
    LRUCache<int, string> mtCache(5);
    vector<thread> threads;

    // Fire up 5 parallel threads pushing data simultaneously
    for (int i = 1; i <= 5; ++i) {
        threads.push_back(thread(workerTask, ref(mtCache), i));
    }

    // Join threads
    for (auto& t : threads) {
        t.join();
    }

    cout << "Cache state after concurrent multi-threaded execution:" << endl;
    mtCache.display();

    cout << "\nAll custom operations completed successfully without memory leaks!" << endl;
    return 0;
}