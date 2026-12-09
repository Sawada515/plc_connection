/**
 * @file inspection.hpp
 * @brief データベース 検査テーブルに関する
 * @file sawada
 * @date 2026-12-09
 */

#ifndef INSPECTION_HPP_
#define INSPECTION_HPP_

#include "database_system_connector/json/json_helper.hpp"

#include <boost/json.hpp>

#include <string>
#include <optional>

namespace database_system_connector::models::records {
    struct InspectionRecord {
        std::optional<int> inspection_id;
        std::optional<std::string> started_at;
        std::optional<std::string> finished_at;
        std::optional<std::string> top_image_path;
        std::optional<std::string> bottom_image_path;
        std::optional<std::string> feedback;
        std::optional<std::string> user_id;
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRecord& inspection_record);

    InspectionRecord tag_invoke(boost::json::value_to_tag<InspectionRecord>, const boost::json::value& json_value);
}

#endif // INSPECTION_HPP_