add_library(check_correct_data check_data.cpp)

target_include_directories(check_correct_data PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/json/include)