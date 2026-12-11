/**
 * @file database_connector.hpp
 * @brief データベース接続に関する
 * @author sawada
 * @date 2026-12-11
 */

#ifndef DATABASE_CONNECTOR_HPP_
#define DATABASE_CONNECTOR_HPP_

#include <string>

#include "database_system_connector/models/request.hpp"
#include "database_system_connector/models/response.hpp"
#include "database_system_connector/models/records/defect.hpp"
#include "database_system_connector/models/records/image.hpp"
#include "database_system_connector/models/records/inspection.hpp"
#include "database_system_connector/models/records/inspection_request.hpp"
#include "database_system_connector/models/records/store.hpp"
#include "database_system_connector/models/records/user.hpp"

#include <atomic>
#include <boost/json.hpp>
#include <boost/system/error_code.hpp>
#include <optional>
#include <string>

namespace database_system_connector {
    class DatabaseConnector {
      public:
        DatabaseConnector() = default;

        template <typename TData>
        [[nodiscard]] std::string build_request_json(
            models::QueryType query_type,
            models::Resource resource,
            const TData& data,
            int* request_id
        )
        {
            const int req_id = ++request_id_counter_;
            if (out_request_id) {
                *out_request_id = req_id;
            }

            models::DatabaseRequest<TData> request {
                req_id,
                query_type,
                resource,
                data
            };

            return boost::json::serialize(boost::json::value_from(request));
        }

        template <typename TPayload = boost::json::value>
        [[nodiscard]] std::optional<models::DatabaseResponse<TPayload>> parse_response_json(
            std::string& raw_json,
            boost::system::error_code& error_code
        )
        {
            boost::json::value json_value = json::parse(raw_json, error_code);
            if (error_code) {
                return std::nullopt;
            }
            try {
                return boost::json::value_to<models::DatabaseResponse<TPayload>>(json_value);
            }
            catch (const std::exception& e) {
                error_code = make_error_code(boost::system::errc::invalid_argument);

                return std::nullopt;
            }
        }

      private:
        std::atomic<int> request_id_counter_{0};
    };
}

#endif  // DATABASE_CONNECTOR_HPP_