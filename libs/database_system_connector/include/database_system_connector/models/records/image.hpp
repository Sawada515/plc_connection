/**
 *  @file image.hpp
 *  @brief Image record model
 *  @author Sawada
 *  @date 2026-11-25
 */

#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <boost/json.hpp>
#include <optional>
#include <string>

namespace database_system_connector::models::records {
    struct ImageRecord {
        std::optional<int> image_id;
        std::optional<int> defect_id;
        
        std::optional<std::string> defect_image_path;
    };

    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const ImageRecord& image_record
    );

    ImageRecord tag_invoke(
        boost::json::value_to_tag<ImageRecord>,
        const boost::json::value& json_value
    );
}

#endif // IMAGE_HPP