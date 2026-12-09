/**
 * @file inspection.cpp
 * @brief データベース 検査テーブルに関する
 * @author sawada
 * @date 2026-12-09
 */

#include "database_system_connector/models/records/inspection.hpp"

namespace database_system_connector::models::records {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRecord& inspection_record)
    {
        boost::json::object json_object;

        json::set_optional(json_object, "inspection_id", inspection_record.inspection_id);
        json::set_optional(json_object, "started_at", inspection_record.started_at);
        json::set_optional(json_object, "finished_at", inspection_record.finished_at);
        json::set_optional(json_object, "top_image_path", inspection_record.top_image_path);
        json::set_optional(json_object, "bottom_image_path", inspection_record.bottom_image_path);
        json::set_optional(json_object, "feedback", inspection_record.feedback);
        json::set_optional(json_object, "user_id", inspection_record.user_id);

        json_value = std::move(json_object);
    }

    InspectionRecord tag_invoke(boost::json::value_to_tag<InspectionRecord>, const boost::json::value& json_value)
    {
        const boost::json::object& json_object = json_value.as_object();

        InspectionRecord inspection_record;

        return InspectionRecord{
            json::get_optional<int>(json_object, "inspection_id"),
            json::get_optional<std::string>(json_object, "started_at"),
            json::get_optional<std::string>(json_object, "finished_at"),
            json::get_optional<std::string>(json_object, "top_image_path"),
            json::get_optional<std::string>(json_object, "bottom_image_path"),
            json::get_optional<std::string>(json_object, "feedback"),
            json::get_optional<std::string>(json_object, "user_id")
        };
    }
}
