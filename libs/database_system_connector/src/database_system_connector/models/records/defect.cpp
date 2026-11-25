/**
 *  @file defect.cpp
 *  @brief Defect record model implementation
 *  @author Sawada
 *  @date 2026-11-16
 */

#include "database_system_connector/models/records/defect.hpp"

#include "database_system_connector/json/json_helper.hpp"

namespace database_system_connector::models::records {
    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const BoardSide board_side
    )
    {
        json_value = (board_side == BoardSide::TOP) ? "top" : "bottom";
    }

    BoardSide tag_invoke(
        boost::json::value_to_tag<BoardSide>,
        const boost::json::value& json_value
    )
    {
        const std::string board_side_str = json_value.as_string().c_str();

        if (board_side_str == "top") {
            return BoardSide::TOP;
        }
        else if (board_side_str == "bottom") {
            return BoardSide::BOTTOM;
        }
        else {
            assert(false && "Invalid board side string");
        }
    }

    [[nodiscard]] std::string_view get_defect_type_name(DefectType defect_type)
    {
        const auto index = static_cast<std::size_t>(defect_type);
        if (index < kDefectTypeNames.size()) {
            return kDefectTypeNames[index];
        }
        else {
            assert(false && "Invalid defect type");

            return "Unknown";
        }
    }

    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const DefectRecord& defect_record
    )
    {
        boost::json::object obj;

        json::set_optional(obj, "defect_id", defect_record.defect_id);
        json::set_optional(obj, "board_side", defect_record.board_side);
        json::set_optional(obj, "point", defect_record.point);
        json::set_optional(obj, "area", defect_record.area);
        json::set_optional(obj, "defect_type_id", defect_record.defect_type_id);
        json::set_optional(obj, "inspection_id", defect_record.inspection_id);

        json_value = std::move(obj);
    }

    DefectRecord tag_invoke(
        boost::json::value_to_tag<DefectRecord>,
        const boost::json::value& json_value
    )
    {
        const boost::json::object& obj = json_value.as_object();

        return DefectRecord{
            json::get_optional<int>(obj, "defect_id"),
            json::get_optional<BoardSide>(obj, "board_side"),
            json::get_optional<std::vector<int>>(obj, "point"),
            json::get_optional<float>(obj, "area"),
            json::get_optional<int>(obj, "defect_type_id"),
            json::get_optional<int>(obj, "inspection_id")
        };
    }
}
