#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "Station.h"
#include "Trip.h"
#include "Ticket.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "AVLTree.h"
#include "TransitAnalytics.h"
using namespace std;

class UrbanTransitSystem {
private:
    DoublyLinkedList<Station> stations;
    AVLTree<Trip> trips;
    Queue<Ticket> bookingQueue;
    Stack<Ticket> actionHistory;

    static const int MAX_TICKETS = 500;
    Ticket allTickets[MAX_TICKETS];
    int ticketCount;

    static const int MAX_TRIPS = 200;
    Trip allTripsArr[MAX_TRIPS];
    int tripArrCount;

    void recordTicket(const Ticket& tk) {
        for (int i = 0; i < ticketCount; i++) {
            if (allTickets[i].ticketId == tk.ticketId) {
                allTickets[i] = tk;
                return;
            }
        }
        if (ticketCount < MAX_TICKETS) {
            allTickets[ticketCount++] = tk;
        }
    }

    void syncTripToArray(const Trip& tr) {
        for (int i = 0; i < tripArrCount; i++) {
            if (allTripsArr[i].tripId == tr.tripId) {
                allTripsArr[i] = tr;
                return;
            }
        }
        if (tripArrCount < MAX_TRIPS) {
            allTripsArr[tripArrCount++] = tr;
        }
    }

public:
    UrbanTransitSystem() : ticketCount(0), tripArrCount(0) {}

//DoublyLinkedList stations
    void addStationEnd(int id, const string& name, int orderIndex) {
        stations.append(Station(id, name, orderIndex));
        cout << "Station added to end of route." << endl;
    }

    void addStationAt(int index, int id, const string& name, int orderIndex) {
        stations.add(index, Station(id, name, orderIndex));
        cout << "Station inserted at index " << index << "." << endl;
    }

    void removeStationAt(int index) {
        try {
            Station removed = stations.removeAt(index);
            cout << "Removed station: " << removed.name << endl;
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void displayStationsForward() const {
        cout << "\n=== Route Stations (Forward) ===" << endl;
        stations.printForward();
    }

    void displayStationsBackward() const {
        cout << "\n=== Route Stations (Backward) ===" << endl;
        stations.printBackward();
    }

    // trip AVLTree
    void addTrip(int tripId, const string& routeName, const string& departureTime, double fare, int seats) {
        Trip newTrip(tripId, routeName, departureTime, fare, seats);
        trips.insert(newTrip);
        syncTripToArray(newTrip);
        cout << "Trip #" << tripId << " added/updated in AVL index." << endl;
    }

    void searchTrip(int tripId) const {
        Trip key(tripId, "", "", 0.0, 0);
        Trip found;
        if (trips.search(key, found)) {
            cout << "\n=== Trip Found ===" << endl;
            found.display();
        } else {
            cout << "Trip #" << tripId << " not found." << endl;
        }
    }

    void removeTrip(int tripId) {
        Trip key(tripId, "", "", 0.0, 0);
        if (!trips.contains(key)) {
            cout << "Trip #" << tripId << " not found." << endl;
            return;
        }
        trips.remove(key);
        for (int i = 0; i < tripArrCount; i++) {
            if (allTripsArr[i].tripId == tripId) {
                for (int j = i; j < tripArrCount - 1; j++) {
                    allTripsArr[j] = allTripsArr[j + 1];
                }
                tripArrCount--;
                break;
            }
        }
        cout << "Trip #" << tripId << " removed." << endl;
    }

    void displayTripsSortedById() const {
        cout << "\n=== Trips Sorted by ID (AVL Inorder) ===" << endl;
        trips.inorder();
    }

    // booking queue and action history Stack
    void bookTicket(int ticketId, const string& passengerName, int tripId) {
        Trip key(tripId, "", "", 0.0, 0);
        Trip targetTrip;
        if (!trips.search(key, targetTrip)) {
            cout << "Cannot book: Trip #" << tripId << " does not exist." << endl;
            return;
        }
        if (targetTrip.availableSeats <= 0) {
            cout << "Cannot book: Trip #" << tripId << " has no available seats." << endl;
            return;
        }

        targetTrip.availableSeats--;
        trips.insert(targetTrip);
        syncTripToArray(targetTrip);

        Ticket newTicket(ticketId, passengerName, tripId, targetTrip.fare, "Booked");
        bookingQueue.enqueue(newTicket);
        actionHistory.push(newTicket);
        recordTicket(newTicket);

        cout << "Ticket #" << ticketId << " booked and added to passenger queue." << endl;
    }

    void boardNextPassenger() {
        try {
            Ticket nextTicket = bookingQueue.dequeue();
            nextTicket.status = "Boarded";
            recordTicket(nextTicket);
            actionHistory.push(nextTicket);

            cout << "\n=== Passenger Boarded (FIFO) ===" << endl;
            nextTicket.display();
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void displayQueue() const {
        cout << "\n=== Passenger Booking Queue ===" << endl;
        bookingQueue.display();
    }

    void undoLastAction() {
        try {
            Ticket last = actionHistory.pop();

            // undo Cancelled
            if (last.status == "Booked") {
                last.status = "Cancelled";
                recordTicket(last);

                Trip key(last.tripId, "", "", 0.0, 0);
                Trip tr;
                if (trips.search(key, tr)) {
                    tr.availableSeats++;
                    trips.insert(tr);
                    syncTripToArray(tr);
                }
            }

            cout << "\n=== Undo Executed on Last Action ===" << endl;
            last.display();
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    void displayHistory() const {
        cout << "\n=== Action History Stack (LIFO) ===" << endl;
        actionHistory.display();
    }

    // filter and sort TransitAnalytic
    void showTripsByFareThenTime() {
        if (tripArrCount == 0) {
            cout << "No trips available to sort." << endl;
            return;
        }
        Trip copyArr[MAX_TRIPS];
        for (int i = 0; i < tripArrCount; i++) copyArr[i] = allTripsArr[i];

        TransitAnalytics::sortTripsByFareThenTime(copyArr, tripArrCount);
        cout << "\n=== Trips Sorted by Fare (Asc), then Departure Time ===" << endl;
        for (int i = 0; i < tripArrCount; i++) copyArr[i].display();
    }

    void showTripsBySeatsThenFare() {
        if (tripArrCount == 0) {
            cout << "No trips available to sort." << endl;
            return;
        }
        Trip copyArr[MAX_TRIPS];
        for (int i = 0; i < tripArrCount; i++) copyArr[i] = allTripsArr[i];

        TransitAnalytics::sortTripsBySeatsDescThenFareAsc(copyArr, tripArrCount);
        cout << "\n=== Trips Sorted by Available Seats (Desc), then Fare (Asc) ===" << endl;
        for (int i = 0; i < tripArrCount; i++) copyArr[i].display();
    }

    void filterTicketsByTrip(int tripId) const {
        TransitAnalytics::filterTicketsByTrip(allTickets, ticketCount, tripId);
    }

    void filterTicketsByStatus(const string& status) const {
        TransitAnalytics::filterTicketsByStatus(allTickets, ticketCount, status);
    }
};