#pragma once

#include <string>
#include "raylib.h"

namespace UI
{
    // Clean Modern Light Theme
    inline constexpr Color BG = {244, 247, 251, 255};
    inline constexpr Color SURFACE = {255, 255, 255, 255};
    inline constexpr Color SURFACE_HOVER = {238, 244, 252, 255};
    inline constexpr Color PANEL = {235, 241, 248, 255};

    // Emerald Green Accent
    inline constexpr Color ACCENT = {16, 158, 104, 255};
    inline constexpr Color ACCENT_DARK = {11, 128, 84, 255};
    inline constexpr Color ACCENT_HOVER = {20, 180, 118, 255};

    // Status & Action Colors
    inline constexpr Color DANGER = {220, 38, 38, 255};
    inline constexpr Color DANGER_HOVER = {239, 68, 68, 255};
    inline constexpr Color WARNING = {217, 119, 6, 255};
    inline constexpr Color PRIMARY_BLUE = {37, 99, 235, 255};
    inline constexpr Color PRIMARY_BLUE_HOVER = {29, 78, 216, 255};

    // Membership Tiers (Light Theme Pills)
    inline constexpr Color TIER_GOLD = {161, 98, 7, 255};
    inline constexpr Color TIER_GOLD_BG = {254, 243, 199, 255};
    inline constexpr Color TIER_SILVER = {51, 65, 85, 255};
    inline constexpr Color TIER_SILVER_BG = {226, 232, 240, 255};
    inline constexpr Color TIER_BRONZE = {154, 52, 18, 255};
    inline constexpr Color TIER_BRONZE_BG = {255, 237, 213, 255};

    // Typography
    inline constexpr Color TEXT = {15, 23, 42, 255};
    inline constexpr Color TEXT_MUTED = {100, 116, 139, 255};
    inline constexpr Color TEXT_DARK = {255, 255, 255, 255};

    // Input & Border Controls
    inline constexpr Color INPUT_BG = {250, 252, 255, 255};
    inline constexpr Color INPUT_BORDER = {203, 213, 225, 255};
    inline constexpr Color INPUT_ACTIVE = {16, 158, 104, 255};
    inline constexpr Color DIVIDER = {226, 232, 240, 255};
    inline constexpr Color BORDER = {212, 222, 235, 255};
    inline constexpr Color BORDER_LIGHT = {180, 196, 216, 255};
}

struct TextBox
{
    std::string text;

    int maxLen = 64;

    bool active = false;

    bool masked = false;

    int cursorPos = -1;

    bool selectAll = false;

    double lastClickTime = -1.0;

    float scrollX = 0.0f;
};

namespace UIHelper
{
    bool LoadUIFont(
        const char* fontPath,
        int baseSize = 32
    );

    void UnloadUIFont();

    Font GetUIFont();

    float MeasureText(
        const char* text,
        int fontSize = 16
    );

    bool Button(
        Rectangle rect,
        const char* label,
        Color normalBg = UI::ACCENT,
        Color hoverBg = UI::ACCENT_HOVER,
        Color textColor = UI::TEXT_DARK,
        int fontSize = 18
    );

    bool DangerButton(
        Rectangle rect,
        const char* label,
        int fontSize = 18
    );

    bool SecondaryButton(
        Rectangle rect,
        const char* label,
        int fontSize = 18
    );

    void DrawTextBox(
        Rectangle rect,
        TextBox& textBox,
        const char* placeholder = ""
    );

    void Label(
        float x,
        float y,
        const char* text,
        int fontSize = 16,
        Color color = UI::TEXT
    );

    void Panel(
        Rectangle rect,
        Color color = UI::PANEL,
        float roundness = 0.08f
    );

    void Divider(
        float x,
        float y,
        float width
    );

    void Message(
        Rectangle rect,
        const char* text,
        Color bg = UI::DANGER,
        int fontSize = 15
    );

    void StatusBadge(
        float x,
        float y,
        const char* status,
        int fontSize = 14
    );

    void TierBadge(
        float x,
        float y,
        const char* tierName,
        int fontSize = 14
    );

    void Card(
        Rectangle rect,
        Color color = UI::SURFACE,
        float roundness = 0.08f,
        Color borderColor = UI::BORDER
    );

    void StatCard(
        Rectangle rect,
        const char* label,
        const char* value,
        const char* subtext,
        Color accentColor = UI::ACCENT
    );

    std::string FormatVND(
        double amount
    );

    void BeginClip(
        Rectangle rect
    );

    void EndClip();

    void BeginScaledUI();

    void EndScaledUI();

    int GetUIWidth();

    int GetUIHeight();

    float GetUIScale();
}
