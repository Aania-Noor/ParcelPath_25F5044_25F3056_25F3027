#include "Parcel.h"
#include <iostream>
using namespace std;
// Constructors
Parcel::Parcel()
    : trackingID(0), customerID(0), source(""), destination(""),
    weight(0.0), priority(1), status(STATUS_REGISTERED),
    urgent(false), arrivalOrder(0) {
}
Parcel::Parcel(int trackingID, int customerID,
    const string& source, const string& destination,
    double weight, int priority)
    : trackingID(trackingID), customerID(customerID),
    source(source), destination(destination),
    weight(weight), priority(priority), status(STATUS_REGISTERED),
    urgent(false), arrivalOrder(0) {
}
// Getters
int Parcel::getTrackingID() const { return trackingID; }
int Parcel::getCustomerID() const { return customerID; }
string Parcel::getSource() const { return source; }
string Parcel::getDestination() const { return destination; }
double Parcel::getWeight() const { return weight; }
int Parcel::getPriority() const { return priority; }
DeliveryStatus Parcel::getStatus() const { return status; }
bool Parcel::isUrgent() const { return urgent; }
int Parcel::getArrivalOrder() const { return arrivalOrder; }
// Setters
void Parcel::setStatus(DeliveryStatus newStatus) { status = newStatus; }
void Parcel::setUrgent(bool value) { urgent = value; }
void Parcel::setArrivalOrder(int order) { arrivalOrder = order; }
// Helpers
string Parcel::statusToString(DeliveryStatus s) {
    switch (s) {
    case STATUS_REGISTERED: return "REGISTERED";
    case STATUS_PENDING:    return "PENDING";
    case STATUS_PROCESSED:  return "PROCESSED";
    case STATUS_DELIVERED:  return "DELIVERED";
    }
    return "UNKNOWN";
}
// Display
void Parcel::display() const {
    cout << "Tracking ID : " << trackingID << "\n"
        << "Customer ID : " << customerID << "\n"
        << "Source      : " << source << "\n"
        << "Destination : " << destination << "\n"
        << "Weight      : " << weight << " kg\n"
        << "Priority    : " << priority << "\n"
        << "Status      : " << statusToString(status) << "\n";
}
void Parcel::displayRow() const {
    cout << "Tracking ID: " << trackingID
        << " | Customer: " << customerID
        << " | " << source << " -> " << destination
        << " | Weight: " << weight << " kg"
        << " | Priority: " << priority
        << " | Status: " << statusToString(status) << "\n";
}