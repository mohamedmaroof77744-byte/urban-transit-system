#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Trip {
public:
    int tripId;
    string routeName;
    string departureTime;
    double fare;
    int availableSeats;

    Trip() : tripId(0), routeName(""), departureTime("00:00"), fare(0.0), availableSeats(0) {}

    Trip(int id, const string& route, const string& time, double f, int seats)
        : tripId(id), routeName(route), departureTime(time), fare(f), availableSeats(seats) {
        if (tripId < 0) {
            tripId = 0;
        }
        if (fare < 0.0) {
            fare = 0.0;
        }
        if (availableSeats < 0) {
            availableSeats = 0;
        }
    }

    bool isValid() const {
        return tripId > 0 && !routeName.empty() && !departureTime.empty()
               && fare >= 0.0 && availableSeats >= 0;
    }

    bool hasAvailableSeats() const {
        return availableSeats > 0;
    }

    bool reserveSeat() {
        if (availableSeats <= 0) {
            return false;
        }
        availableSeats--;
        return true;
    }

    void releaseSeat() {
        availableSeats++;
    }

    bool operator==(const Trip& other) const {
        return tripId == other.tripId;
    }

    bool operator!=(const Trip& other) const {
        return !(*this == other);
    }

    bool operator<(const Trip& other) const {
        return tripId < other.tripId;
    }

    bool operator>(const Trip& other) const {
        return other < *this;
    }

    void display() const {
        cout << "[Trip #" << tripId << "] Route: " << routeName
             << " | Time: " << departureTime
             << " | Fare: " << fixed << setprecision(2) << fare << " EGP"
             << " | Seats: " << availableSeats << endl;
    }
};