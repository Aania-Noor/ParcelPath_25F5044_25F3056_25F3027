#include <iostream>
#include <string>
#include "Customer.h"
#include "Parcel.h"
#include "HashTable.h"
#include "NormalQueue.h"
#include "UrgentHeap.h"
#include "HistoryList.h"
#include "UndoStack.h"
#include "BST.h"
#include "AVL.h"
#include "CityGraph.h"
using namespace std;

// dynamic array wrapper to store registered customers
class CustomerStore {
private:
    Customer** items;
    int count;
    int capacity;

    CustomerStore(const CustomerStore&);
    CustomerStore& operator=(const CustomerStore&);

public:
    CustomerStore() : count(0), capacity(4) {
        items = new Customer * [capacity];
    }

    ~CustomerStore() {
        for (int i = 0; i < count; i++) delete items[i];
        delete[] items;
    }

    Customer* find(int id) const {
        for (int i = 0; i < count; i++) {
            if (items[i]->getCustomerID() == id) return items[i];
        }
        return nullptr;
    }

    bool add(Customer* c) {
        if (find(c->getCustomerID()) != nullptr) return false;
        if (count == capacity) {
            int newCapacity = capacity * 2;
            Customer** bigger = new Customer * [newCapacity];
            for (int i = 0; i < count; i++) bigger[i] = items[i];
            delete[] items;
            items = bigger;
            capacity = newCapacity;
        }
        items[count++] = c;
        return true;
    }

    int size() const { return count; }

    void displayAll() const {
        if (count == 0) { cout << "  (no customers registered)\n"; return; }
        for (int i = 0; i < count; i++) {
            items[i]->display();
            cout << endl;
        }
    }
};

// holds all data structures used across the application
struct AppData {
    CustomerStore customers;
    HashTable parcels;
    BST bst;
    AVLTree avl;
    NormalQueue normalQueue;
    UrgentHeap urgentHeap;
    HistoryList history;
    UndoStack undoStack;
    CityGraph cityNetwork;
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        if (cin.eof()) return 18;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Invalid number, try again.\n";
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(10000, '\n');
            return value;
        }
        if (cin.eof()) return -1.0;
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "  Invalid number, try again.\n";
    }
}

string readLine(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) return "";
    return line;
}

// load sample city locations and roads
void initDefaultNetwork(CityGraph& net) {
    net.addLocation("Warehouse");
    net.addLocation("City Center");
    net.addLocation("University");
    net.addLocation("Hospital");
    net.addLocation("Airport");
    net.addLocation("Railway Station");
    net.addLocation("Industrial Area");
    net.addLocation("Residential Area");

    net.addRoad("Warehouse", "City Center", 5);
    net.addRoad("Warehouse", "Industrial Area", 7);
    net.addRoad("City Center", "University", 6);
    net.addRoad("City Center", "Hospital", 4);
    net.addRoad("City Center", "Railway Station", 3);
    net.addRoad("University", "Airport", 7);
    net.addRoad("Hospital", "Residential Area", 5);
    net.addRoad("Railway Station", "Airport", 12);
    net.addRoad("Industrial Area", "Residential Area", 8);
}

void registerCustomer(AppData& app) {
    cout << "\n  Register Customer  \n";
    int id = readInt("Customer ID: ");
    if (id <= 0) { cout << "  ID must be a positive number.\n"; return; }
    if (app.customers.find(id) != nullptr) { cout << "  This customer ID already exists.\n"; return; }

    string name = readLine("Name: ");
    string phone = readLine("Phone: ");
    string address = readLine("Address: ");

    app.customers.add(new Customer(id, name, phone, address));
    cout << "  Customer registered.\n";
}

void registerParcel(AppData& app) {
    cout << "\n  Register Parcel  \n";
    int trackingID = readInt("Tracking ID: ");
    if (trackingID <= 0) { cout << "  Tracking ID must be a positive number.\n"; return; }
    if (app.parcels.search(trackingID) != nullptr) { cout << "  This tracking ID already exists.\n"; return; }

    int customerID = readInt("Customer ID: ");
    if (app.customers.find(customerID) == nullptr) { cout << "  No such customer. Register the customer first.\n"; return; }

    string source = readLine("Source Location: ");
    string destination = readLine("Destination Location: ");
    if (app.cityNetwork.findLocation(source) == -1 || app.cityNetwork.findLocation(destination) == -1) {
        cout << "  Warning: One or both locations are not in the city network yet.\n";
    }

    double weight = readDouble("Weight (kg): ");
    if (weight <= 0) { cout << "  Weight must be greater than 0.\n"; return; }

    int priority = readInt("Priority (1 = lowest ... 5 = highest): ");
    if (priority < 1 || priority > 5) { cout << "  Priority must be between 1 and 5.\n"; return; }

    // hash table takes ownership of parcel; trees store search pointers
    Parcel* parcel = new Parcel(trackingID, customerID, source, destination, weight, priority);
    app.parcels.insert(parcel);
    app.bst.insert(parcel);
    app.avl.insert(parcel);
    cout << "  Parcel registered.\n";
}

void searchParcel(AppData& app) {
    cout << "\n  Search Parcel  \n";
    int trackingID = readInt("Tracking ID: ");
    Parcel* parcel = app.parcels.search(trackingID);
    if (parcel == nullptr) {
        cout << "  Parcel not found.\n";
    }
    else {
        cout << "  Parcel found:\n";
        parcel->display();
    }
}

void addRequest(AppData& app, bool urgent) {
    cout << (urgent ? "\n  Add Urgent Delivery Request  \n"
        : "\n  Add Normal Delivery Request  \n");
    int trackingID = readInt("Tracking ID: ");
    Parcel* parcel = app.parcels.search(trackingID);
    if (parcel == nullptr) { cout << "  Parcel not found.\n"; return; }
    if (parcel->getStatus() != STATUS_REGISTERED) {
        cout << "  This parcel is already " << Parcel::statusToString(parcel->getStatus()) << ".\n";
        return;
    }

    parcel->setUrgent(urgent);
    parcel->setStatus(STATUS_PENDING);
    if (urgent) app.urgentHeap.insert(parcel);
    else        app.normalQueue.enqueue(parcel);
    cout << "  Request added. Parcel is now PENDING.\n";
}

void processNext(AppData& app) {
    cout << "\n  Process Next Delivery  \n";
    Parcel* parcel = nullptr;
    // urgent heap always takes priority over normal queue
    if (!app.urgentHeap.isEmpty())       parcel = app.urgentHeap.extractMax();
    else if (!app.normalQueue.isEmpty()) parcel = app.normalQueue.dequeue();

    if (parcel == nullptr) { cout << "  No pending deliveries.\n"; return; }

    DeliveryStatus previous = parcel->getStatus();
    parcel->setStatus(STATUS_PROCESSED);
    app.history.addRecord(parcel, STATUS_PROCESSED);
    app.undoStack.push(parcel, previous, STATUS_PROCESSED);

    cout << "  Processed " << (parcel->isUrgent() ? "URGENT" : "NORMAL") << " delivery:\n  ";
    parcel->displayRow();
    app.cityNetwork.findShortestPath(parcel->getSource(), parcel->getDestination());
}

void markDelivered(AppData& app) {
    cout << "\n  Mark Parcel as Delivered  \n";
    int trackingID = readInt("Tracking ID: ");
    Parcel* parcel = app.parcels.search(trackingID);
    if (parcel == nullptr) { cout << "  Parcel not found.\n"; return; }
    if (parcel->getStatus() != STATUS_PROCESSED) {
        cout << "  Only a PROCESSED parcel can be delivered. Current status: "
            << Parcel::statusToString(parcel->getStatus()) << ".\n";
        return;
    }

    DeliveryStatus previous = parcel->getStatus();
    parcel->setStatus(STATUS_DELIVERED);
    app.history.addRecord(parcel, STATUS_DELIVERED);
    app.undoStack.push(parcel, previous, STATUS_DELIVERED);
    cout << "  Parcel marked as DELIVERED.\n";
}

void undoLast(AppData& app) {
    cout << "\n Undo Last Operation:\n";
    UndoRecord record;
    if (!app.undoStack.pop(record)) { cout << "  Nothing to undo.\n"; return; }
    Parcel* parcel = record.parcel;
    app.history.removeLastRecordOf(parcel->getTrackingID());
    parcel->setStatus(record.previousStatus);
    // put parcel back into its dispatch structure if it was un-processed
    if (record.newStatus == STATUS_PROCESSED) {
        if (parcel->isUrgent()) app.urgentHeap.insert(parcel);
        else                    app.normalQueue.enqueueFront(parcel);
    }

    cout << "  Undone: Parcel " << parcel->getTrackingID() << " is back to "
        << Parcel::statusToString(record.previousStatus) << ".\n";
}
void displayPending(AppData& app) {
    cout << "\n Pending Deliveries:\n";
    cout << "Urgent (dispatch order, highest priority first):\n";
    app.urgentHeap.display();
    cout << "Normal (arrival order):\n";
    app.normalQueue.display();
}
void displayRecords(AppData& app) {
    cout << "\n Parcel Records: \n";
    int tree = readInt("Which index?  1 = BST   2 = AVL : ");
    int order = readInt("Traversal?    1 = Inorder   2 = Preorder   3 = Postorder : ");
    if ((tree != 1 && tree != 2) || order < 1 || order > 3) {
        cout << "  Invalid choice.\n";
        return;
    }
    cout << (tree == 1 ? "BST" : "AVL") << " records:\n";
    if (tree == 1) {
        if (order == 1) app.bst.inorder();
        else if (order == 2) app.bst.preorder();
        else app.bst.postorder();
    }
    else {
        if (order == 1) app.avl.inorder();
        else if (order == 2) app.avl.preorder();
        else app.avl.postorder();
    }
}

void manageCityNetwork(AppData& app) {
    cout << "\n City Delivery Network \n";
    cout << "1. Display Network (Adjacency List & Matrix)\n";
    cout << "2. Add Location\n";
    cout << "3. Add Road\n";
    int opt = readInt("Select option: ");
    if (opt == 1) {
        cout << "\n";
        app.cityNetwork.displayNetwork();
    }
    else if (opt == 2) {
        string loc = readLine("New Location Name: ");
        if (app.cityNetwork.addLocation(loc)) cout << "  Location added.\n";
        else cout << "  Could not add location (empty or already exists).\n";
    }
    else if (opt == 3) {
        string src = readLine("Source Location: ");
        string dst = readLine("Destination Location: ");
        int dist = readInt("Distance / Cost (km): ");
        if (app.cityNetwork.addRoad(src, dst, dist)) cout << "  Road added.\n";
        else cout << "  Could not add road (check location names and positive distance).\n";
    }
    else {
        cout << "  Invalid option\n";
    }
}

void runNetworkTraversal(AppData& app, bool useBFS) {
    cout << (useBFS ? "\n  BFS Network Traversal  \n"
        : "\n  DFS Network Traversal  \n");
    string start = readLine("Starting Location (e.g., Warehouse): ");
    string target = readLine("Target Location to check reachability (or press Enter to skip): ");
    if (useBFS) app.cityNetwork.bfsTraversal(start, target);
    else        app.cityNetwork.dfsTraversal(start, target);
}

void runShortestRoute(AppData& app) {
    cout << "\n  Find Shortest Delivery Route  \n";
    string src = readLine("Source Location: ");
    string dst = readLine("Destination Location: ");
    app.cityNetwork.findShortestPath(src, dst);
}

void compareTrees(AppData& app) {
    cout << "\n  Compare BST and AVL  \n";
    cout << "Current parcel indexes:\n";
    cout << "  BST: " << app.bst.size() << " nodes, height " << app.bst.getHeight() << "\n";
    cout << "  AVL: " << app.avl.size() << " nodes, height " << app.avl.getHeight() << "\n";

    int n = readInt("\nDemo: insert how many parcels with IDs 1..N in sorted order? ");
    if (n <= 0) { cout << "  N must be positive.\n"; return; }

    // insert sequential keys to demonstrate worst-case BST skewing vs AVL balancing
    Parcel** temp = new Parcel * [n];
    BST demoBst;
    AVLTree demoAvl;
    for (int i = 0; i < n; i++) {
        temp[i] = new Parcel(i + 1, 0, "A", "B", 1.0, 1);
        demoBst.insert(temp[i]);
        demoAvl.insert(temp[i]);
    }

    cout << "  Sorted insertion of " << n << " keys:\n";
    cout << "    BST height: " << demoBst.getHeight() << " (skewed chain)\n";
    cout << "    AVL height: " << demoAvl.getHeight() << " (balanced via rotations)\n";

    for (int i = 0; i < n; i++) delete temp[i];
    delete[] temp;
}

void displayStatistics(AppData& app) {
    cout << "\n  System Statistics  \n";
    cout << "Registered Customers : " << app.customers.size() << "\n";
    cout << "Registered Parcels   : " << app.parcels.size()
        << " (Hash Table capacity: " << app.parcels.getCapacity() << ")\n";
    cout << "Pending Urgent       : " << app.urgentHeap.size() << "\n";
    cout << "Pending Normal       : " << app.normalQueue.size() << "\n";
    cout << "History Records      : " << app.history.size() << "\n";
    cout << "Undo Stack Depth     : " << app.undoStack.size() << "\n";
    cout << "BST / AVL Heights    : " << app.bst.getHeight() << " / " << app.avl.getHeight() << "\n";
    cout << app.cityNetwork << "\n";

    cout << "\n1. View All Customers   2. View Delivery History   3. View Hash Table   0. Back\n";
    int sub = readInt("Choice: ");
    if (sub == 1) app.customers.displayAll();
    else if (sub == 2) app.history.display();
    else if (sub == 3) app.parcels.display();
}

void showMenu() {
    cout << "\n==========ROUTEWISE DELIVERY SYSTEM==========\n"
        << " 1. Register Customer\n"
        << " 2. Register Parcel\n"
        << " 3. Search Parcel\n"
        << " 4. Add Normal Delivery Request\n"
        << " 5. Add Urgent Delivery Request\n"
        << " 6. Process Next Delivery\n"
        << " 7. Mark Parcel as Delivered\n"
        << " 8. Undo Last Operation\n"
        << " 9. Display Pending Deliveries\n"
        << "10. Display Parcel Records\n"
        << "11. Display / Manage City Network\n"
        << "12. BFS Network Traversal\n"
        << "13. DFS Network Traversal\n"
        << "14. Find Shortest Delivery Route\n"
        << "15. Generate Minimum Delivery Network\n"
        << "16. Compare BST and AVL Performance\n"
        << "17. Display System Statistics\n"
        << "18. Exit\n";
}
int main() {
    AppData app;
    initDefaultNetwork(app.cityNetwork);
    int choice = 0;

    while (choice != 18) {
        showMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
        case 1:
            registerCustomer(app);
            break;
        case 2:
            registerParcel(app);
            break;
        case 3:
            searchParcel(app);
            break;
        case 4:
            addRequest(app, false);
            break;
        case 5:
            addRequest(app, true);
            break;
        case 6:
            processNext(app);
            break;
        case 7:
            markDelivered(app);
            break;
        case 8:
            undoLast(app);
            break;
        case 9:
            displayPending(app);
            break;
        case 10:
            displayRecords(app);
            break;
        case 11:
            manageCityNetwork(app);
            break;
        case 12:
            runNetworkTraversal(app, true);
            break;
        case 13:
            runNetworkTraversal(app, false);
            break;
        case 14:
            runShortestRoute(app);
            break;
        case 15:
            cout << "\n Minimum Delivery Network (MST) \n";
            app.cityNetwork.generateMST();
            break;
        case 16:
            compareTrees(app);
            break;
        case 17:
            displayStatistics(app);
            break;
        case 18:
            cout << "Exited\n";
            break;
        default:
            cout << "Invalid choice.\n";
            break;
        }
    }
}