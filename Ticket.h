#pragma once
#include <iostream>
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
    Ticket(int id, string passenger, int tId, double p, string st = "Booked")
        : ticketId(id), passengerName(passenger), tripId(tId), price(p), status(st) {}

    bool operator==(const Ticket& other) const {
        return ticketId == other.ticketId;
    }

    bool operator<(const Ticket& other) const {
        return ticketId < other.ticketId;
    }

    void display() const {
        cout << "[Ticket #" << ticketId << "] Passenger: " << passengerName
             << " | Trip #" << tripId
             << " | Price: " << price
             << " | Status: " << status << endl;
    }
};