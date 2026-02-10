#pragma once

#include <string>
#include <vector>
#include <ctime>

class Booking
{
public:
	std::string bookingId;
	std::vector<std::string> route; // Airport codes in order
	std::vector<std::string> flightIds; // Flight IDs for each segment
	double totalCost;
	double totalDuration;
	std::string passengerName;
	time_t bookingDate;

	Booking() : totalCost(0.0), totalDuration(0.0), bookingDate(0) {}
	
	Booking(std::string id, std::vector<std::string> r, std::vector<std::string> fIds, 
	        double cost, double duration, std::string name)
		: bookingId(id), route(r), flightIds(fIds), totalCost(cost), 
		  totalDuration(duration), passengerName(name) {
		bookingDate = time(nullptr);
	}
};
