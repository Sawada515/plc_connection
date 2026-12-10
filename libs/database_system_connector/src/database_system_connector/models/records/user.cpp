/**
 * @file user.hpp
 * @brief ユーザテーブルに関する
 * @author sawada
 * @date 2026-12-10
 */

#include "database_system_connector/models/records/user.hpp"

namespace database_system_connector::models::records {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRole role);

    UserRole tag_invoke(boost::json::value_to_tag<UserRole>, const boost::json::value& json_value);

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserStatus status);

    UserStatus tag_invoke(boost::json::value_to_tag<UserStatus>, const boost::json::value& json_value);

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRecord& record);

    UserRecord tag_invoke(boost::json::value_to_tag<UserRecord>, const boost::json::value& json_value);
}