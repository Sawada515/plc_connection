/**
 * @file inspection.hpp
 * @brief データベース 検査テーブルに関する
 * @author sawada
 * @date 2026-12-09
 */

#include "database_system_connector/models/records/inspection_request.hpp"

#include <string>
#include <cassert>

namespace database_system_connector::models::records {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRequestStatus& status)
    {
        switch (status) {
            case InspectionRequestStatus::Waiting:
                json_value = "waiting";
                break;
            case InspectionRequestStatus::Running:
                json_value = "running";
                break;
            case InspectionRequestStatus::Completed:
                json_value = "completed";
                break;
            case InspectionRequestStatus::Canceled:
                json_value = "canceled";
                break;
            default:
                /* 想定外 */

                assert(false && "Invalid InspectionRequestStatus value");
        }
    }

    InspectionRequestStatus tag_invoke(boost::json::value_to_tag<InspectionRequestStatus>, const boost::json::value& json_value)
    {
        const std::string& status_str = json_value.as_string().c_str();

        if (status_str == "waiting") {
            return InspectionRequestStatus::Waiting;
        }
        else if (status_str == "running") {
            return InspectionRequestStatus::Running;
        }
        else if (status_str == "completed") {
            return InspectionRequestStatus::Completed;
        }
        else if (status_str == "canceled") {
            return InspectionRequestStatus::Canceled;
        }
        else {
            /* 想定外 */

            assert(false && "Invalid InspectionRequestStatus string");
        }
    }

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const InspectionRequestRecord& inspection_request_record)
    {
        boost::json::object json_object;

        json::set_optional(json_object, "inspection_id", inspection_request_record.inspection_id);
        json::set_optional(json_object, "request_status", inspection_request_record.request_status);

        json_value = std::move(json_object);
    }

    InspectionRequestRecord tag_invoke(boost::json::value_to_tag<InspectionRequestRecord>, const boost::json::value& json_value)
    {
        const boost::json::object& json_object = json_value.as_object();

        return InspectionRequestRecord{
            json::get_optional<int>(json_object, "inspection_id"),
            json::get_optional<InspectionRequestStatus>(json_object, "request_status")
        };
    }
}