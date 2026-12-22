#include "CustomerUI.h"
#include "UIHelper.h"
#include "BoDatSan.h"
#include "raylib.h"
#include <string>
#include "ctdl/DanhSach.h"
#include <cmath>
#include <cstdio>
#include <ctime>

namespace
{
    static float MeasureUIWidth(const char* text, float fontSize)
    {
        return UIHelper::MeasureText(text, static_cast<int>(fontSize));
    }

    static void DrawUIText(const char* text, float x, float y,
                           float fontSize, Color color)
    {
        UIHelper::Label(x, y, text, static_cast<int>(fontSize), color);
    }
}

static void DrawHeader(AppState& app, const char* title)
{
    const int W = UIHelper::GetUIWidth();
    DrawRectangle(0, 0, W, 58, UI::SURFACE);
    DrawRectangle(0, 56, W, 2, UI::ACCENT);

    DrawUIText("FOOTBALL 24/7", 20.0f, 16.0f, 19.0f, UI::ACCENT_DARK);

    float tw = MeasureUIWidth(title, 18.0f);
    DrawUIText(title, (W - tw) / 2.0f, 18.0f, 18.0f, UI::TEXT);

    const KhachHang* kh = app.qlKH.timTheoId(app.session.getMaKhachHang());
    if (kh)
    {
        std::string name = kh->getHoTen();
        float nw = MeasureUIWidth(name.c_str(), 14.0f);
        float badgeX = W - nw - 195.0f;
        DrawRectangleRounded({badgeX, 12, nw + 18, 32}, 0.5f, 6, UI::PANEL);
        DrawRectangleRoundedLines({badgeX, 12, nw + 18, 32}, 0.5f, 6, UI::BORDER);
        DrawUIText(name.c_str(), badgeX + 9, 20.0f, 14.0f, UI::TEXT);

        // Tier badge
        UIHelper::TierBadge(W - 170.0f, 16.0f, kh->getTenHang().c_str(), 12);
    }

    if (UIHelper::SecondaryButton({(float)W - 90.0f, 14.0f, 75.0f, 28.0f}, "Thoát", 12))
    {
        app.session.logout();
        app.goTo(Screen::LOGIN);
    }
}

static bool BackButton(AppState& app)
{
    bool b = UIHelper::SecondaryButton({16, 68, 110, 32}, "< Quay lại", 13);
    if (b) app.goBack();
    return b;
}

void DrawCustomerDashboard(AppState& app)
{
    const int W = UIHelper::GetUIWidth();

    ClearBackground(UI::BG);
    DrawHeader(app, "TRANG CHỦ KHÁCH HÀNG");

    const KhachHang* kh = app.qlKH.timTheoId(app.session.getMaKhachHang());

    // Loyalty VIP Member Banner Card
    float cardX = 30, cardY = 72, cardW = (float)(W - 60), cardH = 92;
    Color tierBorder = UI::BORDER;
    if (kh && kh->getTenHang() == "Vang") tierBorder = UI::TIER_GOLD;
    else if (kh && kh->getTenHang() == "Bac") tierBorder = UI::TIER_SILVER;

    UIHelper::Card({cardX, cardY, cardW, cardH}, UI::SURFACE, 0.1f, tierBorder);

    std::string welcome = kh ? ("Xin chào, " + kh->getHoTen() + "!") : "Xin chào Quý khách!";
    UIHelper::Label(cardX + 24, cardY + 16, welcome.c_str(), 20, UI::TEXT);

    if (kh)
    {
        std::string pts = "Điểm thưởng tích lũy: " + std::to_string(kh->getDiemTichLuy()) + " điểm";
        UIHelper::Label(cardX + 24, cardY + 44, pts.c_str(), 14, UI::TEXT_MUTED);

        int pct = (int)(kh->getTyLeGiamGia() * 100);
        std::string perk = (pct > 0) ? ("Đặc quyền thành viên: Giảm trực tiếp " + std::to_string(pct) + "% tiền sân")
                                     : "Đặt sân và thanh toán để tích điểm nâng hạng Bạc (giảm 5%) & Vàng (giảm 10%)";
        Color perkCol = (pct > 0) ? UI::ACCENT_DARK : UI::TEXT_MUTED;
        UIHelper::Label(cardX + 24, cardY + 66, perk.c_str(), 13, perkCol);

        // Right side badge
        float badgeX = cardX + cardW - 140;
        UIHelper::TierBadge(badgeX, cardY + 28, kh->getTenHang().c_str(), 15);
    }

    const float btnW = 280, btnH = 74;
    const float gapX = 32, gapY = 18;
    float startX = (W - (btnW * 2 + gapX)) / 2.0f;
    float startY = cardY + cardH + 24.0f;

    struct MenuItem { const char* label; Screen dest; bool highlight; };
    MenuItem items[] = {
        { "TRA CỨU SÂN BÓNG",    Screen::CUSTOMER_FIELDS,        false },
        { "ĐẶT SÂN NHANH",       Screen::CUSTOMER_BOOKING,       true  },
        { "LỊCH ĐẶT CỦA TÔI",    Screen::CUSTOMER_MY_BOOKINGS,   false },
        { "HÓA ĐƠN & CHI TIẾT",  Screen::CUSTOMER_MY_INVOICES,   false },
        { "HỒ SƠ & HỘI VIÊN",    Screen::CUSTOMER_PROFILE,       false },
        { "ĐỔI MẬT KHẨU",        Screen::CUSTOMER_CHANGE_PASSWORD, false},
    };
    int n = (int)(sizeof(items) / sizeof(items[0]));

    for (int i = 0; i < n; ++i)
    {
        int col = i % 2;
        int row = i / 2;
        Rectangle rect = {
            startX + col * (btnW + gapX),
            startY + row * (btnH + gapY),
            btnW, btnH
        };
        Color bg = items[i].highlight ? UI::ACCENT : UI::SURFACE;
        Color hov = items[i].highlight ? UI::ACCENT_HOVER : UI::SURFACE_HOVER;
        Color fgc = items[i].highlight ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button(rect, items[i].label, bg, hov, fgc, 16))
            app.goTo(items[i].dest);
    }

    float logY = startY + 3 * (btnH + gapY) + 16;
    if (UIHelper::DangerButton({(W - 240) / 2.0f, logY, 240, 44}, "ĐĂNG XUẤT", 15))
    {
        app.session.logout();
        app.saveAll();
        app.goTo(Screen::LOGIN);
    }
}

static float fieldScrollY = 0.0f;

void DrawCustomerFields(AppState& app)
{
    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);
    DrawHeader(app, "Sân bóng");
    BackButton(app);

    UIHelper::Label(20, 112, "Danh sách sân bóng đang hoạt động", 15, UI::TEXT_MUTED);

    const auto& fields = app.qlSan.getDanhSach();
    float listY = 140;
    float listH = H - listY - 20;
    float cardH = 100;
    float cardW = W - 60;

    int totalActiveFields = 0;
    for (const auto& sanPtr : fields)
        if (sanPtr && sanPtr->getTrangThai()) ++totalActiveFields;
    float fieldMaxScroll = static_cast<float>(totalActiveFields) * (cardH + 4.0f) - listH;
    if (fieldMaxScroll < 0.0f) fieldMaxScroll = 0.0f;
    fieldScrollY -= GetMouseWheelMove() * 20;
    if (fieldScrollY < 0.0f) fieldScrollY = 0.0f;
    if (fieldScrollY > fieldMaxScroll) fieldScrollY = fieldMaxScroll;

    UIHelper::BeginClip({30, listY, (float)(W - 60), listH});

    float y = listY - fieldScrollY;
    int activeFieldCount = 0;

    for (const auto& sanPtr : fields)
    {
        const SanBong& sb = *sanPtr;
        if (!sb.getTrangThai())
            continue;

        ++activeFieldCount;

        UIHelper::Panel({30, y, cardW, cardH - 6}, UI::SURFACE, 0.06f);

        std::string name = "Sân: " + sb.getTenSan() + "  (Mã: " + std::to_string(sb.getId()) + ")";
        UIHelper::Label(46, y + 10, name.c_str(), 16, UI::ACCENT);

        std::string loai = "Loại sân: " + sb.getLoaiSan();
        UIHelper::Label(46, y + 34, loai.c_str(), 14, UI::TEXT);

        double heSo = sb.getHeSoGia();
        std::string gia = "Giá/giờ: 8h " + UIHelper::FormatVND(app.chinhSachGia.layGia(8) * heSo)
                        + "  |  17h " + UIHelper::FormatVND(app.chinhSachGia.layGia(17) * heSo)
                        + "  |  19h (giờ vàng) " + UIHelper::FormatVND(app.chinhSachGia.layGia(19) * heSo);
        UIHelper::Label(46, y + 54, gia.c_str(), 13, UI::TEXT_MUTED);

        float badgeW = UIHelper::MeasureText("Hoạt động", 12) + 20.0f;
        UIHelper::StatusBadge(30.0f + cardW - badgeW - 16.0f, y + 10, "Hoạt động", 12);

        y += cardH + 4;
    }

    UIHelper::EndClip();

    if (activeFieldCount == 0)
    {
        UIHelper::Label(
            30,
            (float)(H / 2),
            "Hiện không có sân bóng nào đang hoạt động.",
            16,
            UI::TEXT_MUTED);
    }
}

static TextBox bkDate;
static TextBox bkStartTimeBox;
static TextBox bkHoursBox;
static int     bkSelectedSan = -1;
static int     bkStartMin = 18 * 60;
static int     bkDurationMin = 120;
static bool    bkEarlyMorning = false;
static std::string bkMsg;
static bool    bkMsgSuccess = false;
static bool    bkInit = false;
static BangBam<int, int> bkSvcQty;
static bool    bkShowServices = false;
static float   bkSvcScrollY = 0.0f;

static std::string formatPhut(int phut)
{
    int p = ((phut % 1440) + 1440) % 1440;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d", p / 60, p % 60);
    return buf;
}

static bool laDonXuyenDem(const DatSan& ds)
{
    int bd = BoDatSan::phanTichGio(ds.getGioBatDau());
    int kt = BoDatSan::phanTichGio(ds.getGioKetThuc());
    return (bd >= 0 && kt >= 0 && kt < bd);
}

static std::string dinhDangThoiGianDatSan(const DatSan& ds)
{
    std::string kq = std::string(ds.getNgay().c_str()) + "  "
                   + ds.getGioBatDau().c_str() + " - " + ds.getGioKetThuc().c_str();
    if (laDonXuyenDem(ds)) kq += " (+1 ngày)";
    return kq;
}

static std::string congMotNgay(const std::string& ngayStr)
{
    try
    {
        return (Ngay::tuChuoi(ngayStr.c_str()) + 1).sangChuoi(true).c_str();
    }
    catch (...)
    {
        return ngayStr;
    }
}

static std::string getDateOffsetStr(int dayOffset)
{
    time_t t = time(nullptr) + dayOffset * 86400;
    tm* now = localtime(&t);
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
    return buf;
}

static std::string custFormatHours(int durationMin)
{
    double hours = static_cast<double>(durationMin) / 60.0;
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", hours);
    std::string s = buf;
    while (!s.empty() && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s.empty() ? "0" : s;
}

static void syncCustTimeBoxes()
{
    bkStartTimeBox.text = formatPhut(bkStartMin);
    bkStartTimeBox.cursorPos = -1;
    bkStartTimeBox.selectAll = false;
    bkStartTimeBox.scrollX = 0.0f;
    bkHoursBox.text = custFormatHours(bkDurationMin);
    bkHoursBox.cursorPos = -1;
    bkHoursBox.selectAll = false;
    bkHoursBox.scrollX = 0.0f;
}

static std::string custTrimSpaces(const std::string& raw)
{
    size_t start = 0;
    while (start < raw.size() && (raw[start] == ' ' || raw[start] == '\t')) ++start;
    size_t end = raw.size();
    while (end > start && (raw[end - 1] == ' ' || raw[end - 1] == '\t')) --end;
    return raw.substr(start, end - start);
}

static bool custParseStartMin(const std::string& raw, int& outMin)
{
    std::string s = custTrimSpaces(raw);
    if (s.empty()) return false;

    auto isDigit = [](char c) { return c >= '0' && c <= '9'; };
    size_t colonPos = s.find(':');
    if (colonPos == std::string::npos)
    {
        if (s.size() > 2) return false;
        for (char c : s) if (!isDigit(c)) return false;
        int hh = std::stoi(s);
        if (hh < 0 || hh > 23) return false;
        outMin = hh * 60;
        return true;
    }

    if (s.find(':', colonPos + 1) != std::string::npos) return false;
    std::string hStr = s.substr(0, colonPos);
    std::string mStr = s.substr(colonPos + 1);
    if (hStr.empty() || hStr.size() > 2 || mStr.empty() || mStr.size() > 2) return false;
    for (char c : hStr) if (!isDigit(c)) return false;
    for (char c : mStr) if (!isDigit(c)) return false;

    int hh = std::stoi(hStr);
    int mm = std::stoi(mStr);
    if (hh < 0 || hh > 23 || mm < 0 || mm > 59) return false;
    outMin = hh * 60 + mm;
    return true;
}

static bool custParseHoursToMin(const std::string& raw, int& outDurationMin)
{
    std::string s = custTrimSpaces(raw);
    if (s.empty()) return false;

    int dotCount = 0;
    int digitCount = 0;
    for (char& c : s)
    {
        if (c == ',') c = '.';
        if (c == '.')
        {
            if (++dotCount > 1) return false;
        }
        else if (c >= '0' && c <= '9')
        {
            ++digitCount;
        }
        else
        {
            return false;
        }
    }
    if (digitCount == 0) return false;

    try
    {
        double hours = std::stod(s);
        if (hours <= 0.0 || hours >= 24.0) return false;
        int mins = static_cast<int>(std::round(hours * 60.0));
        if (mins < 1 || mins >= 1440) return false;
        outDurationMin = mins;
        return true;
    }
    catch (...)
    {
        return false;
    }
}

static void resetBookingForm()
{
    bkDate = TextBox{};
    bkDate.text = getDateOffsetStr(0);
    bkStartTimeBox = TextBox{};
    bkStartTimeBox.maxLen = 8;
    bkHoursBox = TextBox{};
    bkHoursBox.maxLen = 8;
    bkSelectedSan = -1;
    bkStartMin = 18 * 60;
    bkDurationMin = 120;
    bkEarlyMorning = false;
    syncCustTimeBoxes();
    bkMsg = "";
    bkMsgSuccess = false;
    bkSvcQty = BangBam<int, int>{};
    bkShowServices = false;
    bkSvcScrollY = 0.0f;
    bkInit = true;
}

void DrawCustomerBookingForm(AppState& app)
{
    if (!bkInit) resetBookingForm();


    ClearBackground(UI::BG);
    DrawHeader(app, "Đặt sân bóng");
    if (BackButton(app)) { resetBookingForm(); return; }

    if (bkSelectedSan < 0 && !app.qlSan.getDanhSach().empty())
        bkSelectedSan = app.qlSan.getDanhSach().front()->getId();

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    const float totalW = 1232.0f; // 470 + 16 + 746
    float lx = (static_cast<float>(W) - totalW) / 2.0f;
    if (lx < 24.0f) lx = 24.0f;
    float ly = 110.0f, lw = 470.0f;
    float lh = (H > 720) ? static_cast<float>(H - 125) : 595.0f;
    UIHelper::Panel({lx, ly, lw, lh}, UI::SURFACE, 0.05f);

    float curY = ly + 16.0f;
    UIHelper::Label(lx + 20.0f, curY, "1. CHỌN SÂN BÓNG:", 15, UI::ACCENT);
    curY += 26.0f;

    float bx = lx + 20.0f;
    Color unselHover = {214, 240, 228, 255};
    int totalSvcCount = 0;
    double totalSvcPrice = 0.0;
    for (const DichVu& dv : app.qlDV.getDanhSach())
    {
        int* qp = bkSvcQty.tim(dv.getId());
        if (qp && *qp > 0)
        {
            totalSvcCount += *qp;
            totalSvcPrice += dv.getDonGia() * (*qp);
        }
    }
    int sanCol = 0;
    for (const auto& sanPtr : app.qlSan.getDanhSach())
    {
        const SanBong& sb = *sanPtr;
        if (!sb.getTrangThai()) continue;
        bool sel = (bkSelectedSan == sb.getId());
        Color bg = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fg = sel ? UI::TEXT_DARK : UI::TEXT;
        std::string lbl = sb.getTenSan() + " (" + sb.getLoaiSan() + ")";
        if (UIHelper::Button({bx, curY, 211.0f, 36.0f}, lbl.c_str(), bg, hov, fg, 12))
        {
            bkSelectedSan = sb.getId();
            bkMsg = "";
        }
        bx += 219.0f;
        if (++sanCol == 2) { sanCol = 0; bx = lx + 20.0f; curY += 42.0f; }
    }
    if (sanCol > 0) curY += 42.0f;
    curY += 10.0f;

    UIHelper::Label(lx + 20.0f, curY, "2. CHỌN NGÀY ĐÁ:", 15, UI::ACCENT);
    curY += 26.0f;

    std::string t0 = getDateOffsetStr(0);
    std::string t1 = getDateOffsetStr(1);
    std::string t2 = getDateOffsetStr(2);

    float dbx = lx + 20.0f;
    auto quickDateBtn = [&](const char* label, const std::string& dVal, float btnW) {
        bool sel = (bkDate.text == dVal);
        Color bg = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fg = sel ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button({dbx, curY, btnW, 32.0f}, label, bg, hov, fg, 12))
        {
            bkDate.text = dVal;
            bkMsg = "";
        }
        dbx += btnW + 8.0f;
    };

    quickDateBtn("Hôm nay", t0, 138.0f);
    quickDateBtn("Ngày mai", t1, 138.0f);
    quickDateBtn("Hôm sau", t2, 138.0f);
    curY += 40.0f;

    std::string prevStartText = bkStartTimeBox.text;
    std::string prevHoursText = bkHoursBox.text;

    UIHelper::Label(lx + 20.0f, curY, "Ngày (YYYY-MM-DD):", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 20.0f, curY + 21.0f, 178.0f, 36.0f}, bkDate, "YYYY-MM-DD");

    UIHelper::Label(lx + 206.0f, curY, "Giờ bắt đầu:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 206.0f, curY + 21.0f, 124.0f, 36.0f}, bkStartTimeBox, "18:00");

    UIHelper::Label(lx + 338.0f, curY, "Số tiếng:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 338.0f, curY + 21.0f, 112.0f, 36.0f}, bkHoursBox, "2");

    curY += 66.0f;

    if (bkStartTimeBox.text != prevStartText)
    {
        bkMsg = "";
        int parsedStart = 0;
        if (custParseStartMin(bkStartTimeBox.text, parsedStart))
        {
            if (parsedStart < 6 * 60) bkEarlyMorning = true;
            bkStartMin = parsedStart;
        }
    }
    if (bkHoursBox.text != prevHoursText)
    {
        bkMsg = "";
        int parsedDur = 0;
        if (custParseHoursToMin(bkHoursBox.text, parsedDur))
        {
            bkDurationMin = parsedDur;
        }
    }

    UIHelper::Divider(lx + 16.0f, curY, lw - 32.0f);
    curY += 12.0f;

    UIHelper::Label(lx + 20.0f, curY, "3. THỜI GIAN ĐÃ CHỌN:", 15, UI::ACCENT);
    std::string svcBtnLbl = bkShowServices
        ? "Chọn giờ"
        : (totalSvcCount > 0 ? ("Dịch vụ (" + std::to_string(totalSvcCount) + ")") : "+ Dịch vụ");
    bool svcActive = bkShowServices || (totalSvcCount > 0);
    if (UIHelper::Button({lx + lw - 148.0f, curY - 3.0f, 128.0f, 26.0f}, svcBtnLbl.c_str(),
                         svcActive ? UI::ACCENT : UI::PANEL,
                         svcActive ? UI::ACCENT_HOVER : unselHover,
                         svcActive ? UI::TEXT_DARK : UI::TEXT, 11))
    {
        bkShowServices = !bkShowServices;
    }
    curY += 24.0f;

    int parsedStartCheck = 0;
    int parsedDurCheck = 0;
    bool startValid = custParseStartMin(bkStartTimeBox.text, parsedStartCheck);
    bool hoursValid = custParseHoursToMin(bkHoursBox.text, parsedDurCheck);
    bool timeValid  = startValid && hoursValid;

    bool dateValid = BoDatSan::ngayHopLe(bkDate.text);
    std::string actualDate = (dateValid && bkStartMin >= 1440) ? congMotNgay(bkDate.text) : bkDate.text;
    int actualStartMin = (bkStartMin >= 1440) ? (bkStartMin - 1440) : bkStartMin;
    int actualEndMin   = actualStartMin + bkDurationMin;

    std::string sStart = formatPhut(actualStartMin);
    std::string sEnd   = formatPhut(actualEndMin);
    bool isXuyenDem    = (actualEndMin > 1440);

    std::string timeStr = timeValid
        ? (sStart + "  đến  " + sEnd
           + (isXuyenDem ? " (+1 ngày)" : "")
           + "  (" + custFormatHours(bkDurationMin) + " giờ)")
        : "---";
    if (timeValid && bkStartMin >= 1440 && dateValid)
        timeStr = "[" + actualDate + "] " + timeStr;
    UIHelper::Label(lx + 20.0f, curY, timeStr.c_str(), 15, UI::TEXT);
    curY += 28.0f;

    double price = timeValid ? app.qlDS.tinhTienTheoGioChoKhach(bkSelectedSan, app.session.getMaKhachHang(), sStart, sEnd) : -1.0;
    bool avail   = dateValid && timeValid && app.qlDS.kiemTraSanTrong(bkSelectedSan, actualDate, sStart, sEnd);

    if (totalSvcPrice > 0.0)
    {
        std::string tienStr = "Tạm tính: " + (price >= 0 ? UIHelper::FormatVND(price + totalSvcPrice) : "---")
                            + " (DV: " + UIHelper::FormatVND(totalSvcPrice) + ")";
        UIHelper::Label(lx + 20.0f, curY, tienStr.c_str(), 13, UI::WARNING);
    }
    else
    {
        std::string tienStr = "Tiền sân tạm tính: " + (price >= 0 ? UIHelper::FormatVND(price) : "---");
        UIHelper::Label(lx + 20.0f, curY, tienStr.c_str(), 15, UI::WARNING);
    }
    curY += 26.0f;

    if (!dateValid)
    {
        UIHelper::Label(lx + 20.0f, curY, "Vui lòng nhập ngày hợp lệ!", 13, UI::DANGER);
    }
    else if (!startValid)
    {
        UIHelper::Label(lx + 20.0f, curY, "Giờ bắt đầu không hợp lệ (VD: 18:00)!", 13, UI::DANGER);
    }
    else if (!hoursValid)
    {
        UIHelper::Label(lx + 20.0f, curY, "Số tiếng không hợp lệ (> 0 và < 24)!", 13, UI::DANGER);
    }
    else if (avail)
    {
        UIHelper::Label(lx + 20.0f, curY, "Khung giờ này còn trống - Sẵn sàng đặt", 13, UI::ACCENT);
    }
    else
    {
        UIHelper::Label(lx + 20.0f, curY, "Bị trùng lịch với đơn đặt trước!", 13, UI::DANGER);
    }
    curY += 34.0f;

    if (!bkMsg.empty())
    {
        UIHelper::Message({lx + 20.0f, curY, lw - 40.0f, 32.0f}, bkMsg.c_str(),
                          bkMsgSuccess ? UI::ACCENT_DARK : UI::DANGER, 13);
        curY += 40.0f;
    }

    if (bkMsgSuccess)
    {
        if (UIHelper::Button({lx + 20.0f, curY, 205.0f, 42.0f}, "XEM LỊCH ĐẶT SÂN", UI::ACCENT_DARK, UI::ACCENT, UI::TEXT, 13))
        {
            resetBookingForm();
            app.goTo(Screen::CUSTOMER_MY_BOOKINGS);
            return;
        }
        if (UIHelper::SecondaryButton({lx + 235.0f, curY, 205.0f, 42.0f}, "ĐẶT ĐƠN KHÁC", 13))
        {
            bkMsg = "";
            bkMsgSuccess = false;
        }
    }
    else
    {
        bool canBook = avail && dateValid && timeValid && price > 0;
        if (UIHelper::Button({lx + 20.0f, curY, 215.0f, 44.0f}, "XÁC NHẬN ĐẶT SÂN",
                             canBook ? UI::ACCENT : UI::PANEL, UI::ACCENT_HOVER,
                             canBook ? UI::TEXT_DARK : UI::TEXT_MUTED, 13))
        {
            if (!dateValid) { bkMsg = "Ngày không hợp lệ."; bkMsgSuccess = false; }
            else if (!startValid) { bkMsg = "Giờ bắt đầu không hợp lệ (VD: 18:00)."; bkMsgSuccess = false; }
            else if (!hoursValid) { bkMsg = "Số tiếng không hợp lệ (> 0 và < 24)."; bkMsgSuccess = false; }
            else if (!avail) { bkMsg = "Khung giờ này đã bị trùng lịch, vui lòng chọn giờ khác!"; bkMsgSuccess = false; }
            else if (canBook)
            {
                int newId = app.qlDS.taoDatSan(bkSelectedSan, app.session.getMaKhachHang(),
                                               actualDate, sStart, sEnd);
                if (newId > 0)
                {
                    int hdId = -1;
                    if (totalSvcCount > 0)
                    {
                        hdId = app.qlHD.taoHoaDonChoDatSan(newId);
                        if (hdId > 0)
                        {
                            for (const DichVu& dv : app.qlDV.getDanhSach())
                            {
                                int* qp = bkSvcQty.tim(dv.getId());
                                if (qp && *qp > 0)
                                    app.qlHD.themDichVuVaoHoaDon(hdId, dv.getId(), *qp);
                            }
                        }
                        bkSvcQty = BangBam<int, int>{};
                        bkShowServices = false;
                        bkSvcScrollY = 0.0f;
                    }
                    app.saveAll();
                    bkMsg = "Đặt sân thành công! Mã đơn: #" + std::to_string(newId)
                          + (hdId > 0 ? (" (HĐ #" + std::to_string(hdId) + ")") : "");
                    bkMsgSuccess = true;
                }
                else
                {
                    bkMsg = "Đặt sân thất bại: trùng lịch hoặc dữ liệu sai.";
                    bkMsgSuccess = false;
                }
            }
        }
        if (UIHelper::SecondaryButton({lx + 245.0f, curY, 195.0f, 44.0f}, "< QUAY LẠI", 13))
        {
            resetBookingForm();
            app.goBack();
            return;
        }
    }

    float rx = lx + lw + 16.0f, ry = ly, rw = 746.0f, rh = lh;
    UIHelper::Panel({rx, ry, rw, rh}, UI::SURFACE, 0.05f);

    if (bkShowServices)
    {
        UIHelper::Label(rx + 20.0f, ry + 14.0f, "CHỌN DỊCH VỤ ĐI KÈM:", 15, UI::ACCENT);
        if (UIHelper::SecondaryButton({rx + rw - 200.0f, ry + 10.0f, 180.0f, 28.0f}, "< Quay lại chọn giờ", 11))
        {
            bkShowServices = false;
        }

        std::string sumStr = (totalSvcCount > 0)
            ? ("Đã chọn: " + std::to_string(totalSvcCount) + " món  |  Tiền dịch vụ: " + UIHelper::FormatVND(totalSvcPrice))
            : "Tùy chọn: thêm nước uống, bóng, áo thi đấu đi kèm lượt đặt.";
        UIHelper::Label(rx + 20.0f, ry + 46.0f, sumStr.c_str(), 12,
                        (totalSvcCount > 0) ? UI::ACCENT_DARK : UI::TEXT_MUTED);
        if (totalSvcCount > 0)
        {
            if (UIHelper::DangerButton({rx + rw - 110.0f, ry + 42.0f, 90.0f, 26.0f}, "Xóa hết", 11))
            {
                bkSvcQty = BangBam<int, int>{};
            }
        }

        UIHelper::Divider(rx + 16.0f, ry + 74.0f, rw - 32.0f);

        float listX = rx + 16.0f;
        float listY = ry + 82.0f;
        float listW = rw - 32.0f;
        float listH = rh - 140.0f;
        float colW = (rw - 44.0f) / 2.0f;
        float cardH = 68.0f;
        float rowStep = 76.0f;

        const auto& dvList = app.qlDV.getDanhSach();
        int rows = (dvList.size() + 1) / 2;
        float maxScroll = static_cast<float>(rows) * rowStep - listH;
        if (maxScroll < 0.0f) maxScroll = 0.0f;
        bkSvcScrollY -= GetMouseWheelMove() * 22.0f;
        if (bkSvcScrollY < 0.0f) bkSvcScrollY = 0.0f;
        if (bkSvcScrollY > maxScroll) bkSvcScrollY = maxScroll;

        UIHelper::BeginClip({listX, listY, listW, listH});
        for (int i = 0; i < dvList.size(); ++i)
        {
            const DichVu& dv = dvList[i];
            int col = i % 2;
            int row = i / 2;
            float cx = listX + col * (colW + 12.0f);
            float cy = listY + row * rowStep - bkSvcScrollY;

            int* qp = bkSvcQty.tim(dv.getId());
            int qty = qp ? *qp : 0;

            UIHelper::Card({cx, cy, colW, cardH}, UI::SURFACE, 0.12f, (qty > 0) ? UI::ACCENT : UI::BORDER);

            float stepperW = 98.0f;
            UIHelper::BeginClip({cx + 4.0f, cy + 4.0f, colW - stepperW - 14.0f, cardH - 8.0f});
            UIHelper::Label(cx + 12.0f, cy + 12.0f, dv.getTenDichVu().c_str(), 13, UI::TEXT);
            UIHelper::Label(cx + 12.0f, cy + 36.0f, UIHelper::FormatVND(dv.getDonGia()).c_str(), 12, UI::TEXT_MUTED);
            UIHelper::EndClip();

            float stX = cx + colW - stepperW - 8.0f;
            float stY = cy + (cardH - 30.0f) * 0.5f;
            if (UIHelper::SecondaryButton({stX, stY, 30.0f, 30.0f}, "-", 14))
            {
                if (qty > 0) bkSvcQty[dv.getId()] = qty - 1;
            }
            std::string qStr = std::to_string(qty);
            float qw = UIHelper::MeasureText(qStr.c_str(), 13);
            UIHelper::Label(stX + 30.0f + (34.0f - qw) * 0.5f, stY + 6.0f, qStr.c_str(), 13,
                            (qty > 0) ? UI::ACCENT_DARK : UI::TEXT_MUTED);
            if (UIHelper::Button({stX + 64.0f, stY, 30.0f, 30.0f}, "+", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 14))
            {
                if (qty < 99) bkSvcQty[dv.getId()] = qty + 1;
            }
        }
        UIHelper::EndClip();

        if (dvList.empty())
        {
            UIHelper::Label(rx + 24.0f, listY + 24.0f, "Chưa có dịch vụ nào.", 14, UI::TEXT_MUTED);
        }

        if (UIHelper::Button({rx + rw - 240.0f, ry + rh - 48.0f, 220.0f, 36.0f}, "XONG - QUAY LẠI CHỌN GIỜ",
                             UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 12))
        {
            bkShowServices = false;
        }
        return;
    }

    UIHelper::Label(rx + 20.0f, ry + 14.0f, "CHỌN KHUNG GIỜ (30 PHÚT / Ô):", 15, UI::ACCENT);

    const char* modeLbl = bkEarlyMorning ? "Khung: 00:00 - 24:00 (Đổi)" : "Khung: 06:00 - 06:00 +1 (Đổi)";
    if (UIHelper::SecondaryButton({rx + 496.0f, ry + 10.0f, 230.0f, 28.0f}, modeLbl, 11))
    {
        bkEarlyMorning = !bkEarlyMorning;
        bkStartMin = bkEarlyMorning ? 0 : (18 * 60);
        syncCustTimeBoxes();
        bkMsg = "";
    }

    UIHelper::Label(rx + 20.0f, ry + 46.0f, "Thời lượng:", 13, UI::TEXT_MUTED);
    int durations[] = {30, 60, 90, 120, 150, 180};
    const char* durLabels[] = {"30 phút", "60p (1h)", "90p (1.5h)", "120p (2h)", "150p (2.5h)", "180p (3h)"};
    float dx = rx + 116.0f;
    for (int i = 0; i < 6; ++i)
    {
        bool sel = (bkDurationMin == durations[i]);
        Color bg = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fg = sel ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button({dx, ry + 42.0f, 95.0f, 28.0f}, durLabels[i], bg, hov, fg, 11))
        {
            bkDurationMin = durations[i];
            syncCustTimeBoxes();
            bkMsg = "";
        }
        dx += 101.0f;
    }

    float legY = ry + 76.0f;
    float legX = rx + 20.0f;
    auto drawLegend = [&](Color fill, Color border, const char* lbl, Color textCol) {
        Rectangle sw{legX, legY + 3.0f, 12.0f, 12.0f};
        DrawRectangleRounded(sw, 0.25f, 4, fill);
        DrawRectangleRoundedLines(sw, 0.25f, 4, border);
        UIHelper::Label(legX + 16.0f, legY, lbl, 11, textCol);
        legX += 16.0f + UIHelper::MeasureText(lbl, 11) + 16.0f;
    };
    drawLegend(UI::ACCENT, UI::ACCENT_DARK, "Đang chọn", UI::TEXT);
    drawLegend(UI::PANEL, UI::BORDER, "Còn trống (Bấm chọn)", UI::TEXT_MUTED);
    drawLegend({254, 202, 202, 255}, {252, 165, 165, 255}, "Đã đặt (Trùng lịch)", UI::DANGER);

    const char* nightNote = "* = Rạng sáng hôm sau (+1)";
    float noteW = UIHelper::MeasureText(nightNote, 11);
    float noteX = (legX + noteW <= rx + rw - 20.0f) ? legX : (rx + rw - 20.0f - noteW);
    UIHelper::Label(noteX, legY, nightNote, 11, UI::WARNING);

    UIHelper::Divider(rx + 16.0f, legY + 24.0f, rw - 32.0f);

    float gy = legY + 32.0f;
    int baseMin = bkEarlyMorning ? 0 : (6 * 60);
    std::string nextDateStr = dateValid ? congMotNgay(bkDate.text) : "";

    for (int i = 0; i < 48; ++i)
    {
        int p = baseMin + i * 30;
        int col = i / 12;
        int row = i % 12;

        float slotX = rx + 20.0f + col * 178.0f;
        float slotY = gy + row * 38.0f;

        bool nextDaySlot = (p >= 1440);
        const std::string& checkDate = nextDaySlot ? nextDateStr : bkDate.text;

        std::string slotStart = formatPhut(p);
        std::string slotEnd   = formatPhut(p + 30);

        bool daDat = false;
        if (bkSelectedSan > 0 && dateValid)
        {
            daDat = !app.qlDS.kiemTraSanTrong(bkSelectedSan, checkDate, slotStart, slotEnd);
        }

        bool dangChon = timeValid && (p < bkStartMin + bkDurationMin) && ((p + 30) > bkStartMin);
        std::string suffix = nextDaySlot ? "*" : "";

        if (daDat)
        {
            std::string lbl = slotStart + suffix + " (Đã đặt)";
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 {254, 226, 226, 255}, {252, 165, 165, 255}, UI::DANGER, 11))
            {
                bkMsg = "Khung giờ " + slotStart + " - " + slotEnd + (nextDaySlot ? " (+1 ngày)" : "") + " đã có người đặt trước!";
                bkMsgSuccess = false;
            }
        }
        else if (dangChon)
        {
            std::string lbl = slotStart + suffix + " - " + slotEnd + suffix;
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 11))
            {
                bkStartMin = p;
                syncCustTimeBoxes();
                bkMsg = "";
            }
        }
        else
        {
            std::string lbl = slotStart + suffix + " - " + slotEnd + suffix;
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 UI::PANEL, unselHover, UI::TEXT, 11))
            {
                if (p > bkStartMin && p <= bkStartMin + 300)
                {
                    bkDurationMin = (p + 30) - bkStartMin;
                }
                else
                {
                    bkStartMin = p;
                }
                syncCustTimeBoxes();
                bkMsg = "";
            }
        }
    }
}

void DrawCustomerBookingConfirm(AppState& app)
{
    const int W = UIHelper::GetUIWidth();

    ClearBackground(UI::BG);
    DrawHeader(app, "Xác nhận đặt sân");
    if (BackButton(app)) return;

    float cardW = 500, cardH = 380;
    float cx = (W - cardW) / 2.0f, cy = 110;
    UIHelper::Panel({cx, cy, cardW, cardH}, UI::SURFACE, 0.05f);

    const SanBong* sb = app.qlSan.timTheoId(bkSelectedSan);
    bool dateValid = BoDatSan::ngayHopLe(bkDate.text);
    std::string actualDate = (dateValid && bkStartMin >= 1440) ? congMotNgay(bkDate.text) : bkDate.text;
    int actualStartMin = (bkStartMin >= 1440) ? (bkStartMin - 1440) : bkStartMin;
    int actualEndMin   = actualStartMin + bkDurationMin;

    std::string sStart = formatPhut(actualStartMin);
    std::string sEnd   = formatPhut(actualEndMin);
    bool isXuyenDem    = (actualEndMin > 1440);
    double price = app.qlDS.tinhTienTheoGioChoKhach(bkSelectedSan, app.session.getMaKhachHang(), sStart, sEnd);
    bool avail   = dateValid && app.qlDS.kiemTraSanTrong(bkSelectedSan, actualDate, sStart, sEnd);

    UIHelper::Label(cx + 24, cy + 20, "Thông tin đặt sân", 18, UI::TEXT);
    UIHelper::Divider(cx + 16, cy + 50, cardW - 32);

    float fy = cy + 66;
    float lx = cx + 24, vx = cx + 180;

    auto row = [&](const char* lbl, const std::string& val) {
        UIHelper::Label(lx, fy, lbl, 14, UI::TEXT_MUTED);
        UIHelper::Label(vx, fy, val.c_str(), 14, UI::TEXT);
        fy += 28;
    };

    row("Sân bóng:", sb ? sb->getTenSan() : "?");
    row("Ngày đá:", actualDate);
    row("Giờ bắt đầu:", sStart);
    row("Giờ kết thúc:", sEnd + (isXuyenDem ? " (+1 ngày)" : ""));
    row("Tiền sân:", UIHelper::FormatVND(price));

    UIHelper::Divider(cx + 16, fy, cardW - 32);
    fy += 16;

    if (avail)
        UIHelper::Label(lx, fy, "Sân còn trống trong khung giờ này", 14, UI::ACCENT);
    else
        UIHelper::Label(lx, fy, "Khung giờ này đã bị trùng lịch!", 14, UI::DANGER);
    fy += 40;

    bool canConfirm = avail && price > 0;
    if (UIHelper::Button({cx + 24, fy, 210, 44}, "XÁC NHẬN ĐẶT",
                         canConfirm ? UI::ACCENT : UI::PANEL, UI::ACCENT_HOVER,
                         canConfirm ? UI::TEXT_DARK : UI::TEXT_MUTED, 13))
    {
        if (canConfirm)
        {
            int newId = app.qlDS.taoDatSan(bkSelectedSan, app.session.getMaKhachHang(),
                                           actualDate, sStart, sEnd);
            if (newId > 0)
            {
                app.saveAll();
                resetBookingForm();
                app.goTo(Screen::CUSTOMER_MY_BOOKINGS);
                return;
            }
        }
    }
    if (UIHelper::SecondaryButton({cx + 250, fy, 190, 44}, "QUAY LẠI", 13))
    {
        app.goBack();
    }
}

static float bookScrollY = 0;
static std::string bookMsg;
static int cancelConfirmId = -1;

void DrawCustomerMyBookings(AppState& app)
{
    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);
    DrawHeader(app, "Lịch đặt sân của tôi");
    BackButton(app);

    int khId = app.session.getMaKhachHang();
    auto myBookings = app.qlDS.layDatSanTheoKhachHang(khId);
    ThuatToan::sapXep(myBookings, [](const DatSan* a, const DatSan* b) {
        return b->getId() < a->getId();
    });

    UIHelper::Label(20, 112, "Chỉ hiển thị lịch đặt sân của bạn.", 14, UI::TEXT_MUTED);

    if (!bookMsg.empty())
    {
        Color mc = (bookMsg.find("thanh cong") != std::string::npos || bookMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({20, 136, (float)(W - 40), 32}, bookMsg.c_str(), mc, 13);
    }

    float listY = !bookMsg.empty() ? 178.0f : 140.0f;
    float listH = (float)(H - listY - 20);
    float cardH = 115;

    float bookMaxScroll = static_cast<float>(myBookings.size()) * (cardH + 2.0f) - listH;
    if (bookMaxScroll < 0.0f) bookMaxScroll = 0.0f;
    bookScrollY -= GetMouseWheelMove() * 22;
    if (bookScrollY < 0.0f) bookScrollY = 0.0f;
    if (bookScrollY > bookMaxScroll) bookScrollY = bookMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W - 40), listH});

    float y = listY - bookScrollY;
    for (const DatSan* ds : myBookings)
    {
        if (!ds) continue;
        const SanBong* sb = app.qlSan.timTheoId(ds->getMaSan());

        UIHelper::Panel({20, y, (float)(W - 40), cardH - 4}, UI::SURFACE, 0.05f);

        std::string idStr = "Mã đặt sân: #" + std::to_string(ds->getId());
        UIHelper::Label(36, y + 10, idStr.c_str(), 15, UI::ACCENT);
        std::string sanStr = "Sân: " + (sb ? sb->getTenSan() : "?");
        UIHelper::Label(36, y + 32, sanStr.c_str(), 14, UI::TEXT);
        std::string timeStr = dinhDangThoiGianDatSan(*ds);
        UIHelper::Label(36, y + 52, timeStr.c_str(), 13, UI::TEXT_MUTED);
        std::string priceStr = "Tiền sân: " + UIHelper::FormatVND(ds->getTongTien());
        UIHelper::Label(36, y + 70, priceStr.c_str(), 13, UI::TEXT);

        UIHelper::StatusBadge((float)(W - 180), y + 12, ds->getTrangThai().c_str(), 13);

        if (ds->getTrangThai() == "BOOKED")
        {
            if (cancelConfirmId == ds->getId())
            {
                UIHelper::Label((float)(W - 340), y + 56, "Xác nhận hủy?", 13, UI::WARNING);
                if (UIHelper::DangerButton({(float)(W - 270), y + 52, 80, 32}, "CÓ", 13))
                {
                    bookMsg = "";

                    if (app.session.canAccessDatSan(*ds))
                    {
                        bool ok = app.qlDS.huyDatSan(ds->getId());
                        if (ok) { app.saveAll(); bookMsg = "Hủy đặt sân thành công."; }
                        else    { bookMsg = "Hủy đặt sân thất bại."; }
                    }
                    else
                    {
                        bookMsg = "Không có quyền hủy đặt sân này.";
                    }
                    cancelConfirmId = -1;
                }
                if (UIHelper::SecondaryButton({(float)(W - 182), y + 52, 80, 32}, "KHÔNG", 13))
                    cancelConfirmId = -1;
            }
            else
            {
                if (UIHelper::DangerButton({(float)(W - 130), y + 52, 100, 32}, "HỦY ĐẶT", 13))
                    cancelConfirmId = ds->getId();
            }
        }

        y += cardH + 2;
    }

    UIHelper::EndClip();

    if (myBookings.empty())
        UIHelper::Label(30, (float)(H / 2), "Bạn chưa có lịch đặt sân nào.", 16, UI::TEXT_MUTED);
}

static float invScrollY = 0;

void DrawCustomerMyInvoices(AppState& app)
{
    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);
    DrawHeader(app, "Hóa đơn của tôi");
    BackButton(app);

    UIHelper::Label(20, 112, "Chỉ hiển thị hóa đơn của bạn.", 14, UI::TEXT_MUTED);

    int khId = app.session.getMaKhachHang();

    DanhSach<const HoaDon*> myInvoices;
    for (const HoaDon& hd : app.qlHD.getDanhSach())
    {
        const DatSan* ds = app.qlDS.timTheoId(hd.getMaDatSan());
        if (ds && ds->getMaKhachHang() == khId)
            myInvoices.them(&hd);
    }
    ThuatToan::sapXep(myInvoices, [](const HoaDon* a, const HoaDon* b) {
        return b->getId() < a->getId();
    });

    float listY = 138;
    float listH = (float)(H - listY - 20);
    float cardH = 100;

    float invMaxScroll = static_cast<float>(myInvoices.size()) * (cardH + 2.0f) - listH;
    if (invMaxScroll < 0.0f) invMaxScroll = 0.0f;
    invScrollY -= GetMouseWheelMove() * 20;
    if (invScrollY < 0.0f) invScrollY = 0.0f;
    if (invScrollY > invMaxScroll) invScrollY = invMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W - 40), listH});

    float y = listY - invScrollY;
    for (const HoaDon* hd : myInvoices)
    {
        const DatSan* ds = app.qlDS.timTheoId(hd->getMaDatSan());
        UIHelper::Panel({20, y, (float)(W - 40), cardH - 4}, UI::SURFACE, 0.05f);

        std::string title = "Hóa đơn #" + std::to_string(hd->getId())
                          + "  (Đặt sân #" + std::to_string(hd->getMaDatSan()) + ")";
        UIHelper::Label(36, y + 10, title.c_str(), 15, UI::ACCENT);

        std::string sf = "Tiền sân: " + UIHelper::FormatVND(hd->getTienSan())
                       + "   Dịch vụ: " + UIHelper::FormatVND(hd->getTienDichVu())
                       + "   Tổng: " + UIHelper::FormatVND(hd->getTongTien());
        UIHelper::Label(36, y + 34, sf.c_str(), 13, UI::TEXT);

        if (ds)
        {
            std::string dsInfo = dinhDangThoiGianDatSan(*ds);
            UIHelper::Label(36, y + 56, dsInfo.c_str(), 12, UI::TEXT_MUTED);
        }

        UIHelper::StatusBadge((float)(W - 180), y + 10, hd->getTrangThai().c_str(), 13);

        if (UIHelper::SecondaryButton({(float)(W - 150), y + 56, 120, 28}, "XEM CHI TIẾT", 12))
        {
            app.selectedHoaDonId = hd->getId();
            app.goTo(Screen::CUSTOMER_INVOICE_DETAIL);
        }

        y += cardH + 2;
    }

    UIHelper::EndClip();

    if (myInvoices.empty())
        UIHelper::Label(30, (float)(H / 2), "Bạn chưa có hóa đơn nào.", 16, UI::TEXT_MUTED);
}

void DrawCustomerInvoiceDetail(AppState& app)
{
    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);
    DrawHeader(app, "Chi tiết hóa đơn");
    BackButton(app);

    const HoaDon* hd = app.qlHD.timTheoId(app.selectedHoaDonId);
    if (!hd)
    {
        UIHelper::Label(30, 100, "Không tìm thấy hóa đơn.", 16, UI::DANGER);
        return;
    }

    const DatSan* ds = app.qlDS.timTheoId(hd->getMaDatSan());
    if (!ds || ds->getMaKhachHang() != app.session.getMaKhachHang())
    {
        UIHelper::Label(30, 100, "Không có quyền xem hóa đơn này.", 16, UI::DANGER);
        return;
    }

    float cx = 40, cy = 108;
    float cardW = W - 80;
    UIHelper::Panel({cx, cy, cardW, (float)(H - cy - 20)}, UI::SURFACE, 0.04f);

    float lx = cx + 24, vx = cx + 240;
    float fy = cy + 18;

    auto rowI = [&](const char* l, const std::string& v, Color vc = UI::TEXT){
        UIHelper::Label(lx, fy, l, 14, UI::TEXT_MUTED);
        UIHelper::Label(vx, fy, v.c_str(), 14, vc);
        fy += 26;
    };

    const SanBong* sb = app.qlSan.timTheoId(ds->getMaSan());

    rowI("Mã hóa đơn:", "#" + std::to_string(hd->getId()));
    rowI("Mã đặt sân:", "#" + std::to_string(hd->getMaDatSan()));
    rowI("Sân:", sb ? sb->getTenSan() : "?");
    rowI("Ngày:", dinhDangThoiGianDatSan(*ds));
    UIHelper::Divider(lx, fy, cardW - 48); fy += 14;
    rowI("Tiền sân:", UIHelper::FormatVND(hd->getTienSan()), UI::TEXT);

    const auto& lines = hd->getChiTietDichVu();
    if (!lines.empty())
    {
        UIHelper::Label(lx, fy, "Dịch vụ:", 14, UI::TEXT_MUTED); fy += 22;
        for (const ChiTietDichVu& ct : lines)
        {
            const DichVu* dv = app.qlDV.timTheoId(ct.getMaDichVu());
            std::string dvName = dv ? dv->getTenDichVu() : "?";
            double subtotal = dv ? dv->getDonGia() * ct.getSoLuong() : 0;
            std::string line = "  " + dvName
                             + "  x" + std::to_string(ct.getSoLuong())
                             + "  = " + UIHelper::FormatVND(subtotal);
            UIHelper::Label(lx + 16, fy, line.c_str(), 13, UI::TEXT);
            fy += 22;
        }
    }

    UIHelper::Divider(lx, fy, cardW - 48); fy += 12;
    rowI("Tiền dịch vụ:", UIHelper::FormatVND(hd->getTienDichVu()));

    UIHelper::Label(lx, fy, "TỔNG CỘNG:", 15, UI::TEXT_MUTED);
    UIHelper::Label(vx, fy, UIHelper::FormatVND(hd->getTongTien()).c_str(), 16, UI::ACCENT);
    fy += 30;

    UIHelper::Divider(lx, fy, cardW - 48); fy += 12;
    rowI("Trạng thái thanh toán:", hd->getTrangThai(),
         hd->getTrangThai() == "PAID" ? UI::ACCENT : UI::WARNING);

    if (!hd->getNgayThanhToan().empty())
        rowI("Ngày thanh toán:", hd->getNgayThanhToan());

    fy += 16;
    static std::string custHdMsg = "";
    static int custHdLoadedId = -2;
    if (app.selectedHoaDonId != custHdLoadedId)
    {
        custHdMsg = "";
        custHdLoadedId = app.selectedHoaDonId;
    }
    if (UIHelper::Button({lx, fy, cardW - 48, 38}, "XUẤT HÓA ĐƠN RA FILE (.TXT)", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 13))
    {
        Chuoi path = Chuoi("export/hoadon_") + Chuoi::tuSo(hd->getId()) + ".txt";
        if (app.qlHD.xuatHoaDonRaFile(hd->getId(), path))
            custHdMsg = "Đã xuất file: " + std::string(path.c_str());
        else
            custHdMsg = "Xuất file thất bại!";
    }
    if (!custHdMsg.empty())
    {
        fy += 44;
        UIHelper::Label(lx, fy, custHdMsg.c_str(), 13, UI::ACCENT);
    }
}

static TextBox profName, profPhone, profEmail;
static std::string profMsg;
static bool profInit = false;
static int profLoadedKhId = -2;

static void initProfile(AppState& app)
{
    int curKhId = app.session.getMaKhachHang();
    if (profInit && profLoadedKhId == curKhId) return;
    profName = profPhone = profEmail = TextBox{};
    const KhachHang* kh = app.qlKH.timTheoId(curKhId);
    if (kh)
    {
        profName.text  = kh->getHoTen();
        profPhone.text = kh->getSoDienThoai();
        profEmail.text = kh->getEmail();
    }
    profMsg        = "";
    profInit       = true;
    profLoadedKhId = curKhId;
}

void DrawCustomerProfile(AppState& app)
{
    initProfile(app);

    const int W = UIHelper::GetUIWidth();

    ClearBackground(UI::BG);
    DrawHeader(app, "Hồ sơ cá nhân");
    BackButton(app);

    float cardW = 480, cardH = 485;
    float cx = (W - cardW) / 2.0f, cy = 90;
    UIHelper::Panel({cx, cy, cardW, cardH}, UI::SURFACE, 0.05f);

    UIHelper::Label(cx + 24, cy + 16, "Thông tin cá nhân", 18, UI::TEXT);
    UIHelper::Divider(cx + 16, cy + 44, cardW - 32);

    const TaiKhoan* tk = app.qlTK.timTheoId(app.session.getAccountId());
    const KhachHang* khInfo = app.qlKH.timTheoId(app.session.getMaKhachHang());
    auto readRow = [&](float& fy, const char* lbl, const std::string& val){
        UIHelper::Label(cx + 24, fy, lbl, 13, UI::TEXT_MUTED);
        UIHelper::Label(cx + 180, fy, val.c_str(), 14, UI::TEXT);
        fy += 24;
    };

    float fy = cy + 50;
    if (tk)
    {
        readRow(fy, "Tên đăng nhập:", tk->getUsername());
        readRow(fy, "Vai trò:", tk->getRole());
    }
    if (khInfo)
    {
        std::string hangStr = std::string(khInfo->getTenHang().c_str()) + " (Giảm " +
                              std::to_string(static_cast<int>(khInfo->getTyLeGiamGia() * 100)) + "%)";
        readRow(fy, "Hạng thành viên:", hangStr);
        readRow(fy, "Điểm tích lũy:", std::to_string(khInfo->getDiemTichLuy()) + " điểm");
    }
    UIHelper::Divider(cx + 16, fy, cardW - 32); fy += 10;

    UIHelper::Label(cx + 24, fy, "Họ tên:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, profName, "Họ tên...");
    fy += 68;

    UIHelper::Label(cx + 24, fy, "Số điện thoại:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, profPhone, "09xxxxxxxx...");
    fy += 68;

    UIHelper::Label(cx + 24, fy, "Email:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, profEmail, "email@...");
    fy += 64;

    if (!profMsg.empty())
    {
        Color mc = profMsg.find("thanh cong") != std::string::npos || profMsg.find("thành công") != std::string::npos ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx + 24, fy, cardW - 48, 32}, profMsg.c_str(), mc, 13);
    }
    fy += 40;

    if (UIHelper::Button({cx + 24, fy, 200, 44}, "LƯU THAY ĐỔI"))
    {
        profMsg = "";
        auto trimStr = [](const std::string& raw) {
            size_t a = 0;
            while (a < raw.size() && (raw[a] == ' ' || raw[a] == '\t')) ++a;
            size_t b = raw.size();
            while (b > a && (raw[b - 1] == ' ' || raw[b - 1] == '\t')) --b;
            return raw.substr(a, b - a);
        };
        std::string name  = trimStr(profName.text);
        std::string phone = trimStr(profPhone.text);
        std::string email = trimStr(profEmail.text);

        if (name.empty())  { profMsg = "Họ tên không được để trống."; return; }
        if (!Validator::hoTenHopLe(name)) { profMsg = "Họ tên không hợp lệ (không chứa dấu phẩy)."; return; }
        if (phone.empty()) { profMsg = "Số điện thoại không được để trống."; return; }
        if (!Validator::soDienThoaiHopLe(phone)) { profMsg = "SĐT không hợp lệ (cần 9-15 chữ số)."; return; }
        if (email.empty()) { profMsg = "Email không được để trống."; return; }
        if (!Validator::emailHopLe(email)) { profMsg = "Email không hợp lệ (VD: ten@gmail.com)."; return; }

        int curKhId = app.session.getMaKhachHang();
        const KhachHang* dupSdt = app.qlKH.timTheoSoDienThoai(phone);
        if (dupSdt && dupSdt->getId() != curKhId)
        {
            profMsg = "Số điện thoại đã tồn tại.";
            return;
        }
        const KhachHang* dupEmail = app.qlKH.timTheoEmail(email);
        if (dupEmail && dupEmail->getId() != curKhId)
        {
            profMsg = "Email đã tồn tại.";
            return;
        }

        bool ok = app.qlKH.suaKhachHang(curKhId, name, phone, email);

        if (ok)
        {
            profName.text = name;
            profPhone.text = phone;
            profEmail.text = email;
            app.saveAll();
            profMsg = "Cập nhật hồ sơ thành công!";
        }
        else
        {
            profMsg = "Cập nhật thất bại.";
        }
    }
    if (UIHelper::SecondaryButton({cx + 244, fy, 180, 44}, "QUAY LẠI"))
    {
        profInit = false;
        profMsg  = "";
        app.goTo(Screen::CUSTOMER_DASHBOARD);
    }
}

static TextBox cpOld, cpNew, cpConfirm;
static std::string cpMsg;
static bool cpInit = false;

static void resetCp()
{
    cpOld = cpNew = cpConfirm = TextBox{};
    cpOld.masked = cpNew.masked = cpConfirm.masked = true;
    cpMsg   = "";
    cpInit  = true;
}

void DrawCustomerChangePassword(AppState& app)
{
    if (!cpInit) resetCp();

    const int W = UIHelper::GetUIWidth();

    ClearBackground(UI::BG);
    DrawHeader(app, "Đổi mật khẩu");
    BackButton(app);

    float cardW = 440, cardH = 385;
    float cx = (W - cardW) / 2.0f, cy = 110;
    UIHelper::Panel({cx, cy, cardW, cardH}, UI::SURFACE, 0.05f);

    UIHelper::Label(cx + 24, cy + 16, "Đổi mật khẩu", 18, UI::TEXT);
    UIHelper::Divider(cx + 16, cy + 44, cardW - 32);

    float fy = cy + 60;
    UIHelper::Label(cx + 24, fy, "Mật khẩu hiện tại:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, cpOld, "Mật khẩu cũ...");
    fy += 68;

    UIHelper::Label(cx + 24, fy, "Mật khẩu mới:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, cpNew, "Tối thiểu 4 ký tự...");
    fy += 68;

    UIHelper::Label(cx + 24, fy, "Xác nhận mật khẩu mới:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 24, fy + 22, cardW - 48, 38}, cpConfirm, "Nhập lại...");
    fy += 64;

    if (!cpMsg.empty())
    {
        Color mc = cpMsg.find("thanh cong") != std::string::npos || cpMsg.find("thành công") != std::string::npos ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx + 24, fy, cardW - 48, 32}, cpMsg.c_str(), mc, 13);
    }
    fy += 42;

    if (UIHelper::Button({cx + 24, fy, 200, 44}, "ĐỔI MẬT KHẨU"))
    {
        cpMsg = "";
        bool ok = app.qlTK.doiMatKhau(
            app.session.getAccountId(),
            cpOld.text,
            cpNew.text,
            cpConfirm.text,
            true);
        if (ok)
        {
            app.saveAll();
            resetCp();
            cpMsg = "Đổi mật khẩu thành công!";
        }
        else
        {
            cpMsg = "Thất bại: mật khẩu cũ sai, quá ngắn, hoặc không khớp.";
        }
    }
    if (UIHelper::SecondaryButton({cx + 244, fy, 160, 44}, "QUAY LẠI"))
    {
        resetCp();
        app.goTo(Screen::CUSTOMER_DASHBOARD);
    }
}

void DrawAdminPlaceholder(AppState& app)
{
    const int W = UIHelper::GetUIWidth();

    ClearBackground(UI::BG);
    DrawRectangleGradientV(0, 0, W, 120, {226, 244, 236, 255}, UI::BG);
    DrawUIText("FOOTBALL 24/7", 24.0f, 20.0f, 28.0f, UI::ACCENT);

    std::string role = "Vai tro: " + app.session.getRole();
    float tw = MeasureUIWidth(role.c_str(), 20.0f);
    DrawUIText(role.c_str(), (W - tw) / 2.0f, 150.0f, 20.0f, UI::TEXT_MUTED);

    const char* msg = "Giao dien ADMIN/STAFF se duoc trien khai trong Phase 10.";
    float mw = MeasureUIWidth(msg, 16.0f);
    DrawUIText(msg, (W - mw) / 2.0f, 200.0f, 16.0f, UI::TEXT);

    if (UIHelper::DangerButton({(float)((W - 200) / 2), 260, 200, 44}, "ĐĂNG XUẤT"))
    {
        app.session.logout();
        app.saveAll();
        app.goTo(Screen::LOGIN);
    }
}
