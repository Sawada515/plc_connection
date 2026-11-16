/**
 *  @file defect.cpp
 *  @brief Defect record model implementation
 *  @author Sawada
 *  @date 2026-11-16
 */

#include "database_system_connector/models/records/defect.hpp"

namespace database_system_connector::models::records {
    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const BoardSide& board_side
    )
    {
    }
}