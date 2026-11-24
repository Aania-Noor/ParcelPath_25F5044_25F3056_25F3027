#ifndef URGENTHEAP_H
#define URGENTHEAP_H
#include "Parcel.h"
//  Array-based MAX HEAP for urgent deliveries.
//  Higher priority number +served first.
//   Same priority = earlier arrival is served first.
//  The heap does NOT own the parcels (it only stores pointers).
class UrgentHeap {
private:
    Parcel** data;       // dynamic array of parcel pointers
    int capacity;
    int count;
    int nextArrival;     // counter used to stamp arrival order (starts at 1)
    //  Helpers 
    bool isHigher(const Parcel* a, const Parcel* b) const; // true if a must come out before b
    void siftUp(int index);
    void siftDownOn(Parcel** arr, int n, int index) const; // works on any array
    void grow();
    // Copying is disabled so two heaps never free the same array.
    UrgentHeap(const UrgentHeap&);
    UrgentHeap& operator=(const UrgentHeap&);

public:
    UrgentHeap(int initialCapacity = 10);
    ~UrgentHeap();

    void insert(Parcel* parcel);
    Parcel* extractMax();        // removes and returns the top, nullptr if empty
    Parcel* peek() const;        // top parcel without removing

    bool isEmpty() const;
    int size() const;
    void clear();
    void display() const;        // shows parcels in the order they will be dispatched
};

#endif

