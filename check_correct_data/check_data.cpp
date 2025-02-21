#include "check_data.h"
#include <nlohmann/json.hpp>
#include <fstream>


using json = nlohmann::json;

bool check_date(const std::string& date) {
    if (date.size() != 10) {
        return false;
    }
    if (date[4] != '-' && date[7] != '-') {
        return false;
    }

    for (int i = 0; i < 10; ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (date[i] > '9' || date[i] < '0') {
            return false;
        }
    }
    return true;
}


std::string check_city(const std::string& city_name) {

    std::fstream file("../cities.json");
    json data;
    file >> data;
    file.close();

    for (const auto& city : data["cities"]) {
        if (city["title"] == city_name) {
            return city["yandex_code"];
        }
    }

    return "";
}
