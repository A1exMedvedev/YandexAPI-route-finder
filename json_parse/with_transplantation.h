#pragma once

#include <iostream>
#include <string>
#include "travel_data.h"
#include <fstream>


void parse_ways_with_transplantation(TravelInfo& info, std::ofstream& file);

std::string url_name_with_transplantation(TravelInfo& info);

void dump_answer_with(auto& file, const auto& segment, TravelInfo& info);