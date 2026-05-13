#pragma once

#include "types.h"
#include <vector>
#include <string>

// ─── SeatManager ────
// Manages a fixed pool of seats using a vector<Seat>.
// Allocation is linear-scan (first free seat).
class SeatManager {
    std::vector<Seat> seats;

public:
    explicit SeatManager(int totalSeats = 60);

    // Count of seats not yet occupied
    int  availableSeats() const;

    // Assign the first free seat to `name`; returns seat number, or -1 if full
    int  bookSeat(const std::string& name);

    // Release all seats held by `name`
    void releaseByName(const std::string& name);

    int totalSeats() const;
};
