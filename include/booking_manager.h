#pragma once

#include "types.h"
#include <vector>
#include <string>

// ─── BookingManager ───
// Stores and retrieves Booking records in a dynamic vector.
// PNR lookup is a linear scan — acceptable for simulation scale.
class BookingManager {
    std::vector<Booking> bookings;

    std::string genPNR();
    std::string currentTime();

public:
    // Create a booking, push to vector, return generated PNR
    std::string addBooking(const std::string& name,
                           int from, int to,
                           const std::vector<int>& route,
                           int stops, int fare,
                           const std::string& date);

    // Linear scan by PNR; returns pointer or nullptr
    Booking* findByPNR(const std::string& pnr);

    // All bookings (read-only)
    const std::vector<Booking>& all() const;
};
