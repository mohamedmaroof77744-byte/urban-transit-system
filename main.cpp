#ifdef _WIN32
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
#endif
#include <iostream>
#include <string>
#include <limits>
#include "UrbanTransitSystem.h"
using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void seedSampleData(UrbanTransitSystem& sys) {
    sys.addStationEnd(1, "6th of October", 1);
    sys.addStationEnd(2, "Mall of Egypt", 2);
    sys.addStationEnd(3, "Smart Village", 3);
    sys.addStationEnd(4, "New cairo", 4);

    sys.addTrip(101, "October - District5", "07:30", 60.0, 12);
    sys.addTrip(102, "October - Smart Village", "07:30", 25.0, 12);
    sys.addTrip(103, "October - Ramses", "08:15", 30.0, 20);
    sys.addTrip(104, "Zayed - Maadi", "09:00", 50.0, 10);
}

void printMenu() {
    cout << "\n================ URBAN TRANSIT SYSTEM ================" << endl;
    cout << "1.  Add Station " << endl;
    cout << "2.  Display Stations (Forward)" << endl;
    cout << "3.  Display Stations (Backward)" << endl;
    cout << "4.  Add Trip" << endl;
    cout << "5.  Search Trip by ID" << endl;
    cout << "6.  Display Trips Sorted by ID (AVL)" << endl;
    cout << "7.  Book Ticket (Queue + History)" << endl;
    cout << "8.  Board Next Passenger (Dequeue)" << endl;
    cout << "9.  Display Booking Queue" << endl;
    cout << "10. Undo Last Action (Pop Stack)" << endl;
    cout << "11. Display Action History" << endl;
    cout << "12. Sort Trips: Fare (Asc) then Time (Asc)" << endl;
    cout << "13. Sort Trips: Seats (Desc) then Fare (Asc)" << endl;
    cout << "14. Filter Tickets by Trip ID" << endl;
    cout << "15. Filter Tickets by Status" << endl;
    cout << "0.  Exit" << endl;
    cout << "======================================================" << endl;
    cout << "Enter choice: ";
}

int main() {
    UrbanTransitSystem sys;
    seedSampleData(sys);

    int choice = -1;
    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        clearInput();

        if (choice == 0) {
            cout << "Exiting UrbanTransitSystem. Goodbye" << endl;
            break;
        }

        switch (choice) {
            case 1: {
                int id, order;
                string name;
                cout << "Station ID: "; cin >> id; clearInput();
                cout << "Station Name: "; getline(cin, name);
                cout << "Order Index: "; cin >> order; clearInput();
                sys.addStationEnd(id, name, order);
                break;
            }
            case 2:
                sys.displayStationsForward();
                break;
            case 3:
                sys.displayStationsBackward();
                break;
            case 4: {
                int id, seats;
                string route, time;
                double fare;
                cout << "Trip ID: "; cin >> id; clearInput();
                cout << "Route Name: "; getline(cin, route);
                cout << "Departure Time (08:30): "; getline(cin, time);
                cout << "Fare: "; cin >> fare;
                cout << "Available Seats: "; cin >> seats; clearInput();
                sys.addTrip(id, route, time, fare, seats);
                break;
            }
            case 5: {
                int id;
                cout << "Enter Trip ID to search: "; cin >> id; clearInput();
                sys.searchTrip(id);
                break;
            }
            case 6:
                sys.displayTripsSortedById();
                break;
            case 7: {
                int ticketId, tripId;
                string passenger;
                cout << "Ticket ID: "; cin >> ticketId; clearInput();
                cout << "Passenger Name: "; getline(cin, passenger);
                cout << "Trip ID: "; cin >> tripId; clearInput();
                sys.bookTicket(ticketId, passenger, tripId);
                break;
            }
            case 8:
                sys.boardNextPassenger();
                break;
            case 9:
                sys.displayQueue();
                break;
            case 10:
                sys.undoLastAction();
                break;
            case 11:
                sys.displayHistory();
                break;
            case 12:
                sys.showTripsByFareThenTime();
                break;
            case 13:
                sys.showTripsBySeatsThenFare();
                break;
            case 14: {
                int tripId;
                cout << "Enter Trip ID: "; cin >> tripId; clearInput();
                sys.filterTicketsByTrip(tripId);
                break;
            }
            case 15: {
                string status;
                cout << "Enter Status (Booked / Boarded / Cancelled): ";
                getline(cin, status);
                sys.filterTicketsByStatus(status);
                break;
            }
            default:
                cout << "Invalid choice. Try again." << endl;
                break;
        }
    }

    return 0;
}