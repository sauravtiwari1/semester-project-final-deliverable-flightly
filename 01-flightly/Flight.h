#pragma once
#include <string>
class Flight
{
private:
	double _cost;
	double _duration;

public:
	std::string id;
	std::string source;
	std::string destination;

	Flight(
		std::string& p_id,
		std::string& p_source,
		std::string& p_destination,
		double p_cost,
		double p_duration
	) : id(p_id), source(p_source), destination(p_destination), _cost(p_cost), _duration(p_duration) {
	}

	double getCost() const;
	double getDuration() const;
};
