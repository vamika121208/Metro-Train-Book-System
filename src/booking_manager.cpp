#include "../include/booking_manager.h"

#include <ctime>
#include <cstdlib>

using namespace std;

string BookingManager::genPNR() {
    srand((unsigned)time(nullptr) + rand());
    string p = "MET";
    for (int i = 0; i < 7; i++)
        p += (char)('0' + rand() % 10);
    return p;
}

string BookingManager::currentTime() {
    time_t t  = time(nullptr);
    tm*    lt = localtime(&t);
    char   buf[6];
    strftime(buf, sizeof(buf), "%H:%M", lt);
    return buf;
}

string BookingManager::addBooking(const string& name,
                                   int from, int to,
                                   const vector<int>& route,
                                   int stops, int fare,
                                   const string& date) {
    Booking b;
    b.pnr           = genPNR();
    b.passengerName = name;
    b.fromIdx       = from;
    b.toIdx         = to;
    b.route         = route;
    b.numStops      = stops;
    b.fare          = fare;
    b.date          = date;
    b.time          = currentTime();
    bookings.push_back(b);
    return b.pnr;
}

Booking* BookingManager::findByPNR(const string& pnr) {
    for (auto& b : bookings)
        if (b.pnr == pnr) return &b;
    return nullptr;
}

const vector<Booking>& BookingManager::all() const {
    return bookings;
}
