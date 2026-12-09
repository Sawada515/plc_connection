/**
 * @file inspection_request.hpp
 * @brief データベース 検査リクエストテーブルに関
 * @author sawada
 * @date 2026-12-09
 */

#ifndef INSPECTION_REQUEST_HPP_
#define INSPECTION_REQUEST_HPP_

#include "database_system_connector/json/json_helper.hpp"

#include <boost/json.hpp>

#include <optional>

namespace database_system_connector::models::records {
    enum class InspectionRequestStatus {
        Waiting,
        Running,
        Completed,
        Canceled
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRequestStatus& status);

    InspectionRequestStatus tag_invoke(boost::json::value_to_tag<InspectionRequestStatus>, const boost::json::value& json_value);

    struct InspectionRequestRecord {
        std::optional<int> inspection_id;
        std::optional<InspectionRequestStatus> request_status;
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRequestRecord& inspection_request_record);

    InspectionRequestRecord tag_invoke(boost::json::value_to_tag<InspectionRequestRecord>, const boost::json::value& json_value);
}

#endif