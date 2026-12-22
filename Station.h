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

    Station(int id, const string& n, int order)
        : stationId(id), name(n), orderIndex(order) {
        if (stationId < 0) {
            stationId = 0;
        }
        if (orderIndex < 0) {
            orderIndex = 0;
        }
    }

    bool isValid() const {
        return stationId > 0 && !name.empty() && orderIndex >= 0;
    }

    bool operator==(const Station& other) const {
        return stationId == other.stationId;
    }

    bool operator!=(const Station& other) const {
        return !(*this == other);
    }

    bool operator<(const Station& other) const {
        if (orderIndex != other.orderIndex) {
            return orderIndex < other.orderIndex;
        }
        return stationId < other.stationId;
    }

    bool operator>(const Station& other) const {
        return other < *this;
    }

    void display() const {
        cout << "[Station #" << stationId << "] " << name
             << " (Order: " << orderIndex << ")" << endl;
    }
};