#ifndef HISTORYLIST_H
#define HISTORYLIST_H
#include "Parcel.h"
// Singly linked list (with a tail pointer) that keeps records of
// processed and delivered parcels in chronological order.
// New records are added at the tail. Does not own the parcels.
class HistoryList {
private:
    struct Node {
        Parcel* parcel;
        DeliveryStatus statusAtTime;   // status when the record was written
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;
    // Copying is disabled so two lists never free the same nodes
    HistoryList(const HistoryList&);
    HistoryList& operator=(const HistoryList&);
public:
    HistoryList();
    ~HistoryList();
    void addRecord(Parcel* parcel, DeliveryStatus statusAtTime);   // O(1)
    bool removeLastRecordOf(int trackingID);   // used by undo, O(n)
    bool isEmpty() const;
    int size() const;
    void clear();
    void display() const;
};
#endif