#pragma once

#include "metro_graph.h"
#include "booking_manager.h"
#include <vector>
#include <string>

// ─── Terminal helpers ────
void clearScreen();
void pause();
void hline(char c = '-', int w = 62);
void printHeader();

// ─── Input helpers ─────
int         getInt(const std::string& prompt, int lo, int hi);
std::string getStr(const std::string& prompt);

// ─── Display ─────
void showMap(const MetroGraph& g);
void showRoute(const MetroGraph& g, const std::vector<int>& path, int fare);
void printTicket(const MetroGraph& g, const Booking& b, int seatNo);
void mainMenu();

// ─── Station selector ────
int chooseStation(const MetroGraph& g, const std::string& role, int exclude = -1);
