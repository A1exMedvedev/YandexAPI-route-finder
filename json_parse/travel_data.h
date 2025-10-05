#pragma once

#include <iostream>
#include <string>

class TravelInfo {
    public:
        std::string date_;
        std::string city_from_;
        std::string city_to_;
        std::string city_from_name_;
        std::string city_to_name_;

        const std::string GetKey() {
            return key_;
        }

    private:
        const std::string key_ ="a9464905-e7ef-4730-9c42-8ae002eb1bec";

};