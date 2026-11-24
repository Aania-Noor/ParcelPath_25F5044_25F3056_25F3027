#ifndef NORMALQUEUE_H
#define NORMALQUEUE_H
#include "Parcel.h"
// Linked list queue for normal delivery requests (first in, first out)
// Does not own the parcels, only stores pointers
class NormalQueue {
private:
    struct Node {
        Parcel* parcel;
        Node* next;
    };
    Node* front;
    Node* rear;
    int count;
    // Copying is disabled so two queues never free the same nodes
    NormalQueue(const NormalQueue&);
    NormalQueue& operator=(const NormalQueue&);
public:
    NormalQueue();
    ~NormalQueue();
    void enqueue(Parcel* parcel);       // add at the rear
    void enqueueFront(Parcel* parcel);  // put back at the front (used by undo)
    Parcel* dequeue();                  // remove from the front, nullptr if empty
    Parcel* peek() const;               // look at the front without removing
    bool isEmpty() const;
    int size() const;
    void clear();
    void display() const;
};
#endif