#include "../include/ui.h"
#include "../include/constants.h"

#include <iostream>
#include <iomanip>
#include <tuple>
#include <limits>
#include <string>
#include <vector>

using namespace std;

// ─── Terminal helpers ────
void clearScreen() {
#ifdef _WIN32
    std::ignore = system("cls");
#else
    std::ignore = system("clear");
#endif
}

void pause() {
    cout << DIM << "\n  Press Enter to continue..." << RST;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void hline(char c, int w) {
    cout << DIM;
    for (int i = 0; i < w; i++) cout << c;
    cout << RST << "\n";
}

void printHeader() {
    clearScreen();
    cout << "\n";
    hline('=');
    cout << YLW << BLD
         << "    🚇  METRO RAIL BOOKING  |  Rapid Transit System\n"
         << RST;
    hline('=');
    cout << "\n";
}

// ─── Input helpers ─────
int getInt(const string& prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) { cin.ignore(); return v; }
        cout << RED << "  Invalid. Enter " << lo << "-" << hi << ".\n" << RST;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getStr(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ─── Metro map display ────
void showMap(const MetroGraph& g) {
    cout << BLD << WHT << "  METRO NETWORK MAP\n\n" << RST;

    cout << RED  << "  [RED]   " << RST
         << "Airport --- Central Park* --- City Hall* --- Old Market --- Stadium\n";
    cout << BLU  << "  [BLUE]  " << RST
         << "University --- City Hall* --- Tech Hub* --- Mall --- Riverside*\n";
    cout << GRN  << "  [GREEN] " << RST
         << "Central Park* --- Tech Hub* --- Museum --- Harbor --- Riverside*\n";

    cout << "\n" << DIM << "  * = Interchange station\n" << RST << "\n";

    cout << DIM << "  All " << g.numStations << " stations:\n" << RST;
    for (int i = 0; i < g.numStations; i++) {
        cout << "  " << CYN << "[" << setw(2) << i + 1 << "]" << RST
             << "  " << LINE_COLORS[g.stations[i].primaryLine]
             << left << setw(18) << g.stations[i].name << RST;
        if (g.stations[i].isInterchange)
            cout << YLW << " interchange" << RST;
        cout << "\n";
    }
    cout << "\n";
}

// ─── Route display ──────
void showRoute(const MetroGraph& g, const vector<int>& path, int fare) {
    cout << BLD << WHT << "\n  ROUTE FOUND\n" << RST;
    hline();
    for (int i = 0; i < (int)path.size(); i++) {
        int idx = path[i];
        cout << "  " << LINE_COLORS[g.stations[idx].primaryLine]
             << "o" << RST << "  " << g.stations[idx].name;
        if (g.stations[idx].isInterchange)
            cout << YLW << " [interchange]" << RST;
        cout << "\n";
        if (i < (int)path.size() - 1) cout << "  |\n";
    }
    hline();
    int stops = (int)path.size() - 1;
    cout << "  Stops : " << stops << "\n";
    cout << "  Fare  : " << YLW << "Rs." << fare << RST << "\n\n";
}

// ─── Ticket printer ────
void printTicket(const MetroGraph& g, const Booking& b, int seatNo) {
    cout << "\n" << YLW << BLD;
    cout << "  +------------------------------------------------+\n";
    cout << "  |     METRO RAIL  --  BOOKING CONFIRMED          |\n";
    cout << "  +------------------------------------------------+\n";
    cout << RST;

    auto row = [&](const string& k, const string& v) {
        string line = k + v;
        int pad = 46 - (int)line.size();
        cout << YLW << "  |  " << RST << DIM << k << RST << v
             << string(max(0, pad), ' ') << YLW << "|\n" << RST;
    };

    row("PNR        : ", b.pnr);
    row("Passenger  : ", b.passengerName);
    row("From       : ", g.stations[b.fromIdx].name);
    row("To         : ", g.stations[b.toIdx].name);
    row("Stops      : ", to_string(b.numStops));
    row("Seat No.   : ", to_string(seatNo));
    row("Date       : ", b.date);
    row("Time       : ", b.time);

    cout << YLW << "  +------------------------------------------------+\n" << RST;
    string fareStr = "Fare       : Rs." + to_string(b.fare);
    int pad2 = 46 - (int)fareStr.size();
    cout << YLW << "  |  " << RST << BLD << YLW << fareStr
         << string(max(0, pad2), ' ') << YLW << "|\n" << RST;
    cout << YLW << "  +------------------------------------------------+\n" << RST;
    cout << GRN << "\n  Booking confirmed. Have a safe journey!\n\n" << RST;
}

// ─── Main menu ──
void mainMenu() {
    cout << BLD << WHT << "  MAIN MENU\n\n" << RST;
    cout << "  " << CYN << "[1]" << RST << "  Book a Ticket\n";
    cout << "  " << CYN << "[2]" << RST << "  View Metro Map\n";
    cout << "  " << CYN << "[3]" << RST << "  Find Shortest Route\n";
    cout << "  " << CYN << "[4]" << RST << "  View My Booking (PNR)\n";
    cout << "  " << CYN << "[5]" << RST << "  View All Bookings\n";
    cout << "  " << CYN << "[6]" << RST << "  Exit\n\n";
}

// ─── Station selector ────
int chooseStation(const MetroGraph& g, const string& role, int exclude) {
    cout << YLW << "  " << role << ":\n" << RST;
    for (int i = 0; i < g.numStations; i++) {
        if (i == exclude) continue;
        cout << "  " << CYN << "[" << setw(2) << i + 1 << "]" << RST
             << "  " << LINE_COLORS[g.stations[i].primaryLine]
             << left << setw(18) << g.stations[i].name << RST;
        if (g.stations[i].isInterchange)
            cout << DIM << " interchange" << RST;
        cout << "\n";
    }
    cout << "\n";
    return getInt(string(YLW) + "  Select station: " + RST, 1, g.numStations) - 1;
}
