/**
 *  @file image.cpp
 *  @brief Image record model implementation
 *  @author Sawada
 *  @date 2026-11-25
 */

#include "database_system_connector/models/records/image.hpp"
#include "database_system_connector/json/json_helper.hpp"

namespace database_system_connector::models::records {
    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const ImageRecord& image_record
    )
    {
        boost::json::object obj;

        json::set_optional(obj, "image_id", image_record.image_id);
        json::set_optional(obj, "defect_id", image_record.defect_id);

        json::set_optional(obj, "defect_image_path", image_record.defect_image_path);

        json_value = std::move(obj);
    }

    ImageRecord tag_invoke(
        boost::json::value_to_tag<ImageRecord>,
        const boost::json::value& json_value
    )
    {
        const boost::json::object& obj = json_value.as_object();

        return ImageRecord{
            json::get_optional<int>(obj, "image_id"),
            json::get_optional<int>(obj, "defect_id"),
            json::get_optional<std::string>(obj, "defect_image_path")
        };
    }
}