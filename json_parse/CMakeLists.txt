add_library(json_parse wo_transplantation.cpp with_transplantation.cpp live_time.cpp parse_city.cpp travel_data.h)

target_include_directories(json_parse PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/json/include)

