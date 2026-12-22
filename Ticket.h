#pragma once
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Ticket {
public:
    int ticketId;
    string passengerName;
    int tripId;
    double price;
    string status;

    Ticket() : ticketId(0), passengerName(""), tripId(0), price(0.0), status("Booked") {}

    Ticket(int id, const string& passenger, int tId, double p, const string& st = "Booked")
        : ticketId(id), passengerName(passenger), tripId(tId), price(p), status(st) {
        if (ticketId < 0) {
            ticketId = 0;
        }
        if (tripId < 0) {
            tripId = 0;
        }
        if (price < 0.0) {
            price = 0.0;
        }
        if (status.empty()) {
            status = "Booked";
        }
    }

    bool isValid() const {
        return ticketId > 0 && !passengerName.empty() && tripId > 0 && price >= 0.0
               && (status == "Booked" || status == "Boarded" || status == "Cancelled");
    }

    bool isBooked() const    { return status == "Booked"; }
    bool isBoarded() const   { return status == "Boarded"; }
    bool isCancelled() const { return status == "Cancelled"; }

    void markBoarded()   { status = "Boarded"; }
    void markCancelled() { status = "Cancelled"; }

    bool operator==(const Ticket& other) const {
        return ticketId == other.ticketId;
    }

    bool operator!=(const Ticket& other) const {
        return !(*this == other);
    }

    bool operator<(const Ticket& other) const {
        return ticketId < other.ticketId;
    }

    bool operator>(const Ticket& other) const {
        return other < *this;
    }

    void display() const {
        cout << "[Ticket #" << ticketId << "] Passenger: " << passengerName
             << " | Trip #" << tripId
             << " | Price: " << fixed << setprecision(2) << price << " EGP"
             << " | Status: " << status << endl;
    }
};