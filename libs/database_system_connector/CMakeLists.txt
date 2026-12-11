add_library(database_connector_system
    src/database_system_connector/models/request.cpp
    src/database_system_connector/models/response.cpp
    src/database_system_connector/models/records/image.cpp
    src/database_system_connector/models/records/inspection_request.cpp
    src/database_system_connector/models/records/inspection.cpp
    src/database_system_connector/models/records/defect.cpp
    src/database_system_connector/models/records/store.cpp
    src/database_system_connector/models/records/user.cpp
)

target_include_directories(database_connector_system
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(Boost REQUIRED COMPONENTS json)

target_link_libraries(database_connector_system
    PUBLIC
        Boost::json
)
