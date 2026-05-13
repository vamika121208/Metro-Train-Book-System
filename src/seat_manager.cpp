#include "../include/seat_manager.h"
#include <algorithm>

using namespace std;

SeatManager::SeatManager(int totalSeats) {
    seats.resize(totalSeats);
    for (int i = 0; i < totalSeats; i++)
        seats[i] = {i + 1, false, ""};
}

int SeatManager::availableSeats() const {
    return (int)count_if(seats.begin(), seats.end(),
                         [](const Seat& s){ return !s.occupied; });
}

int SeatManager::bookSeat(const string& name) {
    for (auto& s : seats) {
        if (!s.occupied) {
            s.occupied      = true;
            s.passengerName = name;
            return s.seatNo;
        }
    }
    return -1;   // train full
}

void SeatManager::releaseByName(const string& name) {
    for (auto& s : seats) {
        if (s.passengerName == name) {
            s.occupied      = false;
            s.passengerName = "";
        }
    }
}

int SeatManager::totalSeats() const {
    return (int)seats.size();
}
