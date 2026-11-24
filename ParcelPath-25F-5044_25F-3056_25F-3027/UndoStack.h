#ifndef UNDOSTACK_H
#define UNDOSTACK_H
#include "Parcel.h"
//  Remembers one status changing operation:
//  which parcel changed, and its status before and after.
struct UndoRecord {
    Parcel* parcel;
    DeliveryStatus previousStatus;
    DeliveryStatus newStatus;
};
//  LIFO stack (linked list). The top is the most recent
//  status-changing operation, so it is the first one undone.
//  The stack does NOT own the parcels.
class UndoStack {
private:
    struct Node {
        UndoRecord record;
        Node* next;
    };
    Node* top;
    int count;
    // Copying is disabled so two stacks never free the same nodes.
    UndoStack(const UndoStack&);
    UndoStack& operator=(const UndoStack&);
public:
    UndoStack();
    ~UndoStack();
    void push(Parcel* parcel, DeliveryStatus previousStatus, DeliveryStatus newStatus);
    bool pop(UndoRecord& out);          // false if the stack is empty
    bool peek(UndoRecord& out) const;   // look at the top without removing
    bool isEmpty() const;
    int size() const;
    void clear();
    void display() const;               // top (newest) to bottom (oldest)
};

#endif
