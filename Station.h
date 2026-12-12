#pragma once
#include <iostream>
#include <string>
using namespace std;

class Station {
public:
    int stationId;
    string name;
    int orderIndex;

    Station() : stationId(0), name(""), orderIndex(0) {}
    Station(int id, string n, int order)
        : stationId(id), name(n), orderIndex(order) {}

    bool operator==(const Station& other) const {
        return stationId == other.stationId;
    }

    bool operator<(const Station& other) const {
        return orderIndex < other.orderIndex;
    }

    void display() const {
        cout << "[Station #" << stationId << "] " << name
             << " (Order: " << orderIndex << ")" << endl;
    }
};