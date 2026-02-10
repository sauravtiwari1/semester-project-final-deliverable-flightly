#pragma once
#include <string>

class Airport
{
public:
	std::string code;
	std::string name;
	std::string city;

	Airport();
	Airport(
		const std::string& p_code,
		const std::string& p_name,
		const std::string& p_city
	);
};

