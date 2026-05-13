#pragma once

#include <string>
#include <vector>

// ─── Metro Lines ────
enum Line { RED_LINE = 0, BLUE_LINE, GREEN_LINE };

extern const std::string LINE_NAMES[];
extern const std::string LINE_COLORS[];

// ─── Graph edge ─────
struct Edge {
    int  to;
    int  stops;   // weight = number of stops between stations
    Line line;
};

// ─── Station node ──────
struct Station {
    std::string name;
    Line        primaryLine;
    bool        isInterchange;
};

// ─── Booking record ───
struct Booking {
    std::string      pnr;
    std::string      passengerName;
    int              fromIdx;
    int              toIdx;
    int              numStops;
    int              fare;
    std::string      date;
    std::string      time;
    std::vector<int> route;   // ordered station indices along path
};

// ─── Seat record ──────
struct Seat {
    int         seatNo;
    bool        occupied;
    std::string passengerName;
};
