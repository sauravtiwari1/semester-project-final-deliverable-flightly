#pragma once
#include <string>
#include <fstream>

// helper func to check if file exists
inline bool fileExists(const std::string& filename) {
	std::ifstream file(filename);
	return file.good();
}

// cleanup test files after running tests
inline void cleanupTestFiles() {
	std::remove("./data/airports.csv");
	std::remove("./data/flights.csv");
}
