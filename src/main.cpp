#include "include/metro_graph.h"
#include "include/seat_manager.h"
#include "include/booking_manager.h"
#include "include/ui.h"
#include "include/constants.h"

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

int main() {
    // ── Initialise subsystems ──
    MetroGraph     graph   = buildNetwork();
    SeatManager    seats(SEATS_PER_TRAIN);
    BookingManager bookMgr;

    // ── Startup: verify graph connectivity via BFS ────
    if (!graph.isConnected()) {
        cout << RED << "ERROR: Metro network is not fully connected.\n" << RST;
        return 1;
    }

    // ── Main loop ─────
    while (true) {
        printHeader();
        mainMenu();
        int choice = getInt(string(YLW) + "  Enter choice: " + RST, 1, 6);

        // ── 1. Book a Ticket ───
        if (choice == 1) {
            printHeader();
            cout << BLD << "  BOOK A TICKET\n\n" << RST;
            showMap(graph);

            int fromIdx = chooseStation(graph, "FROM STATION");

            printHeader();
            cout << BLD << "  BOOK A TICKET\n\n" << RST;
            cout << "  FROM : " << GRN << graph.stations[fromIdx].name << "\n\n" << RST;
            int toIdx = chooseStation(graph, "TO STATION", fromIdx);

            // Run Dijkstra
            auto [dist, prev] = graph.dijkstra(fromIdx);
            if (dist[toIdx] == INF) {
                cout << RED << "\n  No route found between stations.\n" << RST;
                pause(); continue;
            }

            vector<int> path  = graph.getPath(prev, toIdx);
            int         stops = dist[toIdx];
            int         fare  = graph.fare(stops);

            printHeader();
            showRoute(graph, path, fare);

            // Seat availability check
            if (seats.availableSeats() == 0) {
                cout << RED << "  No seats available on this train.\n" << RST;
                pause(); continue;
            }
            cout << "  Available seats: " << GRN
                 << seats.availableSeats() << RST << "\n\n";

            // Passenger details
            string name = getStr(string(YLW) + "  Passenger name      : " + RST);
            while (name.empty()) {
                cout << RED << "  Name cannot be empty.\n" << RST;
                name = getStr(string(YLW) + "  Passenger name      : " + RST);
            }
            string date = getStr(string(YLW) + "  Journey date (DD-MM-YYYY): " + RST);

            // Confirm
            cout << "\n  Booking for " << BLD << name << RST
                 << "  |  Fare: " << YLW << "Rs." << fare << RST
                 << "  ?  [1] Yes   [2] No\n";
            if (getInt("  Choice: ", 1, 2) == 2) {
                cout << RED << "  Booking cancelled.\n" << RST;
                pause(); continue;
            }

            // Commit
            string   pnr    = bookMgr.addBooking(name, fromIdx, toIdx,
                                                  path, stops, fare, date);
            int      seatNo = seats.bookSeat(name);
            Booking* b      = bookMgr.findByPNR(pnr);

            printHeader();
            printTicket(graph, *b, seatNo);
            pause();
        }

        // ── 2. View Metro Map ───
        else if (choice == 2) {
            printHeader();
            showMap(graph);
            pause();
        }

        // ── 3. Find Shortest Route (no booking) ───
        else if (choice == 3) {
            printHeader();
            cout << BLD << "  FIND SHORTEST ROUTE\n\n" << RST;
            showMap(graph);

            int fromIdx = chooseStation(graph, "FROM STATION");

            printHeader();
            cout << BLD << "  FIND SHORTEST ROUTE\n\n" << RST;
            cout << "  FROM : " << GRN << graph.stations[fromIdx].name << "\n\n" << RST;
            int toIdx = chooseStation(graph, "TO STATION", fromIdx);

            auto [dist, prev] = graph.dijkstra(fromIdx);
            if (dist[toIdx] == INF) {
                cout << RED << "\n  No route found.\n" << RST;
            } else {
                vector<int> path = graph.getPath(prev, toIdx);
                showRoute(graph, path, graph.fare(dist[toIdx]));
            }
            pause();
        }

        // ── 4. View Booking by PNR ───
        else if (choice == 4) {
            printHeader();
            cout << BLD << "  VIEW BOOKING\n\n" << RST;
            string   pnr = getStr(string(YLW) + "  Enter PNR: " + RST);
            Booking* b   = bookMgr.findByPNR(pnr);

            if (!b) {
                cout << RED << "\n  PNR not found.\n" << RST;
            } else {
                cout << "\n";
                hline();
                cout << "  PNR       : " << BLD << b->pnr    << RST << "\n"
                     << "  Passenger : " << b->passengerName  << "\n"
                     << "  From      : " << graph.stations[b->fromIdx].name << "\n"
                     << "  To        : " << graph.stations[b->toIdx].name   << "\n"
                     << "  Stops     : " << b->numStops        << "\n"
                     << "  Fare      : " << YLW << "Rs." << b->fare << RST  << "\n"
                     << "  Date      : " << b->date             << "\n"
                     << "\n  Route:\n";
                for (int i = 0; i < (int)b->route.size(); i++)
                    cout << "    " << i + 1 << ". "
                         << graph.stations[b->route[i]].name << "\n";
                hline();
            }
            pause();
        }

        // ── 5. View All Bookings ───
        else if (choice == 5) {
            printHeader();
            cout << BLD << "  ALL BOOKINGS\n\n" << RST;
            const auto& all = bookMgr.all();

            if (all.empty()) {
                cout << DIM << "  No bookings yet.\n" << RST;
            } else {
                cout << "  " << DIM << left
                     << setw(14) << "PNR"
                     << setw(20) << "Passenger"
                     << setw(18) << "From"
                     << setw(18) << "To"
                     << setw(8)  << "Fare"
                     << RST << "\n";
                hline();
                for (auto& b : all) {
                    cout << "  " << left
                         << setw(14) << b.pnr
                         << setw(20) << b.passengerName
                         << setw(18) << graph.stations[b.fromIdx].name
                         << setw(18) << graph.stations[b.toIdx].name
                         << "Rs." << b.fare << "\n";
                }
            }
            cout << "\n  Available seats: " << GRN
                 << seats.availableSeats() << "/" << seats.totalSeats()
                 << RST << "\n";
            pause();
        }

        // ── 6. Exit ─
        else {
            cout << YLW << "\n  Thank you for using Metro Rail. Safe travels!\n\n" << RST;
            break;
        }
    }

    return 0;
}
