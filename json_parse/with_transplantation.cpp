#include "with_transplantation.h"
#include "travel_data.h"
#include <cpr/cpr.h>
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>


using json = nlohmann::json;


void parse_ways_with_transplantation(TravelInfo& info, std::ofstream& file) {

    cpr::Response request = cpr::Get(cpr::Url{url_name_with_transplantation(info)});

    json data = json::parse(request.text);

    std::cout << "Пути с пересадкой" << std::endl << std:: endl;
    file << "Пути с пересадкой" << std::endl << std:: endl;

    for (const auto& segment : data["segments"]) {
        if (segment["has_transfers"] == false) {
            continue;
        }

        if (segment["transport_types"].size() != 2) {
            continue;
        }

        dump_answer_with(std::cout, segment, info);
        dump_answer_with(file, segment, info);

    }

    std::cout << std::endl;
    file << std::endl;

    return;
}


std::string url_name_with_transplantation(TravelInfo& info) {
    std::string url = "https://api.rasp.yandex.net/v3.0/search/?apikey=" + info.GetKey() + 
        "&format=json&from=" + info.city_from_ + "&to=" + info.city_to_ + 
            "&transfers=true&limit=10000000&lang=ru_RU&date=" + info.date_;
    return url;
}


void dump_answer_with(auto& file, const auto& segment, TravelInfo& info) {

    file << "из: " << info.city_from_name_ << "в: " << info.city_to_name_ << std::endl;
    file << "место отправления: " << segment["departure_from"]["title"] << std::endl;
    file << "Время отправления: " << segment["departure"] << std::endl;
    file << "Транспорт: " << segment["departure_from"]["transport_type"] << std::endl;


    file << "Время прибытия: " << segment["arrival"] << std::endl;


    file << "Место пересадки: " << segment["transfers"][0]["title"] << std::endl;
    file << "Станция пересадки: " << segment["transfers"][0]["station_type_name"] << std::endl;
    file << "Пересадка с: " << segment["transport_types"][0] << " на: " << segment["transport_types"][1] << std::endl;
    file << std::endl;
    file << "-----------------" << std::endl << std::endl;

    return;
}