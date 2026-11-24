#ifndef HASHTABLE_H
#define HASHTABLE_H
#include "Parcel.h"
// Open addressing hash table with linear probing (key: tracking id, value: parcel pointer).
// Owns the parcel objects and deletes them on removal or destruction.
// Other structures only keep non-owning pointers to these parcels.
class HashTable {
private:
    // Slot states: empty (stops search), occupied (holds parcel), deleted (tombstone, search continues)
    enum SlotState { EMPTY, OCCUPIED, DELETED };
    struct Slot {
        int key;
        Parcel* parcel;
        SlotState state;
    };
    Slot* table;       // dynamic array of slots
    int capacity;      // number of slots
    int count;         // number of occupied slots
    int tombstones;    // number of deleted slots
    // Helpers
    int hashFunction(int key) const;
    void rehash(int newCapacity);
    // Copying is disabled so two tables never own the same parcels
    HashTable(const HashTable&);
    HashTable& operator=(const HashTable&);
public:
    HashTable(int initialCapacity = 11);
    ~HashTable();
    bool insert(Parcel* parcel);          // false if the tracking id already exists
    Parcel* search(int trackingID) const; // nullptr if not found
    bool remove(int trackingID);          // deletes the parcel too
    int size() const;
    int getCapacity() const;
    bool isEmpty() const;
    void display() const;                 // shows every slot (to see probing)
};
#endif