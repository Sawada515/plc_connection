/**
 *  @file defect.hpp
 *  @brief Defect record model
 *  @author Sawada
 *  @date 2026-11-12
 */

#ifndef DEFECT_HPP
#define DEFECT_HPP

#include <boost/json.hpp>

#include <cstdint>
#include <string>
#include <array>
#include <string_view>
#include <optional>

namespace database_system_connector::models::records {
    enum class BoardSide {
        TOP,
        BOTTOM
    };

    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const BoardSide& board_side
    );

    BoardSide tag_invoke(
        boost::json::value_to_tag<BoardSide>,
        const boost::json::value& json_value
    );

    enum class DefectType : int {
        NoSolder                    = 0,
        ExcessSolder                = 1,
        InsufficientSolder          = 2,
        ExposedCopper               = 3,
        PoorWetting                 = 4,
        SolderBall                  = 5,
        SolderBridge                = 6,
        ExcessiveLeadProtrusion     = 7,
        InsufficientLeadProtrusion  = 8,
        ReversedPolarity            = 9,
        ReversedOrientation         = 10,
        ComponentMisalignment       = 11,
        LiftedComponent             = 12,
        LiftedTrace                 = 13
    };

    inline constexpr std::array<std::string_view, 14> kDefectTypeNames = {
        "未はんだ",
        "はんだ過剰",
        "はんだ不足",
        "はんだ赤目",
        "はんだ濡れ不足",
        "はんだボール",
        "ブリッジ",
        "リード線突き出し大",
        "リード線突き出し小",
        "極性逆",
        "取付方向逆",
        "実装の位置ずれ",
        "部品の浮き上がり",
        "パターンの剥離"
    };

    [[nodiscard]] constexpr std::string_view convert_defect_type_to_string (
        DefectType defect_type
    ) noexcept;

    struct DefectRecord {
        std::optional<int> defect_id;
        std::optional<BoardSide> board_side;
        std::optional<std::vector<int>> point;
        std::optional<float> area;
        std::optional<int> defect_type_id;
        std::optional<int> inspection_id;
    };

    void tag_invoke(
        boost::json::value_from_tag,
        boost::json::value& json_value,
        const DefectRecord& defect_record
    );

    DefectRecord tag_invoke(
        boost::json::value_to_tag<DefectRecord>,
        const boost::json::value& json_value
    );
}

#endif // DEFECT_HPP