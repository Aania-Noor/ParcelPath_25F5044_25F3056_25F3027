#include "Customer.h"
#include <iostream>
#include <string>
using namespace std;
// Constructors
Customer::Customer() : customerID(0), name(""), phone(""), address("") {
}
Customer::Customer(int id, const string& name,
    const string& phone, const string& address)
    : customerID(id), name(name), phone(phone), address(address) {
}
// Getters
int Customer::getCustomerID() const {
    return customerID;
}
string Customer::getName() const {
    return name;
}
string Customer::getPhone() const {
    return phone;
}
string Customer::getAddress() const {
    return address;
}
// Setters
void Customer::setName(const string& newName) {
    name = newName;
}
void Customer::setPhone(const string& newPhone) {
    phone = newPhone;
}
void Customer::setAddress(const string& newAddress) {
    address = newAddress;
}
// Display
void Customer::display() const {
    cout << "Customer ID : " << customerID << "\n"
        << "Name        : " << name << "\n"
        << "Phone       : " << phone << "\n"
        << "Address     : " << address << "\n";
}