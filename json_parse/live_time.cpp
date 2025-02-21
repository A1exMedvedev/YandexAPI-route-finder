#include "live_time.h"
#include <chrono>
#include <filesystem>


bool time_to_live(const std::string& file_name) {

    const int live_time = 1209600;

    auto last_write_time = std::filesystem::last_write_time(file_name);
    auto current_time = std::chrono::system_clock::now();
    auto file_time = current_time + (last_write_time - std::filesystem::file_time_type::clock::now());

    return (std::chrono::duration_cast<std::chrono::seconds>(current_time - file_time).count()) >= live_time;
}