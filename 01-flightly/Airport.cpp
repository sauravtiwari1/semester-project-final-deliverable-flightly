#include "Airport.h"

Airport::Airport() : code(""), name(""), city("") {
}

Airport::Airport(const std::string& p_code, const std::string& p_name, const std::string& p_city) : code(p_code), name(p_name), city(p_city) {
}
