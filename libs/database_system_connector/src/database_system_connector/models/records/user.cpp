/**
 * @file user.cpp
 * @brief ユーザテーブルに関する
 * @author sawada
 * @date 2026-12-10
 */

#include "database_system_connector/models/records/user.hpp"

#include <cassert>

namespace database_system_connector::models::records {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRole role)
    {
        json_value = (role == UserRole::Admin) ? "admin" : "user";
    }

    UserRole tag_invoke(boost::json::value_to_tag<UserRole>, const boost::json::value& json_value)
    {
        const boost::json::string role_str = json_value.as_string();

        if (role_str == "admin") {
            return UserRole::Admin;
        }
        else if (role_str == "user") {
            return UserRole::User;
        }
        else {
            assert(false && "Invalid UserRole value");
        }
    }

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserStatus status)
    {
        json_value = (status == UserStatus::Active) ? "active" : "inactive";
    }

    UserStatus tag_invoke(boost::json::value_to_tag<UserStatus>, const boost::json::value& json_value)
    {
        const boost::json::string status_str = json_value.as_string();

        if (status_str == "active") {
            return UserStatus::Active;
        }
        else if (status_str == "inactive") {
            return UserStatus::Inactive;
        }
        else {
            assert(false && "Invalid UserStatus value");
        }
    }

    void tag_invoke(boost::json::value_from_tag, boost::json::value& json_value, const UserRecord& record)
    {
        boost::json::object obj;

        json::set_optional(obj, "user_id", record.user_id);
        json::set_optional(obj, "role", record.role);
        json::set_optional(obj, "uuid", record.uuid);
        json::set_optional(obj, "user_status", record.user_status);

        json_value = std::move(obj);
    }

    UserRecord tag_invoke(boost::json::value_to_tag<UserRecord>, const boost::json::value& json_value)
    {
        const boost::json::object& obj = json_value.as_object();

        return UserRecord {
            json::get_optional<std::string>(obj, "user_id"),
            json::get_optional<UserRole>(obj, "role"),
            json::get_optional<std::string>(obj, "uuid"),
            json::get_optional<UserStatus>(obj, "user_status")
        };
    }
}