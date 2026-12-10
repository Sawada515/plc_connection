/**
 * @file store.hpp
 * @brief データベース 基板格納テーブルに関する
 * @author sawada
 * @date 2026-12-09
 */

#ifndef STORE_HPP_
#define STORE_HPP_

#include "database_system_connector/json/json_helper.hpp"

#include <boost/json.hpp>

#include <optional>
#include <string>

namespace database_system_connector::models::records {
    enum class StoreStatus : int {
        Empty = 0,
        Stored = 1,
        Checking = 2,
        Checked = 3,
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const StoreStatus status);

    StoreStatus tag_invoke(boost::json::value_to_tag<StoreStatus>, const boost::json::value& json_value);

    struct StoreRecord {
        std::optional<int> store_id;
        std::optional<int> col;
        std::optional<int> row;

        std::optional<StoreStatus> store_status;
        std::optional<std::string> user_id;
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const StoreRecord& store_record);

    StoreRecord tag_invoke(boost::json::value_to_tag<StoreRecord>, const boost::json::value& json_value);
}

#endif //STORE_HPP_