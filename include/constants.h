#pragma once

#include <string>

// ─── ANSI colour codes ───
#define RST  "\033[0m"
#define BLD  "\033[1m"
#define DIM  "\033[2m"
#define RED  "\033[31m"
#define GRN  "\033[32m"
#define YLW  "\033[33m"
#define BLU  "\033[34m"
#define CYN  "\033[36m"
#define WHT  "\033[97m"

// ─── Fare constants ──
constexpr int FARE_BASE        = 10;   // base fare in rupees
constexpr int FARE_PER_STOP    = 5;    // added per stop

// ─── Seat pool ──
constexpr int SEATS_PER_TRAIN  = 60;

// ─── Sentinel ───
constexpr int INF              = 1e9;
