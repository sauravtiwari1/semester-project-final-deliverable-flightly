/*
	Since the application using windows api for terminal colors and TUI-rendering, the application as of its development
		is currently windows-only.
	@author saphalpdyl
*/

#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "DAGGraph.h"
#include <iostream>
#include <string>
#include <limits>
#include <direct.h>  // For _mkdir on Windows
#include <windows.h> // For console colors
#include <conio.h>   // For _getch() and _kbhit()
#include <algorithm> // For transform
#include <cctype>    // For tolower
#include <cstring>   // For memcpy
#include <ctime>     // For time formatting

#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"
#define COLOR_BOLD    "\033[1m"

void enableVirtualTerminal() {
	// Enable ANSI escape sequences in Windows console
	HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;
	GetConsoleMode(hOut, &dwMode);
	dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
	SetConsoleMode(hOut, dwMode);
}

// Using the standard system("cls") caused flickering issues when updating list during search
// This implementation is adapted from the stackoverflow post below which uses the underlying Win32 API
// https://stackoverflow.com/questions/34842526/update-console-without-flickering-c
void clearScreen() {
	// Get the Win32 handle representing standard output.
	// This generally only has to be done once, so we make it static.
	static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_SCREEN_BUFFER_INFO csbi;
	COORD topLeft = { 0, 0 };

	// std::cout uses a buffer to batch writes to the underlying console.
	// We need to flush that to the console because we're circumventing
	// std::cout entirely; after we clear the console, we don't want
	// stale buffered text to randomly be written out.
	std::cout.flush();

	// Figure out the current width and height of the console window
	if (!GetConsoleScreenBufferInfo(hOut, &csbi)) {
		abort();
	}
	DWORD length = csbi.dwSize.X * csbi.dwSize.Y;
	
	DWORD written;

	// Flood-fill the console with spaces to clear it
	FillConsoleOutputCharacter(hOut, TEXT(' '), length, topLeft, &written);

	// Reset the attributes of every character to the default.
	// This clears all background colour formatting, if any.
	FillConsoleOutputAttribute(hOut, csbi.wAttributes, length, topLeft, &written);

	// Move the cursor back to the top left for the next sequence of writes
	SetConsoleCursorPosition(hOut, topLeft);
}

void setCursorPosition(int x, int y) {
	static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	std::cout.flush();
	COORD coord = { (SHORT)x, (SHORT)y };
	SetConsoleCursorPosition(hOut, coord);
}

void waitForKeypress() {
	std::cout << "\n" << COLOR_BOLD << "Press Enter to continue..." << COLOR_RESET;
	std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
	std::cin.get();
}

std::string toLower(const std::string& str) {
	std::string result = str;
	std::transform(result.begin(), result.end(), result.begin(), ::tolower);
	return result;
}

bool fuzzyMatch(const std::string& search, const Airport& airport) {
	std::string searchLower = toLower(search);
	std::string codeLower = toLower(airport.code);
	std::string nameLower = toLower(airport.name);
	std::string cityLower = toLower(airport.city);
	
	return codeLower.find(searchLower) != std::string::npos ||
	       nameLower.find(searchLower) != std::string::npos ||
	       cityLower.find(searchLower) != std::string::npos;
}

// Used for fuzzy searching airports in the console during findRoute
std::string fuzzySearchAirport(DAGGraph& graph, const std::string& promptLabel) {
	std::vector<Airport> allAirports = graph.getAllAirports();
	std::string search = "";
	std::string selected = "";
	std::string prevDisplay = "";
	
	while (true) {
		// Build the current display
		std::string currentDisplay = "";
		
		currentDisplay += COLOR_CYAN;
		currentDisplay += COLOR_BOLD;
		currentDisplay += promptLabel;
		currentDisplay += COLOR_RESET;
		currentDisplay += "\n";
		currentDisplay += "Type to search (ESC to cancel, Enter to select):\n\n";
		currentDisplay += COLOR_YELLOW;
		currentDisplay += "> ";
		currentDisplay += search;
		currentDisplay += COLOR_RESET;
		currentDisplay += "_\n\n";
		
		// Filter airports based on search
		std::vector<Airport> matches;
		for (const auto& airport : allAirports) {
			if (search.empty() || fuzzyMatch(search, airport)) {
				matches.push_back(airport);
				if (matches.size() >= 20) break; // Limit to 10 results
			}
		}
		
		// Display matches
		currentDisplay += COLOR_BOLD;
		currentDisplay += "Matching Airports:";
		currentDisplay += COLOR_RESET;
		currentDisplay += "\n";
		currentDisplay += "-------------------------------------------\n";
		
		if (matches.empty()) {
			currentDisplay += COLOR_RED;
			currentDisplay += "No matches found";
			currentDisplay += COLOR_RESET;
			currentDisplay += "\n";
		} else {
			for (size_t i = 0; i < matches.size(); ++i) {
				currentDisplay += COLOR_GREEN;
				currentDisplay += matches[i].code;
				currentDisplay += COLOR_RESET;
				currentDisplay += " - ";
				currentDisplay += matches[i].name;
				currentDisplay += " (";
				currentDisplay += matches[i].city;
				currentDisplay += ")\n";
			}
		}
		
		// Only redraw if display has changed
		if (currentDisplay != prevDisplay) {
			clearScreen();
			std::cout << currentDisplay;
			std::cout.flush();
			prevDisplay = currentDisplay;
		}
		
		// Wait for input
		if (_kbhit()) {
			char ch = _getch();
			
			if (ch == 27) { // ESC key
				return "";
			} else if (ch == '\r') { // Enter key
				if (matches.size() == 1) {
					return matches[0].code;
				} else if (!matches.empty()) {
					// Auto-select if exact code match
					for (const auto& airport : matches) {
						if (toLower(airport.code) == toLower(search)) {
							return airport.code;
						}
					}
					clearScreen();
					std::cout << "\n" << COLOR_RED << "Please narrow your search to a single airport" << COLOR_RESET << "\n";
					std::cout.flush();
					Sleep(1500);
					prevDisplay = ""; // Force redraw
				}
			} else if (ch == '\b' || ch == 127) { // Backspace
				if (!search.empty()) {
					search.pop_back();
				}
			} else if (ch >= 32 && ch <= 126) { // Printable characters
				search += ch;
			}
		}
		
		Sleep(16); // ~60fps refresh rate
	}
}

std::string prompt(const std::string& label) {
	std::cout << label;
	std::string value;
	std::getline(std::cin, value);
	return value;
}

double promptDouble(const std::string& label) {
	while (true) {
		std::string value = prompt(label);
		try {
			return std::stod(value);
		}
		catch (...) {
			std::cout << "Enter a number.\n";
		}
	}
}

int promptChoice(int min, int max) {
	while (true) {
		std::string value = prompt("> ");
		try {
			int v = std::stoi(value);
			if (v >= min && v <= max) return v;
		}
		catch (...) {
		}
		std::cout << "Pick between " << min << " and " << max << ".\n";
	}
}

void printBanner() {
	std::cout << "$$$$$$$$\\ $$\\ $$\\           $$\\        $$\\     $$\\         \n"
          << "$$  _____|$$ |\\__|          $$ |       $$ |    $$ |        \n"
          << "$$ |      $$ |$$\\  $$$$$$\\  $$$$$$$\\ $$$$$$\\   $$ |$$\\   $$\\\n"
          << "$$$$$\\    $$ |$$ |$$  __$$\\ $$  __$$\\\\_$$  _|  $$ |$$ |  $$ |\n"
          << "$$  __|   $$ |$$ |$$ /  $$ |$$ |  $$ | $$ |    $$ |$$ |  $$ |\n"
          << "$$ |      $$ |$$ |$$ |  $$ |$$ |  $$ | $$ |$$\\ $$ |$$ |  $$ |\n"
          << "$$ |      $$ |$$ |\\$$$$$$$ |$$ |  $$ | \\$$$$  |$$ |\\$$$$$$$ |\n"
          << "\\__|      \\__|\\__| \\____$$ |\\__|  \\__|  \\____/ \\__| \\____$$ |\n"
          << "                  $$\\   $$ |                       $$\\   $$ |\n"
          << "                  \\$$$$$$  |                       \\$$$$$$  |\n"
          << "                   \\______/                         \\______/ \n";
}

void showMenu() {
	std::cout << "\n" << COLOR_BOLD << "=== USER OPTIONS ===" << COLOR_RESET << "\n";
	std::cout << COLOR_CYAN << "1) " << COLOR_RESET << "Find & Book Route\n";
	std::cout << COLOR_CYAN << "2) " << COLOR_RESET << "View Bookings\n";
	std::cout << COLOR_CYAN << "3) " << COLOR_RESET << "Cancel Booking\n";
	std::cout << COLOR_YELLOW << "4) " << COLOR_RESET << "Load Network\n";
	
	std::cout << "\n" << COLOR_BOLD << "=== ADMIN OPTIONS ===" << COLOR_RESET << "\n";
	std::cout << COLOR_GREEN << "5) " << COLOR_RESET << "Add Airport\n";
	std::cout << COLOR_GREEN << "6) " << COLOR_RESET << "Remove Airport\n";
	std::cout << COLOR_GREEN << "7) " << COLOR_RESET << "Add Flight\n";
	std::cout << COLOR_GREEN << "8) " << COLOR_RESET << "Remove Flight\n";
	std::cout << COLOR_GREEN << "9) " << COLOR_RESET << "Update Flight\n";
	std::cout << COLOR_YELLOW << "10) " << COLOR_RESET << "Save Network\n";
	std::cout << COLOR_RED << "11) " << COLOR_RESET << "Clear Network\n";
	
	std::cout << "\n" << COLOR_MAGENTA << "0) " << COLOR_RESET << "Exit\n";
}

void handleAddAirport(DAGGraph& graph) {
	try {
		std::string code = prompt("Airport code (3 letters): ");
		
		// Validate airport code: must be exactly 3 uppercase letters
		if (code.length() != 3) {
			std::cout << COLOR_RED << "Error: Airport code must be exactly 3 characters." << COLOR_RESET << "\n";
			return;
		}
		for (char c : code) {
			if (!isalpha(c)) {
				std::cout << COLOR_RED << "Error: Airport code must contain only letters." << COLOR_RESET << "\n";
				return;
			}
		}
		// Convert to uppercase
		std::transform(code.begin(), code.end(), code.begin(), ::toupper);
		
		std::string name = prompt("Airport name: ");
		if (name.empty()) {
			std::cout << COLOR_RED << "Error: Airport name cannot be empty." << COLOR_RESET << "\n";
			return;
		}
		
		std::string city = prompt("City: ");
		if (city.empty()) {
			std::cout << COLOR_RED << "Error: City cannot be empty." << COLOR_RESET << "\n";
			return;
		}
		
		graph.addAirport(code, name, city);
		std::cout << COLOR_GREEN << "Airport added successfully!" << COLOR_RESET << "\n";
	}
	catch (const std::exception& e) {
		std::cout << COLOR_RED << e.what() << COLOR_RESET << "\n";
	}
}

void handleRemoveAirport(DAGGraph& graph) {
	try {
		std::string code = prompt("Airport code to remove: ");
		graph.removeAirport(code);
	}
	catch (const std::exception& e) {
		std::cout << e.what() << "\n";
	}
}

void handleAddFlight(DAGGraph& graph) {
	try {
		std::string id = prompt("Flight ID: ");
		if (id.empty()) {
			std::cout << COLOR_RED << "Error: Flight ID cannot be empty." << COLOR_RESET << "\n";
			return;
		}
		
		std::string src = prompt("Source airport code (3 letters): ");
		if (src.length() != 3) {
			std::cout << COLOR_RED << "Error: Airport code must be exactly 3 characters." << COLOR_RESET << "\n";
			return;
		}
		std::transform(src.begin(), src.end(), src.begin(), ::toupper);
		
		std::string dest = prompt("Destination airport code (3 letters): ");
		if (dest.length() != 3) {
			std::cout << COLOR_RED << "Error: Airport code must be exactly 3 characters." << COLOR_RESET << "\n";
			return;
		}
		std::transform(dest.begin(), dest.end(), dest.begin(), ::toupper);
		
		if (src == dest) {
			std::cout << COLOR_RED << "Error: Source and destination must be different." << COLOR_RESET << "\n";
			return;
		}
		
		double cost = promptDouble("Cost ($): ");
		if (cost <= 0) {
			std::cout << COLOR_RED << "Error: Cost must be greater than 0." << COLOR_RESET << "\n";
			return;
		}
		
		double duration = promptDouble("Duration (hours): ");
		if (duration <= 0) {
			std::cout << COLOR_RED << "Error: Duration must be greater than 0." << COLOR_RESET << "\n";
			return;
		}
		
		graph.addFlight(id, src, dest, cost, duration);
		std::cout << COLOR_GREEN << "Flight added successfully!" << COLOR_RESET << "\n";
	}
	catch (const std::exception& e) {
		std::cout << COLOR_RED << e.what() << COLOR_RESET << "\n";
	}
}

void handleRemoveFlight(DAGGraph& graph) {
	try {
		std::string id = prompt("Flight id to remove: ");
		graph.removeFlight(id);
	}
	catch (const std::exception& e) {
		std::cout << e.what() << "\n";
	}
}

void handleUpdateFlight(DAGGraph& graph) {
	try {
		std::string id = prompt("Flight id to update: ");
		double cost = promptDouble("New cost: ");
		double duration = promptDouble("New duration: ");
		graph.updateFlight(id, cost, duration);
	}
	catch (const std::exception& e) {
		std::cout << e.what() << "\n";
	}
}

void handleFindRoute(DAGGraph& graph) {
	std::string src = fuzzySearchAirport(graph, "SELECT DEPARTURE AIRPORT");
	if (src.empty()) {
		std::cout << "\n" << COLOR_RED << "Search cancelled" << COLOR_RESET << "\n";
		waitForKeypress();
		return;
	}
	
	std::string dest = fuzzySearchAirport(graph, "SELECT ARRIVAL AIRPORT");
	if (dest.empty()) {
		std::cout << "\n" << COLOR_RED << "Search cancelled" << COLOR_RESET << "\n";
		waitForKeypress();
		return;
	}
	
	clearScreen();
	std::cout << "\n" << COLOR_BOLD << "Route: " << src << " -> " << dest << COLOR_RESET << "\n\n";
	std::cout << "Optimize by 1) Cost 2) Duration\n";
	int choice = promptChoice(1, 2);
	bool byCost = choice == 1;
	
	// Find top 5 routes
	std::vector<std::vector<std::string>> routes = graph.findTopKPaths(src, dest, byCost, 5);
	
	if (routes.empty()) {
		std::cout << "\n" << COLOR_RED << "No routes found.\n" << COLOR_RESET;
		waitForKeypress();
		return;
	}
	
	clearScreen();
	std::cout << "\n" << COLOR_CYAN << COLOR_BOLD << "TOP " << routes.size() << " ROUTE" << (routes.size() > 1 ? "S" : "") << " FOUND" << COLOR_RESET << "\n";
	std::cout << "Select a route (1-" << routes.size() << "):\n\n";
	
	// Display all routes horizontally
	for (size_t r = 0; r < routes.size(); ++r) {
		const auto& path = routes[r];
		double totalCost = 0.0;
		double totalDuration = 0.0;
		
		std::cout << COLOR_YELLOW << "Route " << (r + 1) << ": " << COLOR_RESET;
		
		// Display route horizontally
		for (size_t i = 0; i < path.size(); ++i) {
			std::cout << COLOR_GREEN << path[i] << COLOR_RESET;
			
			if (i + 1 < path.size()) {
				Flight* flight = graph.getFlightBetween(path[i], path[i + 1]);
				if (flight) {
					totalCost += flight->getCost();
					totalDuration += flight->getDuration();
					std::cout << " --[" << flight->id << "]--> ";
				} else {
					std::cout << " --> ";
				}
			}
		}
		
		std::cout << "  " << COLOR_BOLD << "($" << totalCost << ", " << totalDuration << "h)" << COLOR_RESET << "\n";
	}
	
	std::cout << "\n";
	int selectedRoute = promptChoice(1, (int)routes.size());
	
	// Display selected route in detail
	const auto& selectedPath = routes[selectedRoute - 1];
	clearScreen();
	
	std::cout << "\n";
	std::cout << "+------------------------------------------+\n";
	std::cout << "|          SELECTED ROUTE DETAILS          |\n";
	std::cout << "+------------------------------------------+\n\n";
	
	std::cout << COLOR_BOLD << "Route: " << COLOR_RESET;
	for (size_t i = 0; i < selectedPath.size(); ++i) {
		std::cout << COLOR_GREEN << selectedPath[i] << COLOR_RESET;
		if (i + 1 < selectedPath.size()) {
			std::cout << " -> ";
		}
	}
	std::cout << "\n\n";
	
	double totalCost = 0.0;
	double totalDuration = 0.0;
	
	std::cout << COLOR_BOLD << "Flight Segments:\n" << COLOR_RESET;
	for (size_t i = 0; i + 1 < selectedPath.size(); ++i) {
		Flight* flight = graph.getFlightBetween(selectedPath[i], selectedPath[i + 1]);
		if (flight) {
			Airport srcAirport = graph.getAirportByCode(selectedPath[i]);
			Airport destAirport = graph.getAirportByCode(selectedPath[i + 1]);
			
			std::cout << "  " << COLOR_CYAN << (i + 1) << ". " << COLOR_RESET
			         << flight->id << ": "
			         << selectedPath[i] << " (" << srcAirport.city << ") -> "
			         << selectedPath[i + 1] << " (" << destAirport.city << ")\n"
			         << "     Cost: $" << flight->getCost() 
			         << " | Duration: " << flight->getDuration() << " hrs\n";
			
			totalCost += flight->getCost();
			totalDuration += flight->getDuration();
		}
	}
	
	std::cout << "\n+----------------------------------------+\n";
	std::cout << "| TOTAL COST:     $" << totalCost << "\n";
	std::cout << "| TOTAL DURATION: " << totalDuration << " hrs\n";
	std::cout << "+----------------------------------------+\n\n";
	
	// Ask if user wants to book
	std::cout << COLOR_YELLOW << "Book this route? (Y/N): " << COLOR_RESET;
	std::string bookChoice;
	std::getline(std::cin, bookChoice);
	
	if (bookChoice == "Y" || bookChoice == "y") {
		std::string passengerName = prompt("Passenger name: ");
		if (!passengerName.empty()) {
			std::string bookingId = graph.addBooking(selectedPath, totalCost, totalDuration, passengerName);
			std::cout << "\n" << COLOR_GREEN << "Booking confirmed! Booking ID: " << bookingId << COLOR_RESET << "\n";
			waitForKeypress();
		}
	}
}

void handleViewBookings(DAGGraph& graph) {
	clearScreen();
	std::vector<Booking> bookings = graph.getAllBookings();
	
	if (bookings.empty()) {
		std::cout << "\n" << COLOR_YELLOW << "No bookings found." << COLOR_RESET << "\n";
		waitForKeypress();
		return;
	}
	
	std::cout << "\n" << COLOR_CYAN << COLOR_BOLD << "ALL BOOKINGS (" << bookings.size() << ")" << COLOR_RESET << "\n\n";
	
	for (const Booking& booking : bookings) {
		std::cout << COLOR_GREEN << booking.bookingId << COLOR_RESET << " - " << COLOR_BOLD << booking.passengerName << COLOR_RESET << "\n";
		std::cout << "  Route: ";
		for (size_t i = 0; i < booking.route.size(); ++i) {
			std::cout << booking.route[i];
			if (i + 1 < booking.route.size()) std::cout << " -> ";
		}
		std::cout << "\n";
		std::cout << "  Cost: $" << booking.totalCost << " | Duration: " << booking.totalDuration << " hrs\n";
		
		// Format date
		char dateStr[100];
		struct tm timeinfo;
		localtime_s(&timeinfo, &booking.bookingDate);
		strftime(dateStr, sizeof(dateStr), "%Y-%m-%d %H:%M:%S", &timeinfo);
		std::cout << "  Booked: " << dateStr << "\n\n";
	}
	
	waitForKeypress();
}

void handleCancelBooking(DAGGraph& graph) {
	std::vector<Booking> allBookings = graph.getAllBookings();
	
	if (allBookings.empty()) {
		clearScreen();
		std::cout << "\n" << COLOR_YELLOW << "No bookings to cancel." << COLOR_RESET << "\n";
		waitForKeypress();
		return;
	}
	
	std::string search = "";
	std::string prevDisplay = "";
	
	while (true) {
		// Build the current display
		std::string currentDisplay = "";
		
		currentDisplay += COLOR_CYAN;
		currentDisplay += COLOR_BOLD;
		currentDisplay += "CANCEL BOOKING\n";
		currentDisplay += COLOR_RESET;
		currentDisplay += "Type to search (Backspace to cancel, Enter to confirm):\n\n";
		currentDisplay += COLOR_YELLOW;
		currentDisplay += "> ";
		currentDisplay += search;
		currentDisplay += COLOR_RESET;
		currentDisplay += "_\n\n";
		
		// Search bookings
		std::vector<Booking> matches;
		if (search.empty()) {
			matches = allBookings;
		} else {
			matches = graph.searchBookings(search);
		}
		
		// Limit to 10 results
		if (matches.size() > 10) {
			matches.resize(10);
		}
		
		// Display matches
		currentDisplay += COLOR_BOLD;
		currentDisplay += "Matching Bookings:\n";
		currentDisplay += COLOR_RESET;
		currentDisplay += "-------------------------------------------\n";
		
		if (matches.empty()) {
			currentDisplay += COLOR_RED;
			currentDisplay += "No matches found\n";
			currentDisplay += COLOR_RESET;
		} else {
			for (size_t i = 0; i < matches.size(); ++i) {
				currentDisplay += COLOR_GREEN;
				currentDisplay += matches[i].bookingId;
				currentDisplay += COLOR_RESET;
				currentDisplay += " - ";
				currentDisplay += matches[i].passengerName;
				currentDisplay += " (";
				currentDisplay += matches[i].route[0];
				currentDisplay += " -> ";
				currentDisplay += matches[i].route[matches[i].route.size() - 1];
				currentDisplay += ")\n";
			}
		}
		
		// Only redraw if display has changed
		if (currentDisplay != prevDisplay) {
			clearScreen();
			std::cout << currentDisplay;
			std::cout.flush();
			prevDisplay = currentDisplay;
		}
		
		// Wait for input
		if (_kbhit()) {
			char ch = _getch();
			
			if (ch == '\b' || ch == 127) { // Backspace
				if (search.empty()) {
					return; // Cancel operation
				} else {
					search.pop_back();
				}
			} else if (ch == '\r') { // Enter key
				if (matches.size() == 1) {
					// Confirm deletion
					clearScreen();
					std::cout << "\n" << COLOR_RED << "Cancel booking " << matches[0].bookingId << " for " << matches[0].passengerName << "?\n" << COLOR_RESET;
					std::cout << "Type YES to confirm: ";
					std::string confirm;
					std::getline(std::cin, confirm);
					
					if (confirm == "YES") {
						if (graph.removeBooking(matches[0].bookingId)) {
							std::cout << COLOR_GREEN << "Booking cancelled successfully.\n" << COLOR_RESET;
						} else {
							std::cout << COLOR_RED << "Failed to cancel booking.\n" << COLOR_RESET;
						}
					}
					waitForKeypress();
					return;
				} else if (!matches.empty()) {
					clearScreen();
					std::cout << "\n" << COLOR_RED << "Please narrow your search to a single booking\n" << COLOR_RESET;
					std::cout.flush();
					Sleep(1500);
					prevDisplay = ""; // Force redraw
				}
			} else if (ch >= 32 && ch <= 126) { // Printable characters
				search += ch;
			}
		}
		
		Sleep(16); // ~60fps refresh rate
	}
}

void handleSave(DAGGraph& graph) {
	try {
		graph.saveToCSV();
	}
	catch (const std::exception& e) {
		std::cout << e.what() << "\n";
	}
}

void handleLoad(DAGGraph& graph) {
	std::string path = prompt("Folder with CSV files (default ./data): ");
	if (path.empty()) path = "./data";
	try {
		graph.loadFromCSV(path);
	}
	catch (const std::exception& e) {
		std::cout << e.what() << "\n";
	}
}

int main() {
	// Enable ANSI colors in Windows console
	enableVirtualTerminal();
	
	// Create data directory if it doesn't exist (Windows)
	_mkdir("data");
	
	printBanner();
	DAGGraph graph;
	graph.loadFromCSV("./data");
	bool running = true;
	while (running) {
		clearScreen();
		printBanner();
		showMenu();
		int pick = promptChoice(0, 11);
		switch (pick) {
		case 1: handleFindRoute(graph); break;
		case 2: handleViewBookings(graph); break;
		case 3: handleCancelBooking(graph); break;
		case 4: handleLoad(graph); break;
		case 5: handleAddAirport(graph); break;
		case 6: handleRemoveAirport(graph); break;
		case 7: handleAddFlight(graph); break;
		case 8: handleRemoveFlight(graph); break;
		case 9: handleUpdateFlight(graph); break;
		case 10: handleSave(graph); break;
		case 11: graph.clear(); break;
		case 0: running = false; break;
		}
	}
	std::cout << "Goodbye.\n";
	return 0;
}
