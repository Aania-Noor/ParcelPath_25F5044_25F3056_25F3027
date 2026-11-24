#include "UndoStack.h"
#include <iostream>
using namespace std;
// Constructor and destructor
UndoStack::UndoStack() : top(nullptr), count(0) {}
UndoStack::~UndoStack() {
    clear();
}
// Push in O(1)
void UndoStack::push(Parcel* parcel, DeliveryStatus previousStatus, DeliveryStatus newStatus) {
    Node* node = new Node;
    node->record.parcel = parcel;
    node->record.previousStatus = previousStatus;
    node->record.newStatus = newStatus;
    node->next = top;
    top = node;
    count++;
}
// Pop in O(1) and copy the removed record into out
bool UndoStack::pop(UndoRecord& out) {
    if (top == nullptr) return false;
    Node* old = top;
    out = old->record;
    top = top->next;
    delete old;
    count--;
    return true;
}
// Peek in O(1)
bool UndoStack::peek(UndoRecord& out) const {
    if (top == nullptr) return false;
    out = top->record;
    return true;
}
// Small getters and clear
bool UndoStack::isEmpty() const { return count == 0; }
int UndoStack::size() const { return count; }
void UndoStack::clear() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    count = 0;
}
// Display newest first
void UndoStack::display() const {
    if (top == nullptr) {
        cout << "  (nothing to undo)\n";
        return;
    }
    for (Node* cur = top; cur != nullptr; cur = cur->next) {
        cout << "  Parcel " << cur->record.parcel->getTrackingID() << ": "
            << Parcel::statusToString(cur->record.previousStatus) << " -> "
            << Parcel::statusToString(cur->record.newStatus) << "\n";
    }
}