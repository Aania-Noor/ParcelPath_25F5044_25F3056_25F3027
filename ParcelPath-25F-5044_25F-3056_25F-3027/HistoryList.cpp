#include "HistoryList.h"
#include <iostream>
using namespace std;
// Constructor and destructor
HistoryList::HistoryList() : head(nullptr), tail(nullptr), count(0) {}
HistoryList::~HistoryList() {
    clear();
}
// Add a record at the tail in O(1)
void HistoryList::addRecord(Parcel* parcel, DeliveryStatus statusAtTime) {
    Node* node = new Node;
    node->parcel = parcel;
    node->statusAtTime = statusAtTime;
    node->next = nullptr;
    if (tail == nullptr) {
        // List was empty
        head = tail = node;
    }
    else {
        tail->next = node;
        tail = node;
    }
    count++;
}
// Remove the last record that belongs to a tracking id in O(n)
// Walk through the whole list, remember the last match and the node before it, then unlink
bool HistoryList::removeLastRecordOf(int trackingID) {
    Node* prev = nullptr;
    Node* cur = head;
    Node* matchPrev = nullptr;
    Node* match = nullptr;
    while (cur != nullptr) {
        if (cur->parcel->getTrackingID() == trackingID) {
            match = cur;
            matchPrev = prev;
        }
        prev = cur;
        cur = cur->next;
    }
    if (match == nullptr) {
        // Nothing to remove
        return false;
    }
    if (matchPrev == nullptr) {
        // Removing the head
        head = match->next;
    }
    else {
        matchPrev->next = match->next;
    }
    if (match == tail) {
        // Removing the tail
        tail = matchPrev;
    }
    delete match;
    count--;
    return true;
}
// Small getters
bool HistoryList::isEmpty() const {
    return count == 0;
}
int HistoryList::size() const {
    return count;
}
// Clear frees the nodes only, never the parcels
void HistoryList::clear() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
    count = 0;
}
// Display oldest record first
void HistoryList::display() const {
    if (head == nullptr) {
        cout << "  (no delivery history yet)\n";
        return;
    }
    int position = 1;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        cout << "  " << position++ << ". [" << Parcel::statusToString(cur->statusAtTime)
            << "] Tracking ID: " << cur->parcel->getTrackingID()
            << " | Customer: " << cur->parcel->getCustomerID()
            << " | " << cur->parcel->getSource() << " -> "
            << cur->parcel->getDestination() << "\n";
    }
}