#include "HashTable.h"
#include <iostream>
using namespace std;
// Constructor and destructor
HashTable::HashTable(int initialCapacity) {
    if (initialCapacity < 3) {
        initialCapacity = 3;
    }
    capacity = initialCapacity;
    count = 0;
    tombstones = 0;
    table = new Slot[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i].key = 0;
        table[i].parcel = nullptr;
        table[i].state = EMPTY;
    }
}
HashTable::~HashTable() {
    // The table owns the parcels, so delete every one of them
    for (int i = 0; i < capacity; i++) {
        if (table[i].state == OCCUPIED) {
            delete table[i].parcel;
        }
    }
    delete[] table;
}
// Hash function using simple division method
int HashTable::hashFunction(int key) const {
    int index = key % capacity;
    if (index < 0) {
        // Keep the index non-negative
        index += capacity;
    }
    return index;
}
// Build a bigger table and re-insert every occupied slot (tombstones vanish)
void HashTable::rehash(int newCapacity) {
    Slot* oldTable = table;
    int oldCapacity = capacity;
    capacity = newCapacity;
    table = new Slot[capacity];
    for (int i = 0; i < capacity; i++) {
        table[i].key = 0;
        table[i].parcel = nullptr;
        table[i].state = EMPTY;
    }
    count = 0;
    tombstones = 0;
    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].state == OCCUPIED) {
            int index = hashFunction(oldTable[i].key);
            while (table[index].state == OCCUPIED) {
                // Linear probing
                index = (index + 1) % capacity;
            }
            table[index].key = oldTable[i].key;
            table[index].parcel = oldTable[i].parcel;
            table[index].state = OCCUPIED;
            count++;
        }
    }
    // Parcels are not deleted since they moved to the new table
    delete[] oldTable;
}
// Insert a parcel into the table
bool HashTable::insert(Parcel* parcel) {
    if (parcel == nullptr) {
        return false;
    }
    int key = parcel->getTrackingID();
    // Duplicate tracking ids are not allowed
    if (search(key) != nullptr) {
        return false;
    }
    // Keep the load factor (occupied plus tombstones) below 0.7
    if ((count + tombstones + 1) * 10 > capacity * 7) {
        rehash(capacity * 2 + 1);
    }
    // Start at the hash index and probe until an empty or deleted slot is found
    int index = hashFunction(key);
    while (table[index].state == OCCUPIED) {
        index = (index + 1) % capacity;
    }
    if (table[index].state == DELETED) {
        // Reuse a tombstone
        tombstones--;
    }
    table[index].key = key;
    table[index].parcel = parcel;
    table[index].state = OCCUPIED;
    count++;
    return true;
}
// Search stops at an empty slot and skips deleted slots
Parcel* HashTable::search(int trackingID) const {
    int index = hashFunction(trackingID);
    for (int i = 0; i < capacity; i++) {
        if (table[index].state == EMPTY) {
            return nullptr;
        }
        if (table[index].state == OCCUPIED && table[index].key == trackingID) {
            return table[index].parcel;
        }
        index = (index + 1) % capacity;
    }
    // Whole table checked
    return nullptr;
}
// Marks the slot as deleted and frees the parcel
bool HashTable::remove(int trackingID) {
    int index = hashFunction(trackingID);
    for (int i = 0; i < capacity; i++) {
        if (table[index].state == EMPTY) {
            return false;
        }
        if (table[index].state == OCCUPIED && table[index].key == trackingID) {
            delete table[index].parcel;
            table[index].parcel = nullptr;
            table[index].state = DELETED;
            count--;
            tombstones++;
            return true;
        }
        index = (index + 1) % capacity;
    }
    return false;
}
// Small getters
int HashTable::size() const {
    return count;
}
int HashTable::getCapacity() const {
    return capacity;
}
bool HashTable::isEmpty() const {
    return count == 0;
}
// Display every slot so collisions and probing can be seen
void HashTable::display() const {
    cout << "Hash Table (capacity " << capacity << ", records " << count << ")\n";
    for (int i = 0; i < capacity; i++) {
        cout << "  [" << i << "] ";
        if (table[i].state == EMPTY) {
            cout << "empty\n";
        }
        else if (table[i].state == DELETED) {
            cout << "deleted\n";
        }
        else {
            cout << "Tracking ID " << table[i].key
                << " (home slot " << hashFunction(table[i].key) << ")\n";
        }
    }
}