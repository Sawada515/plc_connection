/**
 * @file store.hpp
 * @brief データベース 基板格納テーブルに関する
 * @author sawada
 * @date 2026-12-09
 */

#include "database_system_connector/models/records/store.hpp"

#include <cassert>

namespace database_system_connector::models::records {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const StoreStatus status)
    {
        switch (status) {
            case StoreStatus::Empty:
                json_value = "empty";
                break;
            case StoreStatus::Stored:
                json_value = "stored";
                break;
            case StoreStatus::Checking:
                json_value = "checking";
                break;
            case StoreStatus::Checked:
                json_value = "checked";
                break;
            default:
                assert(false && "Invalid StoreStatus value");
        }
    }

    StoreStatus tag_invoke(boost::json::value_to_tag<StoreStatus>, const boost::json::value& json_value)
    {
        const boost::json::string& status_str = json_value.as_string();

        if (status_str == "empty") {
            return StoreStatus::Empty;
        }
        else if (status_str == "stored") {
            return StoreStatus::Stored;
        }
        else if (status_str == "checking") {
            return StoreStatus::Checking;
        }
        else if (status_str == "checked") {
            return StoreStatus::Checked;
        } 
        else {
            assert(false && "Invalid StoreStatus string");
        }
    }

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const StoreRecord& store_record)
    {
        boost::json::object obj;

        json::set_optional(obj, "sotre_id", store_record.store_id);
        json::set_optional(obj, "col", store_record.col);
        json::set_optional(obj, "row", store_record.row);
        json::set_optional(obj, "store_status", store_record.store_status);
        json::set_optional(obj, "user_id", store_record.user_id);

        json_value = std::move(obj);
    }

    StoreRecord tag_invoke(boost::json::value_to_tag<StoreRecord>, const boost::json::value& json_value)
    {
        const boost::json::object& obj = json_value.as_object();

        return StoreRecord{
            json::get_optional<int>(obj, "sotre_id"),
            json::get_optional<int>(obj, "col"),
            json::get_optional<int>(obj, "row"),
            json::get_optional<StoreStatus>(obj, "store_status"),
            json::get_optional<std::string>(obj, "user_id")
        };
    }
}