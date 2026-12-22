#include "UIHelper.h"

#include <cmath>
#include <string>
#include "ctdl/DanhSach.h"

namespace
{
    Font uiFont{};

    bool uiFontLoaded = false;

    constexpr float FONT_SPACING = 0.8f;

    constexpr float BASE_UI_WIDTH = 1280.0f;
    constexpr float BASE_UI_HEIGHT = 720.0f;
    float uiScale = 1.0f;
    float uiVirtualWidth = BASE_UI_WIDTH;
    float uiVirtualHeight = BASE_UI_HEIGHT;
    bool scaledUIActive = false;
    bool clipActive = false;
    Rectangle clipRect{0.0f, 0.0f, 0.0f, 0.0f};
    double lastTextEditTime = 0.0;

    DanhSach<int> LoadTextCodepoints(const std::string& text)
    {
        DanhSach<int> result;
        if (text.empty()) return result;
        int count = 0;
        int* raw = LoadCodepoints(text.c_str(), &count);
        if (raw != nullptr)
        {
            for (int i = 0; i < count; ++i)
            {
                result.them(raw[i]);
            }
            UnloadCodepoints(raw);
        }
        return result;
    }

    std::string EncodeCodepoints(const DanhSach<int>& cps, int count)
    {
        std::string out;
        int n = (count < cps.kichThuoc()) ? count : cps.kichThuoc();
        for (int i = 0; i < n; ++i)
        {
            int utf8Len = 0;
            const char* utf8 = CodepointToUTF8(cps[i], &utf8Len);
            if (utf8 != nullptr && utf8Len > 0)
            {
                out.append(utf8, utf8Len);
            }
        }
        return out;
    }

    Font ActiveFont()
    {
        if (uiFontLoaded)
        {
            return uiFont;
        }

        return GetFontDefault();
    }

    float ScaleFontSize(int fontSize)
    {
        if (fontSize <= 14)
        {
            return static_cast<float>(fontSize) + 6.0f;
        }
        if (fontSize <= 20)
        {
            return static_cast<float>(fontSize) + 5.5f;
        }
        return static_cast<float>(fontSize) * 1.25f;
    }

    float TextWidthScaled(
        const char* text,
        float drawSize
    )
    {
        Vector2 textSize = MeasureTextEx(
            ActiveFont(),
            text,
            drawSize,
            FONT_SPACING
        );

        return textSize.x;
    }

    float DisplayPrefixWidth(const DanhSach<int>& cps, int count, bool masked, float drawSize)
    {
        int n = count;
        if (n < 0) n = 0;
        if (n > cps.kichThuoc()) n = cps.kichThuoc();
        if (n == 0) return 0.0f;
        if (masked)
        {
            std::string stars(static_cast<size_t>(n), '*');
            return TextWidthScaled(stars.c_str(), drawSize);
        }
        std::string prefix = EncodeCodepoints(cps, n);
        return TextWidthScaled(prefix.c_str(), drawSize);
    }

    void DrawUITextScaled(
        const char* text,
        float x,
        float y,
        float drawSize,
        Color color
    )
    {
        DrawTextEx(
            ActiveFont(),
            text,
            {x, y},
            drawSize,
            FONT_SPACING,
            color
        );
    }

    float FitFontSize(
        const char* text,
        int fontSize,
        float maxWidth,
        float maxHeight = 0.0f
    )
    {
        float size = ScaleFontSize(fontSize);
        if (maxHeight > 0.0f && size > maxHeight)
        {
            size = maxHeight;
        }
        if (maxWidth > 0.0f && text != nullptr)
        {
            float w = TextWidthScaled(text, size);
            if (w > maxWidth && w > 0.0f)
            {
                size *= (maxWidth / w);
            }
        }
        return size;
    }

    float TextWidth(
        const char* text,
        int fontSize
    )
    {
        return TextWidthScaled(text, ScaleFontSize(fontSize));
    }

    void DrawUIText(
        const char* text,
        float x,
        float y,
        int fontSize,
        Color color
    )
    {
        DrawUITextScaled(text, x, y, ScaleFontSize(fontSize), color);
    }

    DanhSach<int> BuildVietnameseCodepoints()
    {
        DanhSach<int> codepoints;

        for (int codepoint = 0x0020;
             codepoint <= 0x00FF;
             ++codepoint)
        {
            codepoints.push_back(codepoint);
        }

        for (int codepoint = 0x0100;
             codepoint <= 0x024F;
             ++codepoint)
        {
            codepoints.push_back(codepoint);
        }

        for (int codepoint = 0x0300;
             codepoint <= 0x036F;
             ++codepoint)
        {
            codepoints.push_back(codepoint);
        }

        for (int codepoint = 0x1EA0;
             codepoint <= 0x1EFF;
             ++codepoint)
        {
            codepoints.push_back(codepoint);
        }

        return codepoints;
    }
}

bool UIHelper::LoadUIFont(
    const char* fontPath,
    int baseSize
)
{
    UnloadUIFont();

    if (fontPath == nullptr)
    {
        TraceLog(
            LOG_WARNING,
            "UI font path is null. Using Raylib default font."
        );

        return false;
    }

    std::string path = fontPath;
    if (!FileExists(path.c_str()))
    {
        std::string p2 = "../" + path;
        std::string p3 = "../../" + path;
        if (FileExists(p2.c_str()))
        {
            path = p2;
        }
        else if (FileExists(p3.c_str()))
        {
            path = p3;
        }
    }

    if (!FileExists(path.c_str()))
    {
        TraceLog(
            LOG_WARNING,
            "UI font file not found: %s",
            path.c_str()
        );

        return false;
    }

    DanhSach<int> codepoints =
        BuildVietnameseCodepoints();

    uiFont = LoadFontEx(
        path.c_str(),
        baseSize,
        codepoints.layMang(),
        static_cast<int>(codepoints.size())
    );

    if (uiFont.texture.id == 0)
    {
        uiFont = {};

        TraceLog(
            LOG_WARNING,
            "Failed to load UI font: %s",
            fontPath
        );

        return false;
    }

    SetTextureFilter(
        uiFont.texture,
        TEXTURE_FILTER_BILINEAR
    );

    uiFontLoaded = true;

    TraceLog(
        LOG_INFO,
        "Loaded UI font: %s",
        fontPath
    );

    return true;
}

void UIHelper::UnloadUIFont()
{
    if (!uiFontLoaded)
    {
        return;
    }

    UnloadFont(uiFont);

    uiFont = {};

    uiFontLoaded = false;
}

Font UIHelper::GetUIFont()
{
    return ActiveFont();
}

float UIHelper::MeasureText(const char* text, int fontSize)
{
    return TextWidth(text, fontSize);
}

bool UIHelper::Button(
    Rectangle rect,
    const char* label,
    Color normalBg,
    Color hoverBg,
    Color textColor,
    int fontSize
)
{
    Vector2 mouse = GetMousePosition();

    bool inClip = !clipActive || CheckCollisionPointRec(mouse, clipRect);
    bool hover = inClip && CheckCollisionPointRec(mouse, rect);
    bool clicked = hover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

    Color backgroundColor = hover ? hoverBg : normalBg;

    // Subtle soft shadow on light background
    DrawRectangleRounded({rect.x, rect.y + 2, rect.width, rect.height}, 0.22f, 8, {15, 23, 42, 18});

    // Button body
    DrawRectangleRounded(rect, 0.22f, 8, backgroundColor);

    if (hover)
    {
        DrawRectangleRoundedLines(rect, 0.22f, 8, UI::ACCENT_DARK);
    }
    else
    {
        DrawRectangleRoundedLines(rect, 0.22f, 8, UI::BORDER);
    }

    float drawSize = FitFontSize(label, fontSize, rect.width - 10.0f, rect.height - 4.0f);
    float textW = TextWidthScaled(label, drawSize);
    float textX = rect.x + (rect.width - textW) / 2.0f;
    float textY = rect.y + (rect.height - drawSize) / 2.0f;

    DrawUITextScaled(label, textX, textY, drawSize, textColor);

    return clicked;
}

bool UIHelper::DangerButton(
    Rectangle rect,
    const char* label,
    int fontSize
)
{
    Vector2 mouse = GetMousePosition();
    bool inClip = !clipActive || CheckCollisionPointRec(mouse, clipRect);
    bool hover = inClip && CheckCollisionPointRec(mouse, rect);
    bool clicked = hover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

    Color bg = hover ? UI::DANGER : Color{254, 242, 242, 255};
    Color border = hover ? UI::DANGER : Color{252, 165, 165, 255};
    Color textCol = hover ? Color{255, 255, 255, 255} : UI::DANGER;

    DrawRectangleRounded({rect.x, rect.y + 2, rect.width, rect.height}, 0.22f, 8, {15, 23, 42, 14});
    DrawRectangleRounded(rect, 0.22f, 8, bg);
    DrawRectangleRoundedLines(rect, 0.22f, 8, border);

    float drawSize = FitFontSize(label, fontSize, rect.width - 10.0f, rect.height - 4.0f);
    float textW = TextWidthScaled(label, drawSize);
    float textX = rect.x + (rect.width - textW) / 2.0f;
    float textY = rect.y + (rect.height - drawSize) / 2.0f;
    DrawUITextScaled(label, textX, textY, drawSize, textCol);

    return clicked;
}

bool UIHelper::SecondaryButton(
    Rectangle rect,
    const char* label,
    int fontSize
)
{
    Vector2 mouse = GetMousePosition();
    bool inClip = !clipActive || CheckCollisionPointRec(mouse, clipRect);
    bool hover = inClip && CheckCollisionPointRec(mouse, rect);
    bool clicked = hover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

    Color bg = hover ? UI::SURFACE_HOVER : UI::SURFACE;
    Color border = hover ? UI::ACCENT : UI::INPUT_BORDER;
    Color textCol = hover ? UI::ACCENT_DARK : UI::TEXT;

    DrawRectangleRounded({rect.x, rect.y + 2, rect.width, rect.height}, 0.22f, 8, {15, 23, 42, 14});
    DrawRectangleRounded(rect, 0.22f, 8, bg);
    DrawRectangleRoundedLines(rect, 0.22f, 8, border);

    float drawSize = FitFontSize(label, fontSize, rect.width - 10.0f, rect.height - 4.0f);
    float textW = TextWidthScaled(label, drawSize);
    float textX = rect.x + (rect.width - textW) / 2.0f;
    float textY = rect.y + (rect.height - drawSize) / 2.0f;
    DrawUITextScaled(label, textX, textY, drawSize, textCol);

    return clicked;
}

void UIHelper::DrawTextBox(
    Rectangle rect,
    TextBox& textBox,
    const char* placeholder
)
{
    constexpr float PADDING = 10.0f;
    constexpr int FONT_SIZE = 16;
    float drawSize = ScaleFontSize(FONT_SIZE);

    Vector2 mouse = GetMousePosition();
    bool inClip = !clipActive || CheckCollisionPointRec(mouse, clipRect);
    bool hover = inClip && CheckCollisionPointRec(mouse, rect);

    DanhSach<int> cps = LoadTextCodepoints(textBox.text);
    int cpCount = cps.kichThuoc();
    if (textBox.cursorPos < 0 || textBox.cursorPos > cpCount)
    {
        textBox.cursorPos = cpCount;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if (hover)
        {
            double now = GetTime();
            bool isDouble = textBox.active
                && textBox.lastClickTime >= 0.0
                && (now - textBox.lastClickTime) < 0.35;
            textBox.lastClickTime = now;
            textBox.active = true;
            lastTextEditTime = now;

            if (isDouble && cpCount > 0)
            {
                textBox.selectAll = true;
                textBox.cursorPos = cpCount;
            }
            else
            {
                textBox.selectAll = false;
                float clickX = mouse.x - (rect.x + PADDING) + textBox.scrollX;
                if (clickX <= 0.0f)
                {
                    textBox.cursorPos = 0;
                }
                else
                {
                    int newPos = cpCount;
                    float prevW = 0.0f;
                    for (int i = 0; i < cpCount; ++i)
                    {
                        float nextW = DisplayPrefixWidth(cps, i + 1, textBox.masked, drawSize);
                        if (clickX < (prevW + nextW) * 0.5f)
                        {
                            newPos = i;
                            break;
                        }
                        prevW = nextW;
                    }
                    textBox.cursorPos = newPos;
                }
            }
        }
        else
        {
            textBox.active = false;
            textBox.selectAll = false;
        }
    }

    if (textBox.active)
    {
        bool ctrl = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
        auto keyRepeat = [](int key) {
            return IsKeyPressed(key) || IsKeyPressedRepeat(key);
        };
        bool textChanged = false;

        if (ctrl && IsKeyPressed(KEY_A))
        {
            textBox.selectAll = (cpCount > 0);
            textBox.cursorPos = cpCount;
            lastTextEditTime = GetTime();
        }

        if (ctrl && IsKeyPressed(KEY_C) && !textBox.masked && !textBox.text.empty())
        {
            SetClipboardText(textBox.text.c_str());
        }

        if (ctrl && IsKeyPressed(KEY_V))
        {
            const char* clipText = GetClipboardText();
            if (clipText != nullptr && clipText[0] != '\0')
            {
                if (textBox.selectAll)
                {
                    cps.xoaHet();
                    cpCount = 0;
                    textBox.cursorPos = 0;
                    textBox.selectAll = false;
                    textChanged = true;
                }
                DanhSach<int> pasteCps = LoadTextCodepoints(std::string(clipText));
                for (int i = 0; i < pasteCps.kichThuoc() && cpCount < textBox.maxLen; ++i)
                {
                    if (pasteCps[i] >= 32)
                    {
                        cps.chen(textBox.cursorPos, pasteCps[i]);
                        ++textBox.cursorPos;
                        ++cpCount;
                        textChanged = true;
                    }
                }
                lastTextEditTime = GetTime();
            }
        }

        if (keyRepeat(KEY_LEFT))
        {
            if (textBox.selectAll)
            {
                textBox.cursorPos = 0;
                textBox.selectAll = false;
            }
            else if (textBox.cursorPos > 0)
            {
                --textBox.cursorPos;
            }
            lastTextEditTime = GetTime();
        }

        if (keyRepeat(KEY_RIGHT))
        {
            if (textBox.selectAll)
            {
                textBox.cursorPos = cpCount;
                textBox.selectAll = false;
            }
            else if (textBox.cursorPos < cpCount)
            {
                ++textBox.cursorPos;
            }
            lastTextEditTime = GetTime();
        }

        if (IsKeyPressed(KEY_HOME))
        {
            textBox.cursorPos = 0;
            textBox.selectAll = false;
            lastTextEditTime = GetTime();
        }

        if (IsKeyPressed(KEY_END))
        {
            textBox.cursorPos = cpCount;
            textBox.selectAll = false;
            lastTextEditTime = GetTime();
        }

        int codepoint = GetCharPressed();
        while (codepoint > 0)
        {
            if (!ctrl && codepoint >= 32)
            {
                if (textBox.selectAll)
                {
                    cps.xoaHet();
                    cpCount = 0;
                    textBox.cursorPos = 0;
                    textBox.selectAll = false;
                    textChanged = true;
                }
                if (cpCount < textBox.maxLen)
                {
                    cps.chen(textBox.cursorPos, codepoint);
                    ++textBox.cursorPos;
                    ++cpCount;
                    textChanged = true;
                }
                lastTextEditTime = GetTime();
            }
            codepoint = GetCharPressed();
        }

        if (keyRepeat(KEY_BACKSPACE))
        {
            if (textBox.selectAll)
            {
                cps.xoaHet();
                cpCount = 0;
                textBox.cursorPos = 0;
                textBox.selectAll = false;
                textChanged = true;
                lastTextEditTime = GetTime();
            }
            else if (textBox.cursorPos > 0)
            {
                cps.xoaTai(textBox.cursorPos - 1);
                --textBox.cursorPos;
                --cpCount;
                textChanged = true;
                lastTextEditTime = GetTime();
            }
        }

        if (keyRepeat(KEY_DELETE))
        {
            if (textBox.selectAll)
            {
                cps.xoaHet();
                cpCount = 0;
                textBox.cursorPos = 0;
                textBox.selectAll = false;
                textChanged = true;
                lastTextEditTime = GetTime();
            }
            else if (textBox.cursorPos < cpCount)
            {
                cps.xoaTai(textBox.cursorPos);
                --cpCount;
                textChanged = true;
                lastTextEditTime = GetTime();
            }
        }

        if (textChanged)
        {
            textBox.text = EncodeCodepoints(cps, cpCount);
        }
    }

    Color borderColor;
    if (textBox.active)
    {
        borderColor = UI::INPUT_ACTIVE;
    }
    else if (hover)
    {
        borderColor = UI::TEXT_MUTED;
    }
    else
    {
        borderColor = UI::INPUT_BORDER;
    }

    DrawRectangleRounded(rect, 0.15f, 8, UI::INPUT_BG);
    DrawRectangleRoundedLines(rect, 0.15f, 8, borderColor);

    float textX = rect.x + PADDING;
    float textY = rect.y + (rect.height - drawSize) / 2.0f;
    float innerW = rect.width - PADDING * 2.0f;
    if (innerW < 1.0f) innerW = 1.0f;

    float cursorOffsetX = DisplayPrefixWidth(cps, textBox.cursorPos, textBox.masked, drawSize);
    float totalW = DisplayPrefixWidth(cps, cpCount, textBox.masked, drawSize);

    if (totalW <= innerW)
    {
        textBox.scrollX = 0.0f;
    }
    else
    {
        if (cursorOffsetX - textBox.scrollX > innerW - 2.0f)
        {
            textBox.scrollX = cursorOffsetX - innerW + 2.0f;
        }
        if (cursorOffsetX - textBox.scrollX < 0.0f)
        {
            textBox.scrollX = cursorOffsetX;
        }
        float maxScroll = totalW - innerW + 2.0f;
        if (textBox.scrollX > maxScroll) textBox.scrollX = maxScroll;
        if (textBox.scrollX < 0.0f) textBox.scrollX = 0.0f;
    }

    std::string displayText;
    if (textBox.masked)
    {
        displayText = std::string(static_cast<size_t>(cpCount), '*');
    }
    else
    {
        displayText = textBox.text;
    }

    bool prevClip = clipActive;
    Rectangle prevRect = clipRect;
    Rectangle innerClip{rect.x + 2.0f, rect.y + 1.0f, rect.width - 4.0f, rect.height - 2.0f};
    if (prevClip)
    {
        float x1 = (innerClip.x > prevRect.x) ? innerClip.x : prevRect.x;
        float y1 = (innerClip.y > prevRect.y) ? innerClip.y : prevRect.y;
        float x2 = ((innerClip.x + innerClip.width) < (prevRect.x + prevRect.width))
            ? (innerClip.x + innerClip.width) : (prevRect.x + prevRect.width);
        float y2 = ((innerClip.y + innerClip.height) < (prevRect.y + prevRect.height))
            ? (innerClip.y + innerClip.height) : (prevRect.y + prevRect.height);
        innerClip = {x1, y1, (x2 > x1) ? (x2 - x1) : 0.0f, (y2 > y1) ? (y2 - y1) : 0.0f};
    }

    BeginClip(innerClip);

    float drawX = textX - textBox.scrollX;

    if (textBox.active && textBox.selectAll && cpCount > 0)
    {
        DrawRectangleRec({drawX, textY, totalW, drawSize}, {191, 219, 254, 255});
    }

    if (textBox.text.empty() && !textBox.active)
    {
        DrawUITextScaled(placeholder, drawX, textY, drawSize, UI::TEXT_MUTED);
    }
    else
    {
        DrawUITextScaled(displayText.c_str(), drawX, textY, drawSize, UI::TEXT);
    }

    if (
        textBox.active &&
        ((GetTime() - lastTextEditTime) < 0.45 || static_cast<int>(GetTime() * 2) % 2 == 0)
    )
    {
        DrawRectangleRec(
            {drawX + cursorOffsetX, textY, 1.5f, drawSize},
            UI::TEXT
        );
    }

    if (prevClip)
    {
        BeginClip(prevRect);
    }
    else
    {
        EndClip();
    }
}

void UIHelper::Label(
    float x,
    float y,
    const char* text,
    int fontSize,
    Color color
)
{
    DrawUIText(
        text,
        x,
        y,
        fontSize,
        color
    );
}

void UIHelper::Panel(
    Rectangle rect,
    Color color,
    float roundness
)
{
    // Delicate light shadow
    DrawRectangleRounded({rect.x, rect.y + 2, rect.width, rect.height}, roundness, 8, {15, 23, 42, 12});
    DrawRectangleRounded(rect, roundness, 8, color);
    DrawRectangleRoundedLines(rect, roundness, 8, UI::BORDER);
}

void UIHelper::Card(
    Rectangle rect,
    Color color,
    float roundness,
    Color borderColor
)
{
    DrawRectangleRounded({rect.x, rect.y + 3, rect.width, rect.height}, roundness, 8, {15, 23, 42, 16});
    DrawRectangleRounded(rect, roundness, 8, color);
    DrawRectangleRoundedLines(rect, roundness, 8, borderColor);
}

void UIHelper::StatCard(
    Rectangle rect,
    const char* label,
    const char* value,
    const char* subtext,
    Color accentColor
)
{
    Card(rect, UI::SURFACE, 0.12f, UI::BORDER);

    // Left accent pill
    DrawRectangleRounded({rect.x + 8, rect.y + 12, 4, rect.height - 24}, 0.5f, 4, accentColor);

    // Label
    Label(rect.x + 20, rect.y + 6, label, 13, UI::TEXT_MUTED);

    // Value
    Label(rect.x + 20, rect.y + 26, value, 20, UI::TEXT);

    // Subtext
    if (subtext && subtext[0] != '\0')
    {
        Label(rect.x + 20, rect.y + 52, subtext, 12, accentColor);
    }
}

void UIHelper::Divider(
    float x,
    float y,
    float width
)
{
    DrawRectangleRec(
        {x, y, width, 1.0f},
        UI::DIVIDER
    );
}

void UIHelper::Message(
    Rectangle rect,
    const char* text,
    Color bg,
    int fontSize
)
{
    DrawRectangleRounded(
        rect,
        0.2f,
        8,
        bg
    );

    float drawSize = FitFontSize(text, fontSize, rect.width - 10.0f, rect.height - 4.0f);
    float textW =
        TextWidthScaled(text, drawSize);

    float textX =
        rect.x +
        (rect.width - textW) / 2.0f;

    float textY =
        rect.y +
        (rect.height - drawSize) / 2.0f;

    DrawUITextScaled(
        text,
        textX,
        textY,
        drawSize,
        UI::TEXT_DARK
    );
}

void UIHelper::StatusBadge(
    float x,
    float y,
    const char* status,
    int fontSize
)
{
    Color backgroundColor = UI::PANEL;
    Color foregroundColor = UI::TEXT_MUTED;
    Color borderColor = UI::BORDER;

    std::string statusValue = (status != nullptr) ? status : "";
    std::string displayLabel = statusValue;

    if (statusValue == "BOOKED" || statusValue == "DA DAT" || statusValue == "ĐÃ ĐẶT" || statusValue == "Đã đặt")
    {
        displayLabel = "Đã đặt";
        backgroundColor = {219, 234, 254, 255};
        foregroundColor = {29, 78, 216, 255};
        borderColor = {147, 197, 253, 255};
    }
    else if (statusValue == "CANCELLED" || statusValue == "DA HUY" || statusValue == "ĐÃ HỦY" || statusValue == "Đã hủy" ||
             statusValue == "KHOA" || statusValue == "Bi khoa" || statusValue == "Bị khóa")
    {
        if (statusValue == "Bi khoa" || statusValue == "Bị khóa" || statusValue == "KHOA")
            displayLabel = "Bị khóa";
        else
            displayLabel = "Đã hủy";
        backgroundColor = {254, 226, 226, 255};
        foregroundColor = {185, 28, 28, 255};
        borderColor = {252, 165, 165, 255};
    }
    else if (statusValue == "COMPLETED" || statusValue == "Hoàn thành")
    {
        displayLabel = "Hoàn thành";
        backgroundColor = {209, 250, 229, 255};
        foregroundColor = {6, 95, 70, 255};
        borderColor = {110, 231, 183, 255};
    }
    else if (statusValue == "PAID" || statusValue == "Đã thanh toán")
    {
        displayLabel = "Đã thanh toán";
        backgroundColor = {209, 250, 229, 255};
        foregroundColor = {6, 95, 70, 255};
        borderColor = {110, 231, 183, 255};
    }
    else if (statusValue == "HOAT DONG" || statusValue == "Hoat dong" || statusValue == "Hoạt động")
    {
        displayLabel = "Hoạt động";
        backgroundColor = {209, 250, 229, 255};
        foregroundColor = {6, 95, 70, 255};
        borderColor = {110, 231, 183, 255};
    }
    else if (statusValue == "TAM DUNG" || statusValue == "Tam dung" || statusValue == "Tạm dừng")
    {
        displayLabel = "Tạm dừng";
        backgroundColor = {254, 243, 199, 255};
        foregroundColor = {180, 83, 9, 255};
        borderColor = {252, 211, 77, 255};
    }
    else if (statusValue == "TRONG" || statusValue == "Còn trống")
    {
        displayLabel = "Còn trống";
        backgroundColor = {209, 250, 229, 255};
        foregroundColor = {6, 95, 70, 255};
        borderColor = {110, 231, 183, 255};
    }
    else if (statusValue == "UNPAID" || statusValue == "CHUA THANH TOAN" || statusValue == "Chưa thanh toán")
    {
        displayLabel = "Chưa thanh toán";
        backgroundColor = {254, 243, 199, 255};
        foregroundColor = {180, 83, 9, 255};
        borderColor = {252, 211, 77, 255};
    }
    else if (statusValue == "CHO XAC NHAN" || statusValue == "Chờ xác nhận")
    {
        displayLabel = "Chờ xác nhận";
        backgroundColor = {254, 243, 199, 255};
        foregroundColor = {180, 83, 9, 255};
        borderColor = {252, 211, 77, 255};
    }
    else if (statusValue == "Vang" || statusValue == "Vàng" || statusValue == "GOLD")
    {
        displayLabel = "Vàng";
        backgroundColor = UI::TIER_GOLD_BG;
        foregroundColor = UI::TIER_GOLD;
        borderColor = {251, 191, 36, 255};
    }
    else if (statusValue == "Bac" || statusValue == "Bạc" || statusValue == "SILVER")
    {
        displayLabel = "Bạc";
        backgroundColor = UI::TIER_SILVER_BG;
        foregroundColor = UI::TIER_SILVER;
        borderColor = {148, 163, 184, 255};
    }
    else if (statusValue == "Dong" || statusValue == "Đồng" || statusValue == "BRONZE")
    {
        displayLabel = "Đồng";
        backgroundColor = UI::TIER_BRONZE_BG;
        foregroundColor = UI::TIER_BRONZE;
        borderColor = {251, 146, 60, 255};
    }

    float drawSize = ScaleFontSize(fontSize);
    float textW = TextWidthScaled(displayLabel.c_str(), drawSize);
    float badgeW = textW + 18.0f;
    float badgeH = drawSize + 6.0f;

    DrawRectangleRounded({x, y, badgeW, badgeH}, 0.5f, 8, backgroundColor);
    DrawRectangleRoundedLines({x, y, badgeW, badgeH}, 0.5f, 8, borderColor);
    DrawUITextScaled(displayLabel.c_str(), x + 9.0f, y + 3.0f, drawSize, foregroundColor);
}

void UIHelper::TierBadge(
    float x,
    float y,
    const char* tierName,
    int fontSize
)
{
    std::string tier = tierName ? tierName : "Dong";
    StatusBadge(x, y, tier.c_str(), fontSize);
}

std::string UIHelper::FormatVND(
    double amount
)
{
    long long value =
        static_cast<long long>(amount);

    std::string source =
        std::to_string(value);

    std::string result;

    int count = 0;

    for (
        int i = static_cast<int>(source.size()) - 1;
        i >= 0;
        --i
    )
    {
        if (
            count > 0 &&
            count % 3 == 0
        )
        {
            result =
                "." + result;
        }

        result =
            source[i] + result;

        ++count;
    }

    return result + " VND";
}

void UIHelper::BeginClip(
    Rectangle rect
)
{
    clipActive = true;
    clipRect = rect;

    float s = scaledUIActive ? uiScale : 1.0f;
    int x  = static_cast<int>(std::floor(rect.x * s));
    int y  = static_cast<int>(std::floor(rect.y * s));
    int x2 = static_cast<int>(std::ceil((rect.x + rect.width) * s));
    int y2 = static_cast<int>(std::ceil((rect.y + rect.height) * s));
    int w  = (x2 > x) ? (x2 - x) : 0;
    int h  = (y2 > y) ? (y2 - y) : 0;
    BeginScissorMode(x, y, w, h);
}

void UIHelper::EndClip()
{
    clipActive = false;
    EndScissorMode();
}

void UIHelper::BeginScaledUI()
{
    int winW = GetScreenWidth();
    int winH = GetScreenHeight();
    if (winW < 1) winW = 1;
    if (winH < 1) winH = 1;

    float scaleX = static_cast<float>(winW) / BASE_UI_WIDTH;
    float scaleY = static_cast<float>(winH) / BASE_UI_HEIGHT;
    uiScale = (scaleX < scaleY) ? scaleX : scaleY;
    if (uiScale < 0.25f) uiScale = 0.25f;

    uiVirtualWidth = static_cast<float>(winW) / uiScale;
    uiVirtualHeight = static_cast<float>(winH) / uiScale;

    SetMouseOffset(0, 0);
    SetMouseScale(1.0f / uiScale, 1.0f / uiScale);

    Camera2D cam{};
    cam.offset = {0.0f, 0.0f};
    cam.target = {0.0f, 0.0f};
    cam.rotation = 0.0f;
    cam.zoom = uiScale;
    BeginMode2D(cam);

    scaledUIActive = true;
    clipActive = false;
}

void UIHelper::EndScaledUI()
{
    clipActive = false;
    if (scaledUIActive)
    {
        EndMode2D();
        scaledUIActive = false;
    }
    SetMouseOffset(0, 0);
    SetMouseScale(1.0f, 1.0f);
}

int UIHelper::GetUIWidth()
{
    return scaledUIActive
        ? static_cast<int>(std::ceil(uiVirtualWidth))
        : GetScreenWidth();
}

int UIHelper::GetUIHeight()
{
    return scaledUIActive
        ? static_cast<int>(std::ceil(uiVirtualHeight))
        : GetScreenHeight();
}

float UIHelper::GetUIScale()
{
    return uiScale;
}
