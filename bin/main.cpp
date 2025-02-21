#include <cpr/cpr.h>
#include <iostream>
#include <iostream>
#include <fstream>
#include <nlohmann/json.hpp>
#include <json_parse/wo_transplantation.h>
#include <json_parse/with_transplantation.h>
#include <string>
#include <check_correct_data/check_data.h>
#include <json_parse/live_time.h>
#include <json_parse/travel_data.h>
#include <json_parse/parse_city.h>



using json = nlohmann::json;

int main() {

    TravelInfo info;

    const std::string city_json ="../cities.json";

    if (std::filesystem::exists(city_json)) {
        if (time_to_live(city_json)) {
            std::ofstream city_data(city_json);
            make_city_code(info, city_data);
        }       
    }
    else {
        std::ofstream city_data(city_json);
        make_city_code(info, city_data);
    }

    std::fstream city_data(city_json);

    std::string city_from_name;
    std::cout << "Введите город отправления:" << std::endl;
    std::getline(std::cin, city_from_name);

    while (check_city(city_from_name) == "") {
        std::cout << "Неверный город отправления" << std::endl;
        std::cout << "Введите город отправления:" << std::endl;
        std::getline(std::cin, city_from_name);
    }

    std::string city_to_name;
    std::cout << "Введите город прибытия:" << std::endl;
    std::getline(std::cin, city_to_name);

    while (check_city(city_to_name) == "") {
        std::cout << "Неверный город прибытия:" << std::endl;
        std::cout << "Введите город прибытия:" << std::endl;
        std::getline(std::cin, city_to_name);
    }

    info.city_from_ = check_city(city_from_name);
    info.city_from_name_ = city_from_name;
    info.city_to_ = check_city(city_to_name);
    info.city_to_name_ = city_to_name;


    std::cout << "Enter the date in the format YYYY-MM-DD" << std::endl;
    std::getline(std::cin, info.date_);

    while (!check_date(info.date_)) {
        std::cout << "Wrong date format" << std::endl;
        std::cout << "Enter the date in the format YYYY-MM-DD" << std::endl;
        std::getline(std::cin, info.date_);
    }

    const std::string file_name = "../previously_obtained_data/" + info.date_ +
        info.city_from_name_ + "-" +  info.city_to_name_ + ".txt";

    if (std::filesystem::exists(file_name)) {
        if (time_to_live(file_name)) {
            std::filesystem::remove(file_name);
        }
        else {
            std::fstream file(file_name);
            std::string line;
            while (std::getline(file, line)) {
                std::cout << line << std::endl;
            }
            file.close();
            return 0;
        }
    }

    std::ofstream file(file_name);


    file.clear();
    parse_ways_wo_transplantation(info, file);

    parse_ways_with_transplantation(info, file);

    file.close();
    
    return 0;
}
