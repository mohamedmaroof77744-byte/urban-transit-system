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

const string RESET  = "\033[0m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN   = "\033[36m";

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void seedSampleData(UrbanTransitSystem& sys) {
    sys.addStationEnd(1, "6th of October", 1);
    sys.addStationEnd(2, "Mall of Egypt", 2);
    sys.addStationEnd(3, "Smart Village", 3);
    sys.addStationEnd(4, "New Cairo", 4);

    sys.addTrip(101, "October - District5", "07:30", 60.0, 12);
    sys.addTrip(102, "October - Smart Village", "07:30", 25.0, 12);
    sys.addTrip(103, "October - Ramses", "08:15", 30.0, 20);
    sys.addTrip(104, "Zayed - Maadi", "09:00", 50.0, 10);
}

int main() {

#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            #ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
                #define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
            #endif
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif

    UrbanTransitSystem sys;
    seedSampleData(sys);

    int choice;
    int sub;

    while (true) {
        cout << CYAN << "\n================ URBAN TRANSIT SYSTEM ================" << RESET << endl;
        cout << GREEN << "1. " << RESET << "Stations" << endl;
        cout << GREEN << "2. " << RESET << "Trips" << endl;
        cout << GREEN << "3. " << RESET << "Tickets & Boarding" << endl;
        cout << GREEN << "4. " << RESET << "Analytics & Sorting" << endl;
        cout << RED   << "0. " << RESET << "Exit" << endl;
        cout << CYAN  << "======================================================" << RESET << endl;
        cout << YELLOW << "Enter choice: " << RESET;

        if (!(cin >> choice)) {
            clearInput();
            cout << RED << "Invalid input. Please enter a number." << RESET << endl;
            continue;
        }
        clearInput();

        if (choice == 0) {
            cout << GREEN << "Goodbye!" << RESET << endl;
            break;
        }

        switch (choice) {
            case 1: { // -------- Stations Sub-Menu --------
                while (true) {
                    cout << CYAN << "\n--- STATIONS ---" << RESET << endl;
                    cout << GREEN << "1. " << RESET << "Add Station" << endl;
                    cout << GREEN << "2. " << RESET << "Display Stations (Forward)" << endl;
                    cout << GREEN << "3. " << RESET << "Display Stations (Backward)" << endl;
                    cout << RED   << "0. " << RESET << "Back" << endl;
                    cout << YELLOW << "Choice: " << RESET;

                    if (!(cin >> sub)) {
                        clearInput();
                        cout << RED << "Invalid input. Please enter a number." << RESET << endl;
                        continue;
                    }
                    clearInput();
                    if (sub == 0) break;

                    switch (sub) {
                        case 1: {
                            int id, order;
                            string name;
                            cout << "Station ID: ";
                            if (!(cin >> id)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            cout << "Station Name: "; getline(cin, name);
                            cout << "Order Index: ";
                            if (!(cin >> order)) { clearInput(); cout << RED << "Invalid order." << RESET << endl; break; }
                            clearInput();
                            sys.addStationEnd(id, name, order);
                            break;
                        }
                        case 2: sys.displayStationsForward();  break;
                        case 3: sys.displayStationsBackward(); break;
                        default: cout << RED << "Invalid choice." << RESET << endl; break;
                    }
                }
                break;
            }

            case 2: { // -------- Trips Sub-Menu --------
                while (true) {
                    cout << CYAN << "\n--- TRIPS ---" << RESET << endl;
                    cout << GREEN << "1. " << RESET << "Add Trip" << endl;
                    cout << GREEN << "2. " << RESET << "Search Trip by ID" << endl;
                    cout << GREEN << "3. " << RESET << "Display Trips Sorted by ID (AVL)" << endl;
                    cout << RED   << "0. " << RESET << "Back" << endl;
                    cout << YELLOW << "Choice: " << RESET;

                    if (!(cin >> sub)) {
                        clearInput();
                        cout << RED << "Invalid input. Please enter a number." << RESET << endl;
                        continue;
                    }
                    clearInput();
                    if (sub == 0) break;

                    switch (sub) {
                        case 1: {
                            int id, seats;
                            string route, time;
                            double fare;
                            cout << "Trip ID: ";
                            if (!(cin >> id)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            cout << "Route Name: "; getline(cin, route);
                            cout << "Departure Time (08:30): "; getline(cin, time);
                            cout << "Fare: ";
                            if (!(cin >> fare)) { clearInput(); cout << RED << "Invalid fare." << RESET << endl; break; }
                            clearInput();
                            cout << "Available Seats: ";
                            if (!(cin >> seats)) { clearInput(); cout << RED << "Invalid seats." << RESET << endl; break; }
                            clearInput();
                            sys.addTrip(id, route, time, fare, seats);
                            break;
                        }
                        case 2: {
                            int id;
                            cout << "Enter Trip ID to search: ";
                            if (!(cin >> id)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            sys.searchTrip(id);
                            break;
                        }
                        case 3: sys.displayTripsSortedById(); break;
                        default: cout << RED << "Invalid choice." << RESET << endl; break;
                    }
                }
                break;
            }

            case 3: { // -------- Tickets & Boarding Sub-Menu --------
                while (true) {
                    cout << CYAN << "\n--- TICKETS & BOARDING ---" << RESET << endl;
                    cout << GREEN << "1. " << RESET << "Book Ticket (Queue + History)" << endl;
                    cout << GREEN << "2. " << RESET << "Board Next Passenger (Dequeue)" << endl;
                    cout << GREEN << "3. " << RESET << "Display Booking Queue" << endl;
                    cout << GREEN << "4. " << RESET << "Undo Last Action (Pop Stack)" << endl;
                    cout << GREEN << "5. " << RESET << "Display Action History" << endl;
                    cout << RED   << "0. " << RESET << "Back" << endl;
                    cout << YELLOW << "Choice: " << RESET;

                    if (!(cin >> sub)) {
                        clearInput();
                        cout << RED << "Invalid input. Please enter a number." << RESET << endl;
                        continue;
                    }
                    clearInput();
                    if (sub == 0) break;

                    switch (sub) {
                        case 1: {
                            int ticketId, tripId;
                            string passenger;
                            cout << "Ticket ID: ";
                            if (!(cin >> ticketId)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            cout << "Passenger Name: "; getline(cin, passenger);
                            cout << "Trip ID: ";
                            if (!(cin >> tripId)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            sys.bookTicket(ticketId, passenger, tripId);
                            break;
                        }
                        case 2: sys.boardNextPassenger(); break;
                        case 3: sys.displayQueue();       break;
                        case 4: sys.undoLastAction();     break;
                        case 5: sys.displayHistory();     break;
                        default: cout << RED << "Invalid choice." << RESET << endl; break;
                    }
                }
                break;
            }

            case 4: { // -------- Analytics Sub-Menu --------
                while (true) {
                    cout << CYAN << "\n--- ANALYTICS & SORTING ---" << RESET << endl;
                    cout << GREEN << "1. " << RESET << "Sort Trips: Fare (Asc) then Time (Asc)" << endl;
                    cout << GREEN << "2. " << RESET << "Sort Trips: Seats (Desc) then Fare (Asc)" << endl;
                    cout << GREEN << "3. " << RESET << "Filter Tickets by Trip ID" << endl;
                    cout << GREEN << "4. " << RESET << "Filter Tickets by Status" << endl;
                    cout << RED   << "0. " << RESET << "Back" << endl;
                    cout << YELLOW << "Choice: " << RESET;

                    if (!(cin >> sub)) {
                        clearInput();
                        cout << RED << "Invalid input. Please enter a number." << RESET << endl;
                        continue;
                    }
                    clearInput();
                    if (sub == 0) break;

                    switch (sub) {
                        case 1: sys.showTripsByFareThenTime();  break;
                        case 2: sys.showTripsBySeatsThenFare(); break;
                        case 3: {
                            int tripId;
                            cout << "Enter Trip ID: ";
                            if (!(cin >> tripId)) { clearInput(); cout << RED << "Invalid ID." << RESET << endl; break; }
                            clearInput();
                            sys.filterTicketsByTrip(tripId);
                            break;
                        }
                        case 4: {
                            string status;
                            cout << "Enter Status (Booked / Boarded / Cancelled): ";
                            getline(cin, status);
                            sys.filterTicketsByStatus(status);
                            break;
                        }
                        default: cout << RED << "Invalid choice." << RESET << endl; break;
                    }
                }
                break;
            }

            default:
                cout << RED << "Invalid choice. Try again." << RESET << endl;
                break;
        }
    }

    return 0;
}