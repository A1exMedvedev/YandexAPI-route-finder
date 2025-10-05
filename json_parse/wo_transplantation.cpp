#include <fstream>
#include <nlohmann/json.hpp>
#include <iostream>
#include <cpr/cpr.h>
#include "wo_transplantation.h"
#include "travel_data.h"


using json = nlohmann::json;


std::string url_name(TravelInfo& info) {
    std::string url = "https://api.rasp.yandex.net/v3.0/search/?apikey=" + info.GetKey() + 
        "&format=json&from=" + info.city_from_ + "&to=" + info.city_to_ + 
            "&transfers=false&limit=10000000&lang=ru_RU&date=" + info.date_;
    return url;
}


void parse_ways_wo_transplantation(TravelInfo& info, std::ofstream& file) {

    cpr::Response request = cpr::Get(cpr::Url{url_name(info)});

    json data = json::parse(request.text);

    std::cout << "Пути без пересадок" << std::endl << std:: endl;
    file << "Пути без пересадок" << std::endl << std:: endl;

    for (const auto& segment : data["segments"]) {

        dump_answer_wo(std::cout, segment, info);
        dump_answer_wo(file, segment, info);

    }

    std::cout << std::endl;
    file << std::endl;

    return;
}


void dump_answer_wo(auto& file, const auto& segment, TravelInfo& info) {

    file << "из: " << info.city_from_name_ << "в: " << info.city_to_name_ << std::endl;
    file << "место отправления: " << segment["from"]["title"] << std::endl;
    file << "Время отправления: " << segment["departure"] << std::endl;
    file << "Транспорт: " << segment["from"]["transport_type"] << std::endl;
    file << "Время прибытия: " << segment["arrival"] << std::endl;
    file << std::endl;
    file << "-----------------" << std::endl << std::endl;

    return;
}