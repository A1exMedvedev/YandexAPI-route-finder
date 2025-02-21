#include "parse_city.h"
#include <cpr/cpr.h>


using json = nlohmann::json;

void make_city_code(TravelInfo& info, std::ofstream& file) {

    file.clear();

    cpr::Response request = cpr::Get(cpr::Url{"https://api.rasp.yandex.net/v3.0/stations_list/?apikey=" + 
        info.GetKey() + "&lang=ru_RU&format=json"});

    json data = json::parse(request.text);
    json cities;

    for (const auto& country : data["countries"]) {
        for (const auto& region : country["regions"]) {
            for (const auto& settlement : region["settlements"]) {
                if (!settlement.contains("title") || !settlement.contains("codes") || 
                    !settlement["codes"].contains("yandex_code")) {
                    continue;
                }
                json city;
                city["title"] = settlement["title"];
                city["yandex_code"] = settlement["codes"]["yandex_code"];
                cities["cities"].push_back(city);
            }
        }
    }

    file << cities.dump(4);
    return;
}