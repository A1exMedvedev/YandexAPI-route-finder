#pragma once


#include <string>
#include <unordered_map>
#include <fstream>
#include "travel_data.h"


void parse_ways_wo_transplantation(TravelInfo& info, std::ofstream& file);

std::string url_name(TravelInfo& info);

void dump_answer_wo(auto& file, const auto& segment, TravelInfo& info);