#include "DAGGraph.h"
#include <fstream>
#include <sstream>
#include <queue>
#include <limits>
#include <algorithm>
#include <stdexcept>
#include <map>

void DAGGraph::addAirport(std::string code, std::string name, std::string city)
{
	// Check if airport already exists
	if (_airports.find(code) != _airports.end()) {
		throw std::invalid_argument("Airport " + code + " already exists.");
	}

	// Create new airport and add to airports map
	Airport airport(code, name, city);
	_airports[code] = airport;

	// Initialize empty adjacency list for this airport
	_adjList[code] = std::vector<Flight>();

	std::cout << "Airport " << code << " added successfully." << std::endl;
}

void DAGGraph::removeAirport(std::string code)
{
	// Check if airport exists
	if (_airports.find(code) == _airports.end()) {
		throw std::invalid_argument("Airport " + code + " does not exist.");
	}

	// Remove all outgoing flights from this airport
	_adjList.erase(code);

	// Remove all incoming flights to this airport
	for (auto& pair : _adjList) {
		auto& flights = pair.second;
		flights.erase(
			std::remove_if(flights.begin(), flights.end(),
				[&code](const Flight& f) { return f.destination == code; }),
			flights.end()
		);
	}

	// Remove airport from airports map
	_airports.erase(code);

	std::cout << "Airport " << code << " removed successfully." << std::endl;
}

void DAGGraph::addFlight(std::string id, std::string src, std::string dest, double cost, double duration)
{
	// Check if source and destination airports exist
	if (_airports.find(src) == _airports.end()) {
		throw std::invalid_argument("Source airport " + src + " does not exist.");
	}
	if (_airports.find(dest) == _airports.end()) {
		throw std::invalid_argument("Destination airport " + dest + " does not exist.");
	}

	// Check if flight ID already exists
	for (const auto& pair : _adjList) {
		for (const auto& flight : pair.second) {
			if (flight.id == id) {
				throw std::invalid_argument("Flight " + id + " already exists.");
			}
		}
	}

	// Create and add the flight
	Flight flight(id, src, dest, cost, duration);
	_adjList[src].push_back(flight);

	std::cout << "Flight " << id << " added successfully." << std::endl;
}

void DAGGraph::removeFlight(std::string id)
{
	bool found = false;

	// Search through all adjacency lists
	for (auto& pair : _adjList) {
		auto& flights = pair.second;
		auto it = std::find_if(flights.begin(), flights.end(),
			[&id](const Flight& f) { return f.id == id; });

		if (it != flights.end()) {
			flights.erase(it);
			found = true;
			std::cout << "Flight " << id << " removed successfully." << std::endl;
			break;
		}
	}

	if (!found) {
		throw std::invalid_argument("Flight " + id + " does not exist.");
	}
}

void DAGGraph::updateFlight(std::string id, double cost, double duration)
{
	bool found = false;

	// Search through all adjacency lists
	for (auto& pair : _adjList) {
		auto& flights = pair.second;
		for (auto& flight : flights) {
			if (flight.id == id) {
				// Remove old flight and add updated one
				std::string src = flight.source;
				std::string dest = flight.destination;
				
				// Erase the old flight
				flights.erase(
					std::remove_if(flights.begin(), flights.end(),
						[&id](const Flight& f) { return f.id == id; }),
					flights.end()
				);

				// Add updated flight
				Flight updatedFlight(id, src, dest, cost, duration);
				_adjList[src].push_back(updatedFlight);

				found = true;
				std::cout << "Flight " << id << " updated successfully." << std::endl;
				return;
			}
		}
	}

	if (!found) {
		throw std::invalid_argument("Flight " + id + " does not exist.");
	}
}

void DAGGraph::saveToCSV()
{
	// Save airports to airports.csv
	std::ofstream airportFile("./data/airports.csv");
	if (!airportFile.is_open()) {
		throw std::runtime_error("Error: Could not open airports.csv for writing.");
	}

	airportFile << "code,name,city\n";
	for (const auto& pair : _airports) {
		const Airport& airport = pair.second;
		airportFile << airport.code << "," << airport.name << "," << airport.city << "\n";
	}
	airportFile.close();

	// Save flights to flights.csv
	std::ofstream flightFile("./data/flights.csv");
	if (!flightFile.is_open()) {
		throw std::runtime_error("Error: Could not open flights.csv for writing.");
	}

	flightFile << "id,source,destination,cost,duration\n";
	for (const auto& pair : _adjList) {
		for (const Flight& flight : pair.second) {
			flightFile << flight.id << "," << flight.source << "," << flight.destination << ","
				<< flight.getCost() << "," << flight.getDuration() << "\n";
		}
	}
	flightFile.close();

	std::cout << "Data saved to CSV files successfully." << std::endl;
}

void DAGGraph::loadFromCSV()
{
	loadFromCSV("./data");
}

void DAGGraph::loadFromCSV(std::string path)
{
	// Check if files exist before clearing
	std::string airportPath = path + "/airports.csv";
	std::string flightPath = path + "/flights.csv";
	
	std::ifstream testAirport(airportPath);
	std::ifstream testFlight(flightPath);
	bool airportExists = testAirport.good();
	bool flightExists = testFlight.good();
	testAirport.close();
	testFlight.close();
	
	if (!airportExists && !flightExists) {
		std::cout << "Warning: No CSV files found in " << path << ". Skipping load." << std::endl;
		return;
	}

	// Clear existing data
	clear();

	// Load airports from airports.csv
	std::ifstream airportFile(airportPath);
	if (!airportFile.is_open()) {
		std::cout << "Warning: Could not open " << airportPath << " for reading. Skipping airports." << std::endl;
	}
	else {
		std::string line;
		std::getline(airportFile, line); // Skip header

		while (std::getline(airportFile, line)) {
			std::stringstream ss(line);
			std::string code, name, city;

			std::getline(ss, code, ',');
			std::getline(ss, name, ',');
			std::getline(ss, city, ',');

			if (!code.empty() && !name.empty() && !city.empty()) {
				Airport airport(code, name, city);
				_airports[code] = airport;
				_adjList[code] = std::vector<Flight>();
			}
		}
		airportFile.close();
		std::cout << "Airports loaded successfully." << std::endl;
	}

	// Load flights from flights.csv
	std::ifstream flightFile(flightPath);
	if (!flightFile.is_open()) {
		std::cout << "Warning: Could not open " << flightPath << " for reading. Skipping flights." << std::endl;
	}
	else {
		std::string line;
		std::getline(flightFile, line); // Skip header

		while (std::getline(flightFile, line)) {
			std::stringstream ss(line);
			std::string id, src, dest, costStr, durationStr;

			std::getline(ss, id, ',');
			std::getline(ss, src, ',');
			std::getline(ss, dest, ',');
			std::getline(ss, costStr, ',');
			std::getline(ss, durationStr, ',');

			if (!id.empty() && !src.empty() && !dest.empty()) {
				double cost = std::stod(costStr);
				double duration = std::stod(durationStr);

				Flight flight(id, src, dest, cost, duration);
				_adjList[src].push_back(flight);
			}
		}
		flightFile.close();
		std::cout << "Flights loaded successfully." << std::endl;
	}
}

void DAGGraph::clear()
{
	_adjList.clear();
	_airports.clear();
	std::cout << "Graph cleared successfully." << std::endl;
}

std::vector<std::string> DAGGraph::findShortestPath(std::string src, std::string dest, bool byCost)
{
	// Check if source and destination exist
	if (_airports.find(src) == _airports.end() || _airports.find(dest) == _airports.end()) {
		std::cout << "Source or destination airport does not exist." << std::endl;
		return std::vector<std::string>();
	}

	// Initialize data structures for Dijkstra's algorithm
	std::unordered_map<std::string, double> distances;
	std::unordered_map<std::string, std::string> preds; // predecessors
	std::unordered_map<std::string, bool> visited;

	// Initialize all distances to infinity
	for (const auto& pair : _airports) {
		distances[pair.first] = std::numeric_limits<double>::infinity();
		visited[pair.first] = false;
	}
	distances[src] = 0.0;

	// Priority queue: pair of (distance, airport_code)
	using PQElement = std::pair<double, std::string>;
	std::priority_queue<PQElement, std::vector<PQElement>, std::greater<PQElement>> pq;
	pq.push({ 0.0, src });

	// Dijkstra's algorithm
	while (!pq.empty()) {
		std::string current = pq.top().second;
		double currentDist = pq.top().first;
		pq.pop();

		// Skip if already visited
		if (visited[current]) continue;
		visited[current] = true;

		// Early exit if we reached destination
		if (current == dest) break;

		// Explore neighbors
		if (_adjList.find(current) != _adjList.end()) {
			for (const Flight& flight : _adjList[current]) {
				std::string neighbor = flight.destination;
				double weight = byCost ? flight.getCost() : flight.getDuration();
				double newDist = currentDist + weight;

				if (newDist < distances[neighbor]) {
					distances[neighbor] = newDist;
					preds[neighbor] = current;
					pq.push({ newDist, neighbor });
				}
			}
		}
	}

	// Reconstruct path
	std::vector<std::string> path;
	if (distances[dest] == std::numeric_limits<double>::infinity()) {
		std::cout << "No path found from " << src << " to " << dest << "." << std::endl;
		return path;
	}

	std::string current = dest;
	while (current != src) {
		path.push_back(current);
		current = preds[current];
	}
	path.push_back(src);
	std::reverse(path.begin(), path.end());

	return path;
}

std::vector<std::vector<std::string>> DAGGraph::findTopKPaths(std::string src, std::string dest, bool byCost, int k) {
	std::vector<std::vector<std::string>> allPaths;
	
	// Check if source and destination exist
	if (_airports.find(src) == _airports.end() || _airports.find(dest) == _airports.end()) {
		return allPaths;
	}
	
	// Use modified Dijkstra's to find multiple paths with different costs
	// We'll use a priority queue with (cost, path) pairs
	using PathInfo = std::pair<double, std::vector<std::string>>;
	std::priority_queue<PathInfo, std::vector<PathInfo>, std::greater<PathInfo>> pq;
	
	// Start with source
	pq.push({ 0.0, {src} });
	
	// Track visited states to allow finding multiple paths
	std::map<std::pair<std::string, int>, double> bestCostAtDepth; // (node, depth) -> best cost
	
	while (!pq.empty() && allPaths.size() < (size_t)k) {
		PathInfo current = pq.top();
		pq.pop();
		
		double currentCost = current.first;
		std::vector<std::string> path = current.second;
		
		std::string currentNode = path.back();
		
		// If we reached destination, add to results
		// Only include routes with 4 or fewer flights (5 or fewer airports)
		if (currentNode == dest) {
			if (path.size() <= 5) { // 5 airports = 4 flights max
				allPaths.push_back(path);
			}
			continue;
		}
		
		// Limit path length to 5 airports (4 flights) max
		if (path.size() >= 5) {
			continue;
		}
		
		// Explore neighbors
		if (_adjList.find(currentNode) != _adjList.end()) {
			for (const Flight& flight : _adjList[currentNode]) {
				std::string neighbor = flight.destination;
				
				// Avoid cycles in the same path
				bool inPath = false;
				for (size_t i = 0; i < path.size(); ++i) {
					if (path[i] == neighbor) {
						inPath = true;
						break;
					}
				}
				if (inPath) continue;
				
				double weight = byCost ? flight.getCost() : flight.getDuration();
				double newCost = currentCost + weight;
				
				// Create new path
				std::vector<std::string> newPath = path;
				newPath.push_back(neighbor);
				
				// Only add if this is a reasonable path (pruning)
				auto key = std::make_pair(neighbor, (int)newPath.size());
				if (bestCostAtDepth.find(key) == bestCostAtDepth.end() || 
				    newCost <= bestCostAtDepth[key] * 2.0) { // Allow paths up to 2x the best cost
					bestCostAtDepth[key] = std::min(bestCostAtDepth[key], newCost);
					pq.push({ newCost, newPath });
				}
			}
		}
	}
	
	return allPaths;
}

Flight* DAGGraph::getFlightBetween(std::string src, std::string dest) {
	if (_adjList.find(src) != _adjList.end()) {
		for (Flight& flight : _adjList[src]) {
			if (flight.destination == dest) {
				return &flight;
			}
		}
	}
	return nullptr;
}

Airport DAGGraph::getAirportByCode(std::string code) {
	if (_airports.find(code) != _airports.end()) {
		return _airports[code];
	}
	return Airport();
}

std::vector<Airport> DAGGraph::getAllAirports() {
	std::vector<Airport> airports;
	for (const auto& pair : _airports) {
		airports.push_back(pair.second);
	}
	return airports;
}

std::string DAGGraph::addBooking(std::vector<std::string> route, double totalCost, double totalDuration, std::string passengerName) {
	// Generate booking ID
	std::string bookingId = "BK" + std::to_string(_nextBookingId++);
	
	// Get flight IDs for each segment
	std::vector<std::string> flightIds;
	for (size_t i = 0; i + 1 < route.size(); ++i) {
		Flight* flight = getFlightBetween(route[i], route[i + 1]);
		if (flight) {
			flightIds.push_back(flight->id);
		}
	}
	
	// Create and store booking
	Booking booking(bookingId, route, flightIds, totalCost, totalDuration, passengerName);
	_bookings.push_back(booking);
	
	return bookingId;
}

bool DAGGraph::removeBooking(std::string bookingId) {
	for (size_t i = 0; i < _bookings.size(); ++i) {
		if (_bookings[i].bookingId == bookingId) {
			_bookings.erase(_bookings.begin() + i);
			return true;
		}
	}
	return false;
}

std::vector<Booking> DAGGraph::getAllBookings() {
	return _bookings;
}

std::vector<Booking> DAGGraph::searchBookings(std::string query) {
	std::vector<Booking> results;
	
	// Convert query to lowercase for case-insensitive search
	std::string lowerQuery = query;
	std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(), ::tolower);
	
	for (const Booking& booking : _bookings) {
		bool match = false;
		
		// Search in booking ID
		std::string lowerBookingId = booking.bookingId;
		std::transform(lowerBookingId.begin(), lowerBookingId.end(), lowerBookingId.begin(), ::tolower);
		if (lowerBookingId.find(lowerQuery) != std::string::npos) {
			match = true;
		}
		
		// Search in passenger name
		std::string lowerName = booking.passengerName;
		std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
		if (lowerName.find(lowerQuery) != std::string::npos) {
			match = true;
		}
		
		// Search in route airports
		for (const std::string& airport : booking.route) {
			std::string lowerAirport = airport;
			std::transform(lowerAirport.begin(), lowerAirport.end(), lowerAirport.begin(), ::tolower);
			if (lowerAirport.find(lowerQuery) != std::string::npos) {
				match = true;
				break;
			}
		}
		
		if (match) {
			results.push_back(booking);
		}
	}
	
	return results;
}

Booking* DAGGraph::getBookingById(std::string bookingId) {
	for (size_t i = 0; i < _bookings.size(); ++i) {
		if (_bookings[i].bookingId == bookingId) {
			return &_bookings[i];
		}
	}
	return nullptr;
}
