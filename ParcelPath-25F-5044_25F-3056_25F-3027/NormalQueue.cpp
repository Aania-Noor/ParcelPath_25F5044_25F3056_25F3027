#include "NormalQueue.h"
#include <iostream>
using namespace std;
// Constructor and destructor
NormalQueue::NormalQueue() : front(nullptr), rear(nullptr), count(0) {
}
NormalQueue::~NormalQueue() {
    clear();
}
// Enqueue at the rear in O(1)
void NormalQueue::enqueue(Parcel* parcel) {
    Node* node = new Node;
    node->parcel = parcel;
    node->next = nullptr;
    if (rear == nullptr) {
        // Queue was empty
        front = rear = node;
    }
    else {
        rear->next = node;
        rear = node;
    }
    count++;
}
// Enqueue at the front in O(1)
// Only used by the undo feature to return a parcel to its exact previous place
void NormalQueue::enqueueFront(Parcel* parcel) {
    Node* node = new Node;
    node->parcel = parcel;
    node->next = front;
    front = node;
    if (rear == nullptr) {
        // Queue was empty
        rear = node;
    }
    count++;
}
// Dequeue from the front in O(1)
Parcel* NormalQueue::dequeue() {
    if (front == nullptr) {
        return nullptr;
    }
    Node* old = front;
    Parcel* parcel = old->parcel;
    front = front->next;
    if (front == nullptr) {
        // Queue became empty
        rear = nullptr;
    }
    delete old;
    count--;
    return parcel;
}
// Peek, size, and empty helpers
Parcel* NormalQueue::peek() const {
    if (front == nullptr) {
        return nullptr;
    }
    return front->parcel;
}
bool NormalQueue::isEmpty() const {
    return count == 0;
}
int NormalQueue::size() const {
    return count;
}
// Clear frees the nodes only, never the parcels
void NormalQueue::clear() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    count = 0;
}
// Display from front to rear
void NormalQueue::display() const {
    if (front == nullptr) {
        cout << "  (no normal deliveries pending)\n";
        return;
    }
    int position = 1;
    for (Node* cur = front; cur != nullptr; cur = cur->next) {
        cout << "  " << position++ << ". ";
        cur->parcel->displayRow();
    }
}