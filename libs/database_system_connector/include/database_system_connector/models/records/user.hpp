/**
 * @file user.hpp
 * @brief ユーザテーブルに関する
 * @author sawada
 * @date 2026-12-10
 */

#ifndef USER_HPP_
#define USER_HPP_

#include "database_system_connector/json/json_helper.hpp"

#include <boost/json.hpp>

#include <optional>

namespace database_system_connector::models::records {
    enum class UserRole {
        Admin,
        User
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRole role);

    UserRole tag_invoke(boost::json::value_to_tag<UserRole>, const boost::json::value& json_value);

    enum class UserStatus {
        Active,
        Inactive
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserStatus status);

    UserStatus tag_invoke(boost::json::value_to_tag<UserStatus>, const boost::json::value& json_value);

    struct UserRecord {
        std::optional<std::string> user_id;
        std::optional<UserRole> role;
        std::optional<std::string> uuid;
        std::optional<UserStatus> user_status;
    };

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRecord& record);

    UserRecord tag_invoke(boost::json::value_to_tag<UserRecord>, const boost::json::value& json_value);
}

#endif  // USER_HPP_