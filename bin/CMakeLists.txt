add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE json_parse)
target_link_libraries(${PROJECT_NAME} PRIVATE check_correct_data)

target_include_directories(json_parse PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/json/include)
target_include_directories(check_correct_data PUBLIC ${PROJECT_SOURCE_DIR} ${PROJECT_SOURCE_DIR}/json/include)

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})

target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE cpr::cpr)
target_link_libraries(${PROJECT_NAME} PRIVATE nlohmann_json::nlohmann_json)