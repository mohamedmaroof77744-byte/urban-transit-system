#pragma once
#include <iostream>
#include <string>
using namespace std;

class Trip {
public:
    int tripId;
    string routeName;
    string departureTime;
    double fare;
    int availableSeats;

    Trip() : tripId(0), routeName(""), departureTime(""), fare(0.0), availableSeats(0) {}
    Trip(int id, string route, string time, double f, int seats)
        : tripId(id), routeName(route), departureTime(time), fare(f), availableSeats(seats) {}

    bool operator==(const Trip& other) const {
        return tripId == other.tripId;
    }

    bool operator<(const Trip& other) const {
        return tripId < other.tripId;
    }

    void display() const {
        cout << "[Trip #" << tripId << "] Route: " << routeName
             << " | Time: " << departureTime
             << " | Fare: " << fare
             << " | Seats: " << availableSeats << endl;
    }
};