 #ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <iostream>
#include <mutex>
#include <utility>

using namespace std;

// Template-based node for our custom Doubly Linked List
template <typename K, typename V>
struct Node {
    K key;
    V value;
    Node* prev;
    Node* next;

    Node(K k, V v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

template <typename K, typename V>
class LRUCache {
private:
    int capacity;
    int currentSize;
    mutex mtx;

    // Dummy head and tail nodes to make pointer manipulation clean and avoid null checks
    Node<K, V>* head;
    Node<K, V>* tail;

    // A lightweight inner structural array/bucket structure simulating a basic hash table index
    // For absolute O(1) in a 2-day custom build, we use a basic structural array mapping or a direct pointer array.
    // To keep it highly generic without importing heavy STL structures, we manage dynamic node lookup arrays.
    struct KeyNodePair {
        K key;
        Node<K, V>* nodePtr;
        bool isActive = false;
    };
    
    KeyNodePair* internalTable;
    int tableCapacity;

    // Helper: Simple hash function to map keys to our internal table index
    int getHash(K key) {
        // Simple hash fallback for demo purposes; works seamlessly for integer keys
        return abs(static_cast<int>(key)) % tableCapacity;
    }

    // Custom List Helper: Add node right after the dummy head (Most Recently Used position)
    void addNodeToHead(Node<K, V>* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    // Custom List Helper: Remove an existing node from its current position in the linked list
    void removeNode(Node<K, V>* node) {
        Node<K, V>* pre = node->prev;
        Node<K, V>* nxt = node->next;
        pre->next = nxt;
        nxt->prev = pre;
    }

    // Custom List Helper: Move a node to the front (MRU)
    void moveToHead(Node<K, V>* node) {
        removeNode(node);
        addNodeToHead(node);
    }

    // Custom List Helper: Pop the last node before dummy tail (Least Recently Used)
    Node<K, V>* popTail() {
        Node<K, V>* res = tail->prev;
        removeNode(res);
        return res;
    }

    // Custom Hash Helper: Find node pointer by key using linear probing for collisions
    Node<K, V>* findInTable(K key) {
        int index = getHash(key);
        int startIndex = index;
        while (internalTable[index].isActive) {
            if (internalTable[index].key == key) {
                return internalTable[index].nodePtr;
            }
            index = (index + 1) % tableCapacity;
            if (index == startIndex) break; // Table full
        }
        return nullptr;
    }

    // Custom Hash Helper: Insert into our internal lookup table
    void insertIntoTable(K key, Node<K, V>* nodePtr) {
        int index = getHash(key);
        while (internalTable[index].isActive && internalTable[index].key != key) {
            index = (index + 1) % tableCapacity;
        }
        internalTable[index].key = key;
        internalTable[index].nodePtr = nodePtr;
        internalTable[index].isActive = true;
    }

    // Custom Hash Helper: Erase from our internal lookup table
    void removeFromTable(K key) {
        int index = getHash(key);
        while (internalTable[index].isActive) {
            if (internalTable[index].key == key) {
                internalTable[index].isActive = false;
                internalTable[index].nodePtr = nullptr;
                return;
            }
            index = (index + 1) % tableCapacity;
        }
    }

public:
    LRUCache(int cap) {
        capacity = (cap <= 0) ? 10 : cap;
        currentSize = 0;
        
        // We size the hash table larger than capacity to minimize custom collision handling issues
        tableCapacity = capacity * 3; 
        internalTable = new KeyNodePair[tableCapacity];

        // Initialize dummy boundaries
        head = new Node<K, V>(K(), V());
        tail = new Node<K, V>(K(), V());
        head->next = tail;
        tail->prev = head;
    }

    // Destructor to prevent memory leaks (Crucial for manual memory management interviews!)
    ~LRUCache() {
        Node<K, V>* curr = head;
        while (curr != nullptr) {
            Node<K, V>* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        delete[] internalTable;
    }

    pair<bool, V> get(K key) {
        lock_guard<mutex> lock(mtx);

        Node<K, V>* node = findInTable(key);
        if (node == nullptr) {
            return {false, V()}; // Cache Miss
        }

        // Cache Hit: Move node to head
        moveToHead(node);
        return {true, node->value};
    }

    void put(K key, V value) {
        lock_guard<mutex> lock(mtx);

        Node<K, V>* node = findInTable(key);
        if (node != nullptr) {
            // Update value and mark as MRU
            node->value = value;
            moveToHead(node);
            return;
        }

        // Key is new: check capacity
        if (currentSize == capacity) {
            // Evict manual LRU node from tail boundary
            Node<K, V>* lru = popTail();
            removeFromTable(lru->key);
            delete lru;
            currentSize--;
        }

        // Create new node, push to front, index it manually
        Node<K, V>* newNode = new Node<K, V>(key, value);
        addNodeToHead(newNode);
        insertIntoTable(key, newNode);
        currentSize++;
    }

    void display() {
        lock_guard<mutex> lock(mtx);
        cout << "[MRU] -> ";
        Node<K, V>* curr = head->next;
        while (curr != tail) {
            cout << "(" << curr->key << ": " << curr->value << ") ";
            curr = curr->next;
        }
        cout << "-> [LRU]\n";
    }
};

#endif