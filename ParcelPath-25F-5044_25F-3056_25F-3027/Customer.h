#ifndef CUSTOMER_H
#define CUSTOMER_H
#include <string>
// Stores the basic information of one courier customer
class Customer {
private:
    int customerID;
    std::string name;
    std::string phone;
    std::string address;
public:
    // Constructors
    Customer();
    Customer(int id, const std::string& name,
        const std::string& phone, const std::string& address);
    // Getters
    int getCustomerID() const;
    std::string getName() const;
    std::string getPhone() const;
    std::string getAddress() const;
    // Setters (the id is never changed after creation)
    void setName(const std::string& newName);
    void setPhone(const std::string& newPhone);
    void setAddress(const std::string& newAddress);
    // Display
    void display() const;
};
#endif