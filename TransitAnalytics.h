#pragma once
#include <iostream>
#include <string>
#include "Trip.h"
#include "Ticket.h"
using namespace std;

class TransitAnalytics {
public:
    
    static void sortTripsByFareThenTime(Trip trips[], int size) {
        for (int i = 0; i < size - 1; i++) {
            int minIdx = i;
            for (int j = i + 1; j < size; j++) {
                bool shouldSwap = false;
                if (trips[j].fare < trips[minIdx].fare) {
                    shouldSwap = true;
                } else if (trips[j].fare == trips[minIdx].fare &&
                           trips[j].departureTime < trips[minIdx].departureTime) {
                    shouldSwap = true;
                }

                if (shouldSwap) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                Trip temp = trips[i];
                trips[i] = trips[minIdx];
                trips[minIdx] = temp;
            }
        }
    }

   
    static void sortTripsBySeatsDescThenFareAsc(Trip trips[], int size) {
        for (int i = 0; i < size - 1; i++) {
            int bestIdx = i;
            for (int j = i + 1; j < size; j++) {
                bool shouldSwap = false;
                if (trips[j].availableSeats > trips[bestIdx].availableSeats) {
                    shouldSwap = true;
                } else if (trips[j].availableSeats == trips[bestIdx].availableSeats &&
                           trips[j].fare < trips[bestIdx].fare) {
                    shouldSwap = true;
                }

                if (shouldSwap) {
                    bestIdx = j;
                }
            }
            if (bestIdx != i) {
                Trip temp = trips[i];
                trips[i] = trips[bestIdx];
                trips[bestIdx] = temp;
            }
        }
    }

    
    static void filterTicketsByTrip(const Ticket tickets[], int size, int targetTripId) {
        bool found = false;
        cout << " Tickets for Trip " << targetTripId << " " << endl;
        for (int i = 0; i < size; i++) {
            if (tickets[i].tripId == targetTripId) {
                tickets[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "No tickets found for Trip " << targetTripId << "." << endl;
        }
    }

    
    static void filterTicketsByStatus(const Ticket tickets[], int size, const string& targetStatus) {
        bool found = false;
        cout << " Tickets with Status: " << targetStatus << " " << endl;
        for (int i = 0; i < size; i++) {
            if (tickets[i].status == targetStatus) {
                tickets[i].display();
                found = true;
            }
        }
        if (!found) {
            cout << "No tickets found with status '" << targetStatus << "'." << endl;
        }
    }
};