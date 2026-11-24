#ifndef PARCEL_H
#define PARCEL_H
#include <string>
// Delivery status of a parcel: REGISTERED, PENDING, PROCESSED, DELIVERED
enum DeliveryStatus {
    STATUS_REGISTERED = 0,   // record created, not yet requested for delivery
    STATUS_PENDING = 1,      // waiting in the normal queue or urgent heap
    STATUS_PROCESSED = 2,    // picked for dispatch
    STATUS_DELIVERED = 3     // delivered to the destination
};
// Stores all information of one parcel (owned by HashTable)
class Parcel {
private:
    int trackingID;
    int customerID;
    std::string source;
    std::string destination;
    double weight;            // in kg
    int priority;             // 1 (lowest) to 5 (highest)
    DeliveryStatus status;
    // Used by Module 2 (dispatch)
    bool urgent;              // true if requested as an urgent delivery
    int arrivalOrder;         // 0 if not assigned yet; heap uses it to break ties
public:
    // Constructors
    Parcel();
    Parcel(int trackingID, int customerID,
        const std::string& source, const std::string& destination,
        double weight, int priority);
    // Getters
    int getTrackingID() const;
    int getCustomerID() const;
    std::string getSource() const;
    std::string getDestination() const;
    double getWeight() const;
    int getPriority() const;
    DeliveryStatus getStatus() const;
    bool isUrgent() const;
    int getArrivalOrder() const;
    // Setters
    void setStatus(DeliveryStatus newStatus);
    void setUrgent(bool value);
    void setArrivalOrder(int order);
    // Helpers
    static std::string statusToString(DeliveryStatus s);
    // Display
    void display() const;      // full details (many lines)
    void displayRow() const;   // one-line summary (used in lists/trees)
};
#endif