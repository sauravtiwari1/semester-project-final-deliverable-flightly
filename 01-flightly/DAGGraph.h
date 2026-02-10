#pragma once

#include <iostream>
#include <unordered_map>
#include <vector>
#include "Flight.h"
#include "Airport.h"
#include "Booking.h"

class DAGGraph
{
private:
	std::unordered_map<std::string, std::vector<Flight>> _adjList;
	std::unordered_map<std::string, Airport> _airports;
	std::vector<Booking> _bookings;
	int _nextBookingId;

public:

	DAGGraph() : _nextBookingId(1) {}
	
	// Admin methods
	void addAirport(std::string code, std::string name, std::string city);
	void removeAirport(std::string code);
	void addFlight(std::string id, std::string src, std::string dest, double cost, double duration);
	void removeFlight(std::string id);
	void updateFlight(std::string id, double cost, double duration);

	// Internal methods
	void saveToCSV();
	void loadFromCSV();
	void loadFromCSV(std::string path); // Overloaded method created for testing
	void clear();

	// User methods
	std::vector<std::string> findShortestPath(std::string src, std::string dest, bool byCost);
	std::vector<std::vector<std::string>> findTopKPaths(std::string src, std::string dest, bool byCost, int k);
	Flight* getFlightBetween(std::string src, std::string dest);
	Airport getAirportByCode(std::string code);
	std::vector<Airport> getAllAirports();
	
	// Booking methods
	std::string addBooking(std::vector<std::string> route, double totalCost, double totalDuration, std::string passengerName);
	bool removeBooking(std::string bookingId);
	std::vector<Booking> getAllBookings();
	std::vector<Booking> searchBookings(std::string query);
	Booking* getBookingById(std::string bookingId);
};