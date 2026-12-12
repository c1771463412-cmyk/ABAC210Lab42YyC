// COMSC-210-5293 | Lab 42 | Yuyi Chen

#include <iostream>
#include <iomanip>
#include <vector>
#include <unordered_map>
#include <queue>
#include <string>
#include "RepairOrder.h"
using namespace std;

const int ID_WIDTH = 8;
const int VEHICLE_WIDTH = 20;
const int SERVICE_WIDTH = 25;
const int COST_WIDTH = 12;
const int PRIORITY_WIDTH = 12;
const int STATUS_WIDTH = 12;
const int MAX_REGULAR_PRIORITY = 3;

// Stores information needed by the priority queue
struct UrgentRepair {
    int id;
    int priority;
    int sequence;
};

// Compares urgent repair orders by priority and arrival sequence
struct CompareUrgentRepair {
    bool operator()(const UrgentRepair& a, const UrgentRepair& b) const {
        if (a.priority == b.priority) {
            return a.sequence > b.sequence;
        }

        return a.priority < b.priority;
    }
};

// Function prototypes
void loadOrders(vector<RepairOrder>&);
void displayOrders(const vector<RepairOrder>&);
void buildHashTable(const vector<RepairOrder>&, unordered_map<int, int>&);
void searchOrder(const vector<RepairOrder>&, const unordered_map<int, int>&);
void addRegularRepair(const vector<RepairOrder>&,
                      const unordered_map<int, int>&, queue<int>&);
void displayRegularQueue(const vector<RepairOrder>&,
                         const unordered_map<int, int>&,
                         const queue<int>&);
void processRegularRepair(vector<RepairOrder>&, const unordered_map<int, int>&,
                          queue<int>&);
void addUrgentRepair(const vector<RepairOrder>&, const unordered_map<int, int>&,
                     priority_queue<UrgentRepair, vector<UrgentRepair>,
                                    CompareUrgentRepair>&, int&);
void displayUrgentQueue(const vector<RepairOrder>&, 
                        const unordered_map<int, int>&,
                        const priority_queue<UrgentRepair, vector<UrgentRepair>, 
                                             CompareUrgentRepair>&);
void processUrgentRepair(vector<RepairOrder>&, const unordered_map<int, int>&,
                         priority_queue<UrgentRepair, vector<UrgentRepair>,
                                        CompareUrgentRepair>&);
bool getValidInput(int&);

int main() {
    vector<RepairOrder> orders;
    unordered_map<int, int> orderMap;
    queue<int> regularQueue;
    priority_queue<UrgentRepair, vector<UrgentRepair>, 
                   CompareUrgentRepair> urgentQueue;
    int urgentSequence = 0;

    loadOrders(orders);
    buildHashTable(orders, orderMap);

    cout << orders.size() << " repair orders loaded." << endl;
    cout << orderMap.size() << " hash table entries created." << endl;

    int choice = 0;

    do {
        cout << "\n===== Auto Repair Shop Manager =====\n";
        cout << "1. Display all repair orders\n";
        cout << "2. Search repair order by ID\n";
        cout << "3. Add regular repair to queue\n";
        cout << "4. Display regular repair queue\n";
        cout << "5. Process next regular repair\n";
        cout << "6. Add urgent repair to priority queue\n";
        cout << "7. Display urgent repair queue\n";
        cout << "8. Process highest priority repair\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";

        if (!getValidInput(choice)) {
            if (!cin) {
                cout << "\nThank you for using the program." << endl;
                return 0;
            }

            continue;
        }

        switch (choice) {
            case 1:
                displayOrders(orders);
                break;

            case 2:
                searchOrder(orders, orderMap);
                break;

            case 3:
                addRegularRepair(orders, orderMap, regularQueue);
                break;

            case 4:
                displayRegularQueue(orders, orderMap, regularQueue);
                break;

            case 5:
                processRegularRepair(orders, orderMap, regularQueue);
                break;

            case 6:
                addUrgentRepair(orders, orderMap, urgentQueue, urgentSequence);
                break;

            case 7:
                displayUrgentQueue(orders, orderMap, urgentQueue);
                break;

            case 8:
                processUrgentRepair(orders, orderMap, urgentQueue);
                break;

            case 9:
                cout << "Thank you for using the program." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 9);

    return 0;
}

// loadOrders() loads the initial repair orders into the vector
// arguments: reference to a vector of repair orders
// returns: nothing
void loadOrders(vector<RepairOrder>& orders) {
    orders.push_back(RepairOrder(1001, "BMW 330i", "Water Pump", 1880, 4));
    orders.push_back(RepairOrder(1002, "Audi A4", "Oil Change", 150, 1));
    orders.push_back(RepairOrder(1003, "Lexus IS350", "Brake Pads", 450, 3));
    orders.push_back(RepairOrder(1004, "BMW M340i", "Spark Plugs", 320, 2));
    orders.push_back(RepairOrder(1005, "Toyota Camry", "Coolant Leak", 600, 4));
    orders.push_back(RepairOrder(1006, "Honda Civic", "Air Filter", 80, 1));
    orders.push_back(RepairOrder(1007, "BMW M5", "Brake Failure", 2500, 5));
    orders.push_back(RepairOrder(1008, "Mercedes C300", "Battery", 350, 2));
    orders.push_back(RepairOrder(1009, "Porsche 911", "Tire Replacement", 1600, 3));
    orders.push_back(RepairOrder(1010, "Toyota Corolla", "Oil Change", 90, 1));
    orders.push_back(RepairOrder(1011, "Audi S5", "Transmission Service", 850, 3));
    orders.push_back(RepairOrder(1012, "BMW X5", "Engine Mounts", 1200, 3));
    orders.push_back(RepairOrder(1013, "Ford Mustang", "Drive Belt", 280, 2));
    orders.push_back(RepairOrder(1014, "Honda Accord", "Alternator", 750, 4));
    orders.push_back(RepairOrder(1015, "Lexus RX350", "Cabin Air Filter", 75, 1));
    orders.push_back(RepairOrder(1016, "BMW M2", "Engine Overheating", 2100, 5));
    orders.push_back(RepairOrder(1017, "Subaru WRX", "Clutch Replacement", 1800, 3));
    orders.push_back(RepairOrder(1018, "Mazda MX5", "Wheel Alignment", 130, 2));
    orders.push_back(RepairOrder(1019, "Mercedes E350", "Fuel Pump", 950, 4));
    orders.push_back(RepairOrder(1020, "Porsche Cayenne", "Steering Failure", 3200, 5));
}

// displayOrders() displays all repair orders stored in the vector
// arguments: constant reference to a vector of repair orders
// returns: nothing
void displayOrders(const vector<RepairOrder>& orders) {
    cout << "\nAll Repair Orders\n\n";

    cout << left
         << setw(ID_WIDTH) << "ID"
         << setw(VEHICLE_WIDTH) << "Vehicle"
         << setw(SERVICE_WIDTH) << "Service"
         << setw(COST_WIDTH) << "Cost ($)"
         << setw(PRIORITY_WIDTH) << "Priority"
         << setw(STATUS_WIDTH) << "Status" << endl;

    cout << string(ID_WIDTH + VEHICLE_WIDTH + SERVICE_WIDTH +
                   COST_WIDTH + PRIORITY_WIDTH + STATUS_WIDTH, '-')
         << endl;

    for (const RepairOrder& order : orders) {
        cout << left
             << setw(ID_WIDTH) << order.getId()
             << setw(VEHICLE_WIDTH) << order.getVehicle()
             << setw(SERVICE_WIDTH) << order.getService()
             << setw(COST_WIDTH) << fixed << setprecision(2)
             << order.getCost()
             << setw(PRIORITY_WIDTH) << order.getPriority()
             << setw(STATUS_WIDTH)
             << (order.getCompleted() ? "Completed" : "Pending")
             << endl;
    }

    cout << "\nTotal repair orders: " << orders.size() << endl;
}

// buildHashTable() maps repair order IDs to vector indexes
// arguments: constant reference to a vector and reference to a hash table
// returns: nothing
void buildHashTable(const vector<RepairOrder>& orders,
                    unordered_map<int, int>& orderMap) {
    for (int i = 0; i < static_cast<int>(orders.size()); i++) {
        orderMap[orders[i].getId()] = i;
    }
}

// searchOrder() searches for a repair order by its ID
// arguments: constant references to a vector and a hash table
// returns: nothing
void searchOrder(const vector<RepairOrder>& orders,
                 const unordered_map<int, int>& orderMap) {
    int id;

    cout << "Enter repair order ID: ";
    if (!getValidInput(id)) {
        return;
    }

    auto it = orderMap.find(id);

    if (it == orderMap.end()) {
        cout << "Repair order not found." << endl;
        return;
    }

    const RepairOrder& order = orders[it->second];

    cout << "\nRepair Order Found\n";
    cout << "ID: " << order.getId() << endl;
    cout << "Vehicle: " << order.getVehicle() << endl;
    cout << "Service: " << order.getService() << endl;
    cout << "Cost: $" << fixed << setprecision(2)
         << order.getCost() << endl;
    cout << "Priority: " << order.getPriority() << endl;
    cout << "Status: " << (order.getCompleted() ? "Completed" : "Pending")
         << endl;
}

// addRegularRepair() adds a regular repair order to the queue
// arguments: constant references to a vector and a hash table, reference 
//            to a queue
// returns: nothing
void addRegularRepair(const vector<RepairOrder>& orders,
                      const unordered_map<int, int>& orderMap,
                      queue<int>& regularQueue) {
    int id;

    cout << "Enter repair order ID: ";
    if (!getValidInput(id)) {
        return;
    }

    auto it = orderMap.find(id);

    if (it == orderMap.end()) {
        cout << "Repair order not found." << endl;
        return;
    }

    const RepairOrder& order = orders[it->second];

    // Check if the repair order has already been completed
    if (order.getCompleted()) {
        cout << "Repair order already completed." << endl;
        return;
    }

    // Check if the repair order is urgent
    if (order.getPriority() > MAX_REGULAR_PRIORITY) {
        cout << "This is an urgent repair order." << endl;
        return;
    }

    // Check if the repair order is already in the queue
    queue<int> temp = regularQueue;

    while (!temp.empty()) {
        if (temp.front() == id) {
            cout << "Repair order is already in the queue." << endl;
            return;
        }

        temp.pop();
    }

    // Add the repair order to the regular queue
    regularQueue.push(id);

    cout << "Repair order " << id
         << " added to the regular repair queue." << endl;
}

// displayRegularQueue() displays all regular repair orders in the queue
// arguments: constant references to a vector, a hash table, and a queue
// returns: nothing
void displayRegularQueue(const vector<RepairOrder>& orders,
                         const unordered_map<int, int>& orderMap,
                         const queue<int>& regularQueue) {
    if (regularQueue.empty()) {
        cout << "The regular repair queue is empty." << endl;
        return;
    }

    queue<int> temp = regularQueue;

    cout << "\nRegular Repair Queue (Front to Back)\n\n";

    cout << left
         << setw(ID_WIDTH) << "ID"
         << setw(VEHICLE_WIDTH) << "Vehicle"
         << setw(SERVICE_WIDTH) << "Service"
         << setw(COST_WIDTH) << "Cost ($)"
         << setw(PRIORITY_WIDTH) << "Priority" << endl;

    cout << string(ID_WIDTH + VEHICLE_WIDTH + SERVICE_WIDTH +
                   COST_WIDTH + PRIORITY_WIDTH, '-') << endl;

    while (!temp.empty()) {
        int id = temp.front();

        const RepairOrder& order = orders[orderMap.at(id)];

        cout << left
             << setw(ID_WIDTH) << order.getId()
             << setw(VEHICLE_WIDTH) << order.getVehicle()
             << setw(SERVICE_WIDTH) << order.getService()
             << setw(COST_WIDTH) << fixed << setprecision(2)
             << order.getCost()
             << setw(PRIORITY_WIDTH) << order.getPriority()
             << endl;

        temp.pop();
    }

    cout << "\nTotal regular repair orders: "
         << regularQueue.size() << endl;
}

// processRegularRepair() processes the next regular repair order
// arguments: reference to a vector, constant reference to a hash table, 
//            and reference to a queue
// returns: nothing
void processRegularRepair(vector<RepairOrder>& orders,
                          const unordered_map<int, int>& orderMap,
                          queue<int>& regularQueue) {
    if (regularQueue.empty()) {
        cout << "The regular repair queue is empty." << endl;
        return;
    }

    int id = regularQueue.front();

    RepairOrder& order = orders[orderMap.at(id)];

    // Update the repair order status
    order.setCompleted(true);

    // Remove the completed repair order from the queue
    regularQueue.pop();

    cout << "\nRepair Order Completed\n";
    cout << "ID: " << order.getId() << endl;
    cout << "Vehicle: " << order.getVehicle() << endl;
    cout << "Service: " << order.getService() << endl;
    cout << "Cost: $" << fixed << setprecision(2)
         << order.getCost() << endl;
    cout << "Status: Completed" << endl;

    cout << "\nRemaining regular repair orders: "
         << regularQueue.size() << endl;
}

// addUrgentRepair() adds an urgent repair order to the priority queue
// arguments: constant references to a vector and a hash table, 
//            references to a priority queue and a sequence counter
// returns: nothing
void addUrgentRepair(const vector<RepairOrder>& orders,
                     const unordered_map<int, int>& orderMap,
                     priority_queue<UrgentRepair, vector<UrgentRepair>,
                                    CompareUrgentRepair>& urgentQueue,
                     int& urgentSequence) {
    int id;

    cout << "Enter repair order ID: ";
    if (!getValidInput(id)) {
        return;
    }

    auto it = orderMap.find(id);

    if (it == orderMap.end()) {
        cout << "Repair order not found." << endl;
        return;
    }

    const RepairOrder& order = orders[it->second];

    // Check if the repair order has already been completed
    if (order.getCompleted()) {
        cout << "Repair order already completed." << endl;
        return;
    }

    // Check if the repair order is regular
    if (order.getPriority() <= MAX_REGULAR_PRIORITY) {
        cout << "This is a regular repair order." << endl;
        return;
    }

    // Check if the repair order is already in the priority queue
    priority_queue<UrgentRepair, vector<UrgentRepair>,
                   CompareUrgentRepair> temp = urgentQueue;

    while (!temp.empty()) {
        if (temp.top().id == id) {
            cout << "Repair order is already in the priority queue." << endl;
            return;
        }
        temp.pop();
    }

    // Add the repair order to the urgent repair queue
    UrgentRepair repair;
    repair.id = id;
    repair.priority = order.getPriority();
    repair.sequence = urgentSequence;

    urgentQueue.push(repair);
    urgentSequence++;

    cout << "Repair order " << id
         << " added to the urgent repair queue." << endl;
}

// displayUrgentQueue() displays all urgent repair orders by priority
// arguments: constant references to a vector, a hash table, and a priority 
//            queue
// returns: nothing
void displayUrgentQueue(const vector<RepairOrder>& orders,
                        const unordered_map<int, int>& orderMap,
                        const priority_queue<UrgentRepair, vector<UrgentRepair>,
                                             CompareUrgentRepair>& urgentQueue)
{
    if (urgentQueue.empty()) {
        cout << "The urgent repair queue is empty." << endl;
        return;
    }

    priority_queue<UrgentRepair, vector<UrgentRepair>,
                   CompareUrgentRepair> temp = urgentQueue;

    cout << "\nUrgent Repair Queue (Highest Priority First)\n\n";

    cout << left
         << setw(ID_WIDTH) << "ID"
         << setw(VEHICLE_WIDTH) << "Vehicle"
         << setw(SERVICE_WIDTH) << "Service"
         << setw(COST_WIDTH) << "Cost ($)"
         << setw(PRIORITY_WIDTH) << "Priority" << endl;

    cout << string(ID_WIDTH + VEHICLE_WIDTH + SERVICE_WIDTH +
                   COST_WIDTH + PRIORITY_WIDTH, '-') << endl;

    while (!temp.empty()) {
        int id = temp.top().id;

        const RepairOrder& order = orders[orderMap.at(id)];

        cout << left
             << setw(ID_WIDTH) << order.getId()
             << setw(VEHICLE_WIDTH) << order.getVehicle()
             << setw(SERVICE_WIDTH) << order.getService()
             << setw(COST_WIDTH) << fixed << setprecision(2)
             << order.getCost()
             << setw(PRIORITY_WIDTH) << order.getPriority()
             << endl;

        temp.pop();
    }

    cout << "\nTotal urgent repair orders: "
         << urgentQueue.size() << endl;
}

// processUrgentRepair() processes the highest priority repair order
// arguments: reference to a vector, constant reference to a hash table, 
//            and reference to a priority queue
// returns: nothing
void processUrgentRepair(vector<RepairOrder>& orders,
                         const unordered_map<int, int>& orderMap,
                         priority_queue<UrgentRepair, vector<UrgentRepair>,
                                        CompareUrgentRepair>& urgentQueue) {
    if (urgentQueue.empty()) {
        cout << "The urgent repair queue is empty." << endl;
        return;
    }

    int id = urgentQueue.top().id;

    RepairOrder& order = orders[orderMap.at(id)];

    // Update the repair order status
    order.setCompleted(true);

    // Remove the completed repair order from the priority queue
    urgentQueue.pop();

    cout << "\nUrgent Repair Order Completed\n";
    cout << "ID: " << order.getId() << endl;
    cout << "Vehicle: " << order.getVehicle() << endl;
    cout << "Service: " << order.getService() << endl;
    cout << "Cost: $" << fixed << setprecision(2) << order.getCost() << endl;
    cout << "Priority: " << order.getPriority() << endl;
    cout << "Status: Completed" << endl;

    cout << "\nRemaining urgent repair orders: " << urgentQueue.size() << endl;
}

// getValidInput() validates integer input from the user
// arguments: reference to an integer
// returns: true if the input is valid, false otherwise
bool getValidInput(int& value) {
    int number;
    string extra;

    if (!(cin >> number)) {
        if (cin.eof() || cin.bad()) {
            return false;
        }

        cin.clear();
        getline(cin, extra);

        cout << "Invalid input." << endl;
        return false;
    }

    getline(cin, extra);

    if (!extra.empty()) {
        cout << "Invalid input." << endl;
        return false;
    }

    value = number;

    return true;
}