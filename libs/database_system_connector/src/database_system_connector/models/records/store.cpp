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
        const std::string& status_str = json_value.as_string();


    }

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const StoreRecord& store_record)
    {

    }

    StoreRecord tag_invoke(boost::json::value_to_tag<StoreRecord>, const boost::json::value& json_value)
    {

    }
}