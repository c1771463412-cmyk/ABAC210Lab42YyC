#ifndef REPAIRORDER_H
#define REPAIRORDER_H

#include <string>
using namespace std;

class RepairOrder {
private:
    int id;
    string vehicle;
    string service;
    double cost;
    int priority;
    bool completed;

public:
    // constructor
    RepairOrder(int i, string v, string s, double c, int p) {
        id = i;
        vehicle = v;
        service = s;
        cost = c;
        priority = p;
        completed = false;
    }

    // getters
    int getId() const { return id; }
    string getVehicle() const { return vehicle; }
    string getService() const { return service; }
    double getCost() const { return cost; }
    int getPriority() const { return priority; }
    bool getCompleted() const { return completed; }

    // setter
    void setCompleted(bool c) { completed = c; }
};

#endif