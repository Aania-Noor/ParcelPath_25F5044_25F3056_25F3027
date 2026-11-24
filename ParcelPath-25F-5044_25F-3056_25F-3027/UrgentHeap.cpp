#include "UrgentHeap.h"
#include <iostream>
using namespace std;
// Constructor and destructor
UrgentHeap::UrgentHeap(int initialCapacity) {
    if (initialCapacity < 2) initialCapacity = 2;
    capacity = initialCapacity;
    count = 0;
    nextArrival = 1;
    data = new Parcel * [capacity];
}
UrgentHeap::~UrgentHeap() {
    delete[] data;   // only the array, parcels belong to the hash table
}
// Comparison rule: higher priority comes first, earlier arrival breaks ties
bool UrgentHeap::isHigher(const Parcel* a, const Parcel* b) const {
    if (a->getPriority() != b->getPriority()) {
        return a->getPriority() > b->getPriority();
    }
    return a->getArrivalOrder() < b->getArrivalOrder();
}
// Double the array when it is full
void UrgentHeap::grow() {
    int newCapacity = capacity * 2;
    Parcel** bigger = new Parcel * [newCapacity];
    for (int i = 0; i < count; i++) bigger[i] = data[i];
    delete[] data;
    data = bigger;
    capacity = newCapacity;
}
// Move a new element up until the heap rule holds
void UrgentHeap::siftUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (isHigher(data[index], data[parent])) {
            Parcel* temp = data[index];
            data[index] = data[parent];
            data[parent] = temp;
            index = parent;
        }
        else {
            break;
        }
    }
}
// Move an element down until the heap rule holds
// Takes the array as a parameter so display() can reuse it on a temporary copy
void UrgentHeap::siftDownOn(Parcel** arr, int n, int index) const {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int best = index;
        if (left < n && isHigher(arr[left], arr[best]))   best = left;
        if (right < n && isHigher(arr[right], arr[best])) best = right;
        if (best == index) break;
        Parcel* temp = arr[index];
        arr[index] = arr[best];
        arr[best] = temp;
        index = best;
    }
}
// Insert in O(log n)
void UrgentHeap::insert(Parcel* parcel) {
    if (parcel == nullptr) return;
    if (count == capacity) grow();
    // Stamp the arrival order only the first time; undo keeps the original order
    if (parcel->getArrivalOrder() == 0) {
        parcel->setArrivalOrder(nextArrival++);
    }
    data[count] = parcel;
    siftUp(count);
    count++;
}
// Extract max in O(log n)
Parcel* UrgentHeap::extractMax() {
    if (count == 0) return nullptr;
    Parcel* top = data[0];
    count--;
    data[0] = data[count];          // move the last element to the root
    if (count > 0) siftDownOn(data, count, 0);
    return top;
}
// Peek, size, empty, and clear helpers
Parcel* UrgentHeap::peek() const {
    if (count == 0) return nullptr;
    return data[0];
}
bool UrgentHeap::isEmpty() const { return count == 0; }
int UrgentHeap::size() const { return count; }
void UrgentHeap::clear() { count = 0; }
// Copies the heap and extracts from the copy so parcels appear in dispatch order
void UrgentHeap::display() const {
    if (count == 0) {
        cout << "  (no urgent deliveries pending)\n";
        return;
    }
    Parcel** copy = new Parcel * [count];
    for (int i = 0; i < count; i++) copy[i] = data[i];
    int n = count;
    int position = 1;
    while (n > 0) {
        cout << "  " << position++ << ". ";
        copy[0]->displayRow();
        n--;
        copy[0] = copy[n];
        if (n > 0) siftDownOn(copy, n, 0);
    }
    delete[] copy;
}