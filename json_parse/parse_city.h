#pragma once

#include <iostream>
#include <nlohmann/json.hpp>
#include <fstream>  
#include "travel_data.h"


void make_city_code(TravelInfo& info, std::ofstream& file);