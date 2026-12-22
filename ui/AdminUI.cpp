#include "AdminUI.h"
#include "StaffUI.h"
#include "UIHelper.h"
#include "raylib.h"
#include <string>
#include <cstdio>
#include <fstream>
#include <filesystem>

static void DrawAdminHeader(AppState& app, const char* title)
{
    const int W = UIHelper::GetUIWidth();
    DrawRectangle(0, 0, W, 58, UI::SURFACE);
    DrawRectangle(0, 56, W, 2, UI::TIER_GOLD);

    UIHelper::Label(20, 16, "FOOTBALL 24/7", 19, UI::ACCENT);

    float tw = UIHelper::MeasureText(title, 18);
    UIHelper::Label((W - tw) / 2.0f, 18.0f, title, 18, UI::TEXT);

    std::string info = "ADMIN: " + app.session.getUsername();
    float iw = UIHelper::MeasureText(info.c_str(), 14);
    float badgeX = W - iw - 130.0f;
    DrawRectangleRounded({badgeX, 12, iw + 20, 32}, 0.5f, 6, UI::TIER_GOLD_BG);
    DrawRectangleRoundedLines({badgeX, 12, iw + 20, 32}, 0.5f, 6, UI::TIER_GOLD);
    UIHelper::Label(badgeX + 10, 20, info.c_str(), 14, UI::TIER_GOLD);

    if (UIHelper::SecondaryButton({(float)W - 95.0f, 14.0f, 80.0f, 28.0f}, "Thoát", 12))
    {
        app.session.logout();
        app.goTo(Screen::LOGIN);
    }
}

static bool AdminBackButton(AppState& app)
{
    bool b = UIHelper::SecondaryButton({16, 68, 110, 32}, "< Quay lại", 13);
    if (b) app.goBack();
    return b;
}

static bool checkAdminAccess(AppState& app)
{
    if (!app.session.isLoggedIn() || !app.session.isAdmin())
    {
        app.session.logout();
        app.goTo(Screen::LOGIN);
        return false;
    }
    return true;
}

void DrawAdminDashboard(AppState& app)
{
    if (!checkAdminAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawAdminHeader(app, "BẢNG ĐIỀU KHIỂN QUẢN TRỊ");

    UIHelper::Label(30, 72, "BẢNG ĐIỀU KHIỂN HỆ THỐNG", 18, UI::TEXT);

    float sx = 24, sy = 98, sw = (float)(W - 48) / 4.0f, sh = 76;
    UIHelper::StatCard({sx, sy, sw - 12, sh}, "SÂN BÓNG", std::to_string(app.qlSan.getDanhSach().size()).c_str(), "Đang hoạt động", UI::ACCENT);
    UIHelper::StatCard({sx + sw, sy, sw - 12, sh}, "KHÁCH HÀNG", std::to_string(app.qlKH.getDanhSach().size()).c_str(), "Hội viên tích lũy", UI::PRIMARY_BLUE);
    UIHelper::StatCard({sx + sw * 2, sy, sw - 12, sh}, "ĐẶT SÂN", std::to_string(app.qlDS.getDanhSach().size()).c_str(), "Tổng lượt đặt", UI::TIER_GOLD);
    UIHelper::StatCard({sx + sw * 3, sy, sw - 12, sh}, "HÓA ĐƠN", std::to_string(app.qlHD.getDanhSach().size()).c_str(), "Đã phát hành", {124, 58, 237, 255});

    struct Item { const char* label; Screen dest; };
    Item items[] = {
        { "QUẢN LÝ SÂN",              Screen::STAFF_FIELDS    },
        { "QUẢN LÝ KHÁCH HÀNG",       Screen::STAFF_CUSTOMERS },
        { "LỊCH ĐẶT SÂN",             Screen::STAFF_BOOKINGS  },
        { "QUẢN LÝ HÓA ĐƠN",          Screen::STAFF_INVOICES  },
        { "DỊCH VỤ & PHỤ TRỢ",        Screen::STAFF_SERVICES  },
        { "TÀI KHOẢN & PHÂN QUYỀN",   Screen::ADMIN_ACCOUNTS  },
        { "BÁO CÁO DOANH THU",        Screen::ADMIN_REVENUE   },
    };
    int n = (int)(sizeof(items)/sizeof(items[0]));

    float btnW = 250, btnH = 68, gapX = 24, gapY = 16;
    float startX = (W - (btnW * 3 + gapX * 2)) / 2.0f;
    float startY = 196.0f;

    for (int i = 0; i < n; ++i)
    {
        int col = i % 3, row = i / 3;
        Rectangle r = { startX + col*(btnW+gapX), startY + row*(btnH+gapY), btnW, btnH };
        Color bg  = (i >= 5) ? UI::PRIMARY_BLUE : UI::SURFACE;
        Color hov = (i >= 5) ? UI::PRIMARY_BLUE_HOVER : UI::SURFACE_HOVER;
        Color fgc = (i >= 5) ? UI::TEXT_DARK : UI::ACCENT;
        if (UIHelper::Button(r, items[i].label, bg, hov, fgc, 14))
            app.goTo(items[i].dest);
    }

    float logY = startY + 2*(btnH+gapY) + 16;
    if (UIHelper::DangerButton({startX + (btnW*3+gapX*2 - 220) / 2.0f, logY, 220, 44}, "ĐĂNG XUẤT", 15))
    {
        app.session.logout();
        app.saveAll();
        app.goTo(Screen::LOGIN);
    }
}

static float acScrollY = 0;
static std::string acMsg;
static int acLockConfirmId = -1;

void DrawAdminAccounts(AppState& app)
{
    if (!checkAdminAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawAdminHeader(app, "Quản lý Tài khoản");
    AdminBackButton(app);

    if (UIHelper::Button({(float)(W-200), 64, 178, 30}, "+ Tạo tài khoản STAFF", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 12))
    {
        app.formEditMode = false;
        acMsg = "";
        app.goTo(Screen::ADMIN_ACCOUNT_FORM);
    }

    if (!acMsg.empty())
    {
        Color mc = (acMsg.find("thanh cong") != std::string::npos || acMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({20, 100, (float)(W-40), 30}, acMsg.c_str(), mc, 13);
    }

    float listY = acMsg.empty() ? 100.0f : 136.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 74;
    int acCount = 0;
    for (const TaiKhoan* tkPtr : app.qlTK.getDanhSach())
        if (tkPtr) ++acCount;
    float acMaxScroll = static_cast<float>(acCount) * cardH - listH;
    if (acMaxScroll < 0.0f) acMaxScroll = 0.0f;
    acScrollY -= GetMouseWheelMove() * 18;
    if (acScrollY < 0.0f) acScrollY = 0.0f;
    if (acScrollY > acMaxScroll) acScrollY = acMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - acScrollY;

    for (const TaiKhoan* tkPtr : app.qlTK.getDanhSach())
    {
        if (!tkPtr) continue;
        const TaiKhoan& tk = *tkPtr;
        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);

        std::string title = "Mã: #" + std::to_string(tk.getId())
                          + "  " + tk.getUsername()
                          + "  [" + tk.getRole() + "]";
        UIHelper::Label(36, y+10, title.c_str(), 14, UI::ACCENT);
        UIHelper::StatusBadge((float)(W-200), y+10, tk.getTrangThai() ? "Hoạt động" : "Bị khóa", 12);

        bool isSelf = (tk.getId() == app.session.getAccountId());
        bool confirmingLock = (!isSelf && acLockConfirmId == tk.getId());
        if (!isSelf)
        {
            if (confirmingLock)
            {
                const char* q = "Xác nhận?";
                float qw = UIHelper::MeasureText(q, 12);
                UIHelper::Label((float)(W - 182) - qw, y + 38, q, 12, UI::WARNING);
                if (UIHelper::DangerButton({(float)(W - 172), y + 34, 62, 26}, "CÓ", 12))
                {
                    bool ok = tk.getTrangThai()
                              ? app.qlTK.khoaTaiKhoan(tk.getId())
                              : app.qlTK.moKhoaTaiKhoan(tk.getId());
                    if (ok) { app.saveAll(); acMsg = "Cập nhật tài khoản thành công."; }
                    else    { acMsg = "Cập nhật thất bại."; }
                    acLockConfirmId = -1;
                }
                if (UIHelper::SecondaryButton({(float)(W - 104), y + 34, 80, 26}, "KHÔNG", 12))
                    acLockConfirmId = -1;
            }
            else
            {
                std::string lbl = tk.getTrangThai() ? "Khóa" : "Mở khóa";
                Color lbg = tk.getTrangThai() ? UI::DANGER : UI::ACCENT_DARK;
                if (UIHelper::Button({(float)(W-130), y+34, 106, 26}, lbl.c_str(), lbg, lbg, UI::TEXT_DARK, 12))
                    acLockConfirmId = tk.getId();
            }
        }
        else
        {
            UIHelper::Label((float)(W-160), y+36, "(tài khoản hiện tại)", 11, UI::TEXT_MUTED);
        }

        if (tk.getRole() == "STAFF" && !confirmingLock)
        {
            if (UIHelper::SecondaryButton({(float)(W-248), y+34, 110, 26}, "Đặt lại MK", 11))
            {
                bool ok = app.qlTK.doiMatKhau(tk.getId(), "staff123");
                acMsg = ok ? "Đặt lại mật khẩu về 'staff123' thành công." : "Đặt lại thất bại.";
                if (ok) app.saveAll();
            }
        }

        y += cardH;
    }
    UIHelper::EndClip();
}

static TextBox afUser, afPass, afPassC;
static std::string afMsg;
static bool afInit = false;

static void resetAF()
{
    afUser = afPass = afPassC = TextBox{};
    afPass.masked = afPassC.masked = true;
    afMsg  = "";
    afInit = true;
}

void DrawAdminAccountForm(AppState& app)
{
    if (!checkAdminAccess(app)) return;
    if (!afInit) resetAF();

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawAdminHeader(app, "Tạo tài khoản STAFF");
    if (AdminBackButton(app)) { afInit = false; return; }

    float cardW = 440, cy = 110;
    float cx = (W - cardW) / 2.0f;
    UIHelper::Panel({cx, cy, cardW, 385}, UI::SURFACE, 0.05f);

    float fy = cy + 20;
    UIHelper::Label(cx+24, fy, "Vai trò: STAFF (cố định)", 13, UI::PRIMARY_BLUE);
    fy += 30;

    auto field = [&](const char* lbl, TextBox& tb, const char* ph){
        UIHelper::Label(cx+24, fy, lbl, 13, UI::TEXT_MUTED);
        UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, tb, ph);
        fy += 68;
    };
    field("Tên đăng nhập:", afUser, "staffname...");
    field("Mật khẩu:", afPass, "Tối thiểu 4 ký tự");
    field("Xác nhận mật khẩu:", afPassC, "Nhập lại...");

    if (!afMsg.empty())
    {
        Color mc = (afMsg.find("thanh cong") != std::string::npos || afMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx+24, fy, cardW-48, 32}, afMsg.c_str(), mc, 13);
    }
    fy += 42;

    if (UIHelper::Button({cx+24, fy, 200, 44}, "TẠO TÀI KHOẢN"))
    {
        afMsg = "";
        if (afUser.text.empty())              { afMsg = "Tên đăng nhập không được để trống."; return; }
        if (afPass.text != afPassC.text)      { afMsg = "Mật khẩu xác nhận không khớp."; return; }
        Chuoi err;
        bool ok = app.qlTK.taoTaiKhoanNhanVien(afUser.text, afPass.text, err);
        if (ok)
        {
            app.saveAll();
            std::string createdUser = afUser.text;
            resetAF();
            afMsg = "Tạo tài khoản STAFF thành công! Username: " + createdUser;
        }
        else
        {
            afMsg = err.empty() ? "Tạo tài khoản thất bại." : err.c_str();
        }
    }
    if (UIHelper::SecondaryButton({cx+242, fy, 160, 44}, "HỦY"))
    {
        afInit = false;
        app.goTo(Screen::ADMIN_ACCOUNTS);
    }
}

static TextBox rvMonth, rvYear, rvDay;
static std::string rvMsg;
static int rvSelectedMonth = 0;
static int rvSelectedYear = 0;
static std::string rvSelectedDay;
static int rvCustPage = 0;
static float rvScroll = 0.0f;

static std::string FormatDateDMY(const Chuoi& raw)
{
    try
    {
        Ngay n = Ngay::tuChuoi(raw);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%02d-%02d-%04d", n.getNgay(), n.getThang(), n.getNam());
        return std::string(buf);
    }
    catch (...)
    {
        return raw.c_str();
    }
}

static bool ParseDateFlexible(const std::string& input, Ngay& outNgay)
{
    bool hasDash = (input.find('-') != std::string::npos);
    bool hasSlash = (input.find('/') != std::string::npos);
    if (hasDash == hasSlash) return false;

    char sep = hasDash ? '-' : '/';
    std::string parts[3];
    int partIdx = 0;
    size_t start = 0;
    for (size_t i = 0; i <= input.size(); ++i)
    {
        if (i == input.size() || input[i] == sep)
        {
            if (partIdx >= 3) return false;
            std::string seg = input.substr(start, i - start);
            size_t f = seg.find_first_not_of(" \t");
            if (f == std::string::npos) return false;
            size_t l = seg.find_last_not_of(" \t");
            seg = seg.substr(f, l - f + 1);
            for (char c : seg)
            {
                if (c < '0' || c > '9') return false;
            }
            parts[partIdx++] = seg;
            start = i + 1;
        }
    }
    if (partIdx != 3) return false;

    int p0 = 0, p1 = 0, p2 = 0;
    try
    {
        p0 = std::stoi(parts[0]);
        p1 = std::stoi(parts[1]);
        p2 = std::stoi(parts[2]);
    }
    catch (...)
    {
        return false;
    }

    int d = 0, m = 0, y = 0;
    if (p0 >= 1900)
    {
        y = p0; m = p1; d = p2;
    }
    else
    {
        d = p0; m = p1; y = p2;
    }

    if (!Ngay::hopLe(d, m, y)) return false;
    outNgay = Ngay(d, m, y);
    return true;
}

static bool ExportRevenueReport(
    const AppState& app,
    int curYear,
    const double monthRevs[13],
    int totalUnpaidAll,
    int selectedMonth,
    int selectedYear,
    const std::string& selectedDayIso,
    const DanhSach<Cap<int, double>>& dsTop,
    const std::string& filePath)
{
    std::filesystem::path p(filePath);
    if (p.has_parent_path())
    {
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
    }

    std::ofstream out(filePath);
    if (!out.is_open()) return false;

    bool hasDay = false;
    Ngay targetDay;
    if (!selectedDayIso.empty())
    {
        try
        {
            targetDay = Ngay::tuChuoi(Chuoi(selectedDayIso));
            hasDay = true;
        }
        catch (...) {}
    }

    auto matches = [&](const HoaDon& hd) -> bool {
        if (hd.getTrangThai() != "PAID") return false;
        if (!selectedDayIso.empty())
        {
            if (!hasDay) return false;
            try { return Ngay::tuChuoi(hd.getNgayThanhToan()) == targetDay; }
            catch (...) { return false; }
        }
        if (selectedMonth > 0)
        {
            try
            {
                Ngay n = Ngay::tuChuoi(hd.getNgayThanhToan());
                return n.getThang() == selectedMonth && n.getNam() == selectedYear;
            }
            catch (...) { return false; }
        }
        return true;
    };

    double scopeRevenue = 0.0;
    double scopeTienSan = 0.0;
    double scopeTienDV = 0.0;
    int scopePaidCount = 0;

    for (const HoaDon& hd : app.qlHD.getDanhSach())
    {
        if (!matches(hd)) continue;
        ++scopePaidCount;
        scopeTienSan += hd.getTienSan();
        scopeTienDV += hd.getTienDichVu();
        scopeRevenue += hd.getTongTien();
    }

    std::string scopeLabel = "Tat ca";
    if (!selectedDayIso.empty())
    {
        scopeLabel = "Ngay " + FormatDateDMY(Chuoi(selectedDayIso));
    }
    else if (selectedMonth > 0)
    {
        char mBuf[32];
        std::snprintf(mBuf, sizeof(mBuf), "Thang %02d/%04d", selectedMonth, selectedYear);
        scopeLabel = mBuf;
    }

    out << "====================================================================\n";
    out << "                  SAN BONG MINI FOOTBALL 24/7                       \n";
    out << "                       BAO CAO DOANH THU                            \n";
    out << "====================================================================\n";
    out << " Pham vi           : " << scopeLabel << "\n";
    out << " Ngay xuat         : " << FormatDateDMY(Ngay::homNay().sangChuoi(true)) << "\n";
    out << " Nguoi xuat        : " << app.session.getUsername() << "\n";
    out << "--------------------------------------------------------------------\n";
    out << " TONG QUAN\n";
    out << "--------------------------------------------------------------------\n";
    out << " So hoa don da TT  : " << scopePaidCount << "\n";
    if (selectedMonth == 0 && selectedDayIso.empty())
    {
        out << " So hoa don chua TT: " << totalUnpaidAll << "\n";
    }
    out << " Tong tien san     : " << UIHelper::FormatVND(scopeTienSan) << "\n";
    out << " Tong tien dich vu : " << UIHelper::FormatVND(scopeTienDV) << "\n";
    out << " TONG DOANH THU    : " << UIHelper::FormatVND(scopeRevenue) << "\n";

    if (selectedMonth == 0 && selectedDayIso.empty())
    {
        out << "--------------------------------------------------------------------\n";
        out << " DOANH THU 12 THANG NAM " << curYear << "\n";
        out << "--------------------------------------------------------------------\n";
        for (int m = 1; m <= 12; ++m)
        {
            char line[64];
            std::snprintf(line, sizeof(line), " Thang %02d          : ", m);
            out << line << UIHelper::FormatVND(monthRevs[m]) << "\n";
        }
    }

    out << "--------------------------------------------------------------------\n";
    out << " CHI TIEU KHACH HANG\n";
    out << "--------------------------------------------------------------------\n";
    if (dsTop.rong())
    {
        out << " (Khong co du lieu)\n";
    }
    else
    {
        for (int i = 0; i < dsTop.kichThuoc(); ++i)
        {
            const KhachHang* kh = app.qlKH.timTheoId(dsTop[i].dau);
            std::string khName = kh ? kh->getHoTen().c_str() : ("KH #" + std::to_string(dsTop[i].dau));
            out << " " << (i + 1) << ". " << khName
                << " (#" << dsTop[i].dau << "): "
                << UIHelper::FormatVND(dsTop[i].cuoi) << "\n";
        }
    }

    out << "--------------------------------------------------------------------\n";
    out << " DANH SACH HOA DON DA THANH TOAN\n";
    out << "--------------------------------------------------------------------\n";
    if (scopePaidCount == 0)
    {
        out << " (Khong co hoa don da thanh toan trong pham vi nay)\n";
    }
    else
    {
        for (const HoaDon& hd : app.qlHD.getDanhSach())
        {
            if (!matches(hd)) continue;
            const DatSan* ds = app.qlDS.timTheoId(hd.getMaDatSan());
            const KhachHang* kh = ds ? app.qlKH.timTheoId(ds->getMaKhachHang()) : nullptr;
            const SanBong* san = ds ? app.qlSan.timTheoId(ds->getMaSan()) : nullptr;

            std::string khName = kh ? kh->getHoTen().c_str() : "?";
            std::string sanName = san ? san->getTenSan().c_str() : "?";
            std::string ngayDatStr = ds ? FormatDateDMY(ds->getNgay()) : "?";
            std::string ngayTTStr = FormatDateDMY(hd.getNgayThanhToan());

            out << " - HD #" << hd.getId()
                << " | " << khName
                << " | " << sanName
                << " | Dat: " << ngayDatStr
                << " | TT: " << ngayTTStr
                << " | Tien san: " << UIHelper::FormatVND(hd.getTienSan())
                << " | Tien DV: " << UIHelper::FormatVND(hd.getTienDichVu())
                << " | Tong: " << UIHelper::FormatVND(hd.getTongTien())
                << "\n";
        }
    }

    out << "====================================================================\n";
    out << "                 KET THUC BAO CAO DOANH THU                         \n";
    out << "====================================================================\n";
    out.close();
    return true;
}

void DrawAdminRevenue(AppState& app)
{
    if (!checkAdminAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawAdminHeader(app, "Báo cáo Doanh thu");
    if (AdminBackButton(app))
    {
        rvSelectedMonth = 0;
        rvSelectedYear = 0;
        rvSelectedDay.clear();
        rvMsg.clear();
        rvCustPage = 0;
        rvScroll = 0.0f;
        return;
    }

    float cx = 30, cy = 104;
    float panW = (float)(W - 60);

    double totalRevenue = app.qlHD.tinhTongDoanhThu();
    int paidCount = 0, unpaidCount = 0;
    for (const HoaDon& hd : app.qlHD.getDanhSach())
    {
        if (hd.getTrangThai() == "PAID") ++paidCount;
        else ++unpaidCount;
    }

    UIHelper::Panel({cx, cy, panW, 56}, UI::SURFACE, 0.05f);
    UIHelper::Label(cx + 16, cy + 6, "Tổng doanh thu (tất cả):", 12, UI::TEXT_MUTED);
    UIHelper::Label(cx + 16, cy + 26, UIHelper::FormatVND(totalRevenue).c_str(), 20, UI::ACCENT);
    std::string countsStr = "Đã thanh toán: " + std::to_string(paidCount)
                          + " hóa đơn   |   Chưa thanh toán: " + std::to_string(unpaidCount) + " hóa đơn";
    float cw = UIHelper::MeasureText(countsStr.c_str(), 13);
    UIHelper::Label(cx + panW - cw - 16.0f, cy + 20, countsStr.c_str(), 13, UI::TEXT_MUTED);
    cy += 62;

    // BIEU DO COT 12 THANG (Feature 3)
    UIHelper::Panel({cx, cy, panW, 106}, UI::SURFACE, 0.05f);
    int curYear = Ngay::homNay().getNam();
    std::string chartTitle = "Biểu đồ doanh thu 12 tháng trong năm " + std::to_string(curYear) + ":";
    UIHelper::Label(cx + 16, cy + 6, chartTitle.c_str(), 13, UI::TEXT);

    if (rvSelectedMonth > 0 || !rvSelectedDay.empty())
    {
        if (UIHelper::SecondaryButton({cx + panW - 108, cy + 4, 94, 22}, "Xem tất cả", 11))
        {
            rvSelectedMonth = 0;
            rvSelectedYear = 0;
            rvSelectedDay.clear();
            rvMsg.clear();
            rvCustPage = 0;
            rvScroll = 0.0f;
        }
        std::string badgeTxt = !rvSelectedDay.empty()
            ? ("Đang lọc: ngày " + FormatDateDMY(Chuoi(rvSelectedDay)))
            : ("Đang lọc: Tháng " + std::to_string(rvSelectedMonth) + "/" + std::to_string(rvSelectedYear));
        float btw = UIHelper::MeasureText(badgeTxt.c_str(), 12);
        UIHelper::Label(cx + panW - 118 - btw, cy + 7, badgeTxt.c_str(), 12, UI::PRIMARY_BLUE);
    }
    else
    {
        const char* hint = "Nhấn vào cột tháng để xem chi tiết";
        float hw = UIHelper::MeasureText(hint, 11);
        UIHelper::Label(cx + panW - hw - 16.0f, cy + 8, hint, 11, UI::TEXT_MUTED);
    }

    double maxMonthRev = 100000.0;
    double monthRevs[13] = {0};
    for (int m = 1; m <= 12; ++m)
    {
        monthRevs[m] = app.qlHD.tinhDoanhThuTheoThang(m, curYear);
        if (monthRevs[m] > maxMonthRev) maxMonthRev = monthRevs[m];
    }

    float barW = (panW - 60) / 12.0f;
    Vector2 mPos = GetMousePosition();
    int hoveredMonth = 0;

    for (int m = 1; m <= 12; ++m)
    {
        float bx = cx + 30 + (m - 1) * barW;
        float bh = static_cast<float>((monthRevs[m] / maxMonthRev) * 54.0);
        if (bh < 4 && monthRevs[m] > 0) bh = 4;
        float by = cy + 84 - bh;

        Rectangle colRect = {bx + 2, cy + 26, barW - 4, 78};
        bool hov = CheckCollisionPointRec(mPos, colRect);
        bool isSelected = (rvSelectedMonth == m && rvSelectedYear == curYear && rvSelectedDay.empty());

        if (isSelected)
        {
            DrawRectangleRounded(colRect, 0.12f, 4, Fade(UI::PRIMARY_BLUE, 0.10f));
            DrawRectangleRoundedLines(colRect, 0.12f, 4, Fade(UI::PRIMARY_BLUE, 0.45f));
        }

        Color barColor;
        if (isSelected) barColor = UI::PRIMARY_BLUE;
        else if (hov) barColor = UI::ACCENT;
        else if (rvSelectedMonth > 0 && rvSelectedDay.empty()) barColor = Fade(UI::ACCENT, 0.35f);
        else barColor = Fade(UI::ACCENT, 0.60f);

        if (bh > 0)
            DrawRectangleRounded({bx + 4, by, barW - 8, bh}, 0.15f, 4, barColor);

        char mLabel[8];
        std::snprintf(mLabel, sizeof(mLabel), "T%d", m);
        float lw = UIHelper::MeasureText(mLabel, 11);
        UIHelper::Label(bx + (barW - lw) / 2.0f, cy + 86, mLabel, 11, isSelected ? UI::PRIMARY_BLUE : UI::TEXT_MUTED);

        if (hov) hoveredMonth = m;
        if (hov && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            if (isSelected)
            {
                rvSelectedMonth = 0;
                rvSelectedYear = 0;
                rvSelectedDay.clear();
                rvMsg.clear();
                rvCustPage = 0;
                rvScroll = 0.0f;
            }
            else
            {
                rvSelectedMonth = m;
                rvSelectedYear = curYear;
                rvSelectedDay.clear();
                rvMonth.text = std::to_string(m);
                rvMonth.cursorPos = -1;
                rvMonth.selectAll = false;
                rvYear.text = std::to_string(curYear);
                rvYear.cursorPos = -1;
                rvYear.selectAll = false;
                rvMsg = "Doanh thu tháng " + std::to_string(m) + "/" + std::to_string(curYear)
                      + ": " + UIHelper::FormatVND(monthRevs[m]);
                rvCustPage = 0;
                rvScroll = 0.0f;
            }
        }
    }

    if (hoveredMonth > 0)
    {
        std::string tooltip = "Tháng " + std::to_string(hoveredMonth) + ": " + UIHelper::FormatVND(monthRevs[hoveredMonth]);
        float ttw = UIHelper::MeasureText(tooltip.c_str(), 12);
        float ttx = mPos.x + 12.0f;
        float tty = mPos.y - 28.0f;
        if (ttx + ttw + 16.0f > (float)W) ttx = mPos.x - ttw - 16.0f;
        if (tty < 62.0f) tty = 62.0f;
        DrawRectangleRounded({ttx, tty, ttw + 16.0f, 24.0f}, 0.25f, 6, UI::SURFACE);
        DrawRectangleRoundedLines({ttx, tty, ttw + 16.0f, 24.0f}, 0.25f, 6, UI::ACCENT);
        UIHelper::Label(ttx + 8.0f, tty + 4.0f, tooltip.c_str(), 12, UI::ACCENT);
    }
    cy += 112;

    bool hasTargetDay = false;
    Ngay targetDay;
    if (!rvSelectedDay.empty())
    {
        try
        {
            targetDay = Ngay::tuChuoi(Chuoi(rvSelectedDay));
            hasTargetDay = true;
        }
        catch (...) {}
    }

    auto matchesFilter = [&](const HoaDon& hd) -> bool {
        if (hd.getTrangThai() != "PAID") return false;
        if (!rvSelectedDay.empty())
        {
            if (!hasTargetDay) return false;
            try
            {
                return Ngay::tuChuoi(hd.getNgayThanhToan()) == targetDay;
            }
            catch (...) { return false; }
        }
        if (rvSelectedMonth > 0)
        {
            try
            {
                Ngay n = Ngay::tuChuoi(hd.getNgayThanhToan());
                return n.getThang() == rvSelectedMonth && n.getNam() == rvSelectedYear;
            }
            catch (...) { return false; }
        }
        return true;
    };

    // CHI TIEU KHACH HANG (toan bo hoac theo khoang thoi gian dang chon)
    BangBam<int, double> chiTieuKH;
    for (const HoaDon& hd : app.qlHD.getDanhSach())
    {
        if (!matchesFilter(hd)) continue;
        const DatSan* ds = app.qlDS.timTheoId(hd.getMaDatSan());
        if (ds)
        {
            chiTieuKH[ds->getMaKhachHang()] = chiTieuKH[ds->getMaKhachHang()] + hd.getTongTien();
        }
    }

    DanhSach<Cap<int, double>> dsTop;
    chiTieuKH.duyet([&](int mkh, double tien) {
        dsTop.them(taoCap(mkh, tien));
    });

    ThuatToan::sapXep(dsTop, [](const Cap<int, double>& a, const Cap<int, double>& b) {
        return b.cuoi < a.cuoi;
    });

    UIHelper::Card({cx, cy, panW, 74}, UI::SURFACE, 0.08f, UI::BORDER);
    std::string custTitle;
    if (!rvSelectedDay.empty())
        custTitle = "CHI TIÊU KHÁCH HÀNG NGÀY " + FormatDateDMY(Chuoi(rvSelectedDay)) + " (" + std::to_string(dsTop.kichThuoc()) + " khách)";
    else if (rvSelectedMonth > 0)
        custTitle = "CHI TIÊU KHÁCH HÀNG THÁNG " + std::to_string(rvSelectedMonth) + "/" + std::to_string(rvSelectedYear) + " (" + std::to_string(dsTop.kichThuoc()) + " khách)";
    else
        custTitle = "BẢNG VINH DANH KHÁCH HÀNG THÂN THIẾT (CHI TIÊU NHIỀU NHẤT)";
    UIHelper::Label(cx + 16, cy + 6, custTitle.c_str(), 12, UI::TIER_GOLD);

    if (dsTop.rong())
    {
        UIHelper::Label(cx + 16, cy + 36, "Không có khách hàng chi tiêu trong khoảng thời gian này.", 12, UI::TEXT_MUTED);
    }
    else
    {
        int perPage = 5;
        int totalPages = (dsTop.kichThuoc() + perPage - 1) / perPage;
        if (rvCustPage >= totalPages) rvCustPage = totalPages - 1;
        if (rvCustPage < 0) rvCustPage = 0;

        if (totalPages > 1)
        {
            std::string pageStr = std::to_string(rvCustPage + 1) + "/" + std::to_string(totalPages);
            float pw = UIHelper::MeasureText(pageStr.c_str(), 11);
            float rightX = cx + panW - 16.0f;
            if (UIHelper::SecondaryButton({rightX - 26.0f, cy + 4, 26.0f, 20.0f}, ">", 11))
            {
                if (rvCustPage < totalPages - 1) ++rvCustPage;
            }
            UIHelper::Label(rightX - 34.0f - pw, cy + 7, pageStr.c_str(), 11, UI::TEXT_MUTED);
            if (UIHelper::SecondaryButton({rightX - 68.0f - pw, cy + 4, 26.0f, 20.0f}, "<", 11))
            {
                if (rvCustPage > 0) --rvCustPage;
            }
        }

        int startIdx = rvCustPage * perPage;
        int endIdx = startIdx + perPage;
        if (endIdx > dsTop.kichThuoc()) endIdx = dsTop.kichThuoc();
        int countOnPage = endIdx - startIdx;
        int cols = (countOnPage < 5 && rvCustPage == 0) ? countOnPage : 5;
        float cardW = (panW - 32.0f - 8.0f * (cols - 1)) / (float)cols;
        float topX = cx + 16;

        for (int idx = startIdx; idx < endIdx; ++idx)
        {
            const KhachHang* kh = app.qlKH.timTheoId(dsTop[idx].dau);
            std::string khName = kh ? kh->getHoTen().c_str() : ("KH #" + std::to_string(dsTop[idx].dau));
            std::string rankStr = "Top " + std::to_string(idx + 1) + ": " + khName;
            std::string spendStr = UIHelper::FormatVND(dsTop[idx].cuoi);
            DrawRectangleRounded({topX, cy + 26, cardW, 40}, 0.2f, 4, UI::PANEL);
            DrawRectangleRoundedLines({topX, cy + 26, cardW, 40}, 0.2f, 4, (idx == 0) ? UI::TIER_GOLD : UI::BORDER);

            UIHelper::BeginClip({topX + 4, cy + 26, cardW - 8, 40});
            UIHelper::Label(topX + 8, cy + 28, rankStr.c_str(), 11, (idx == 0) ? UI::TIER_GOLD : UI::TEXT);
            UIHelper::Label(topX + 8, cy + 46, spendStr.c_str(), 10, UI::ACCENT);
            UIHelper::EndClip();
            topX += cardW + 8.0f;
        }
    }
    cy += 80;

    UIHelper::Panel({cx, cy, panW, 88}, UI::SURFACE, 0.05f);
    UIHelper::Label(cx + 16, cy + 6, "Lọc theo:", 13, UI::TEXT);

    float fy = cy + 28;
    UIHelper::Label(cx + 16, fy, "Ngày (DD-MM-YYYY):", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 16, fy + 20, 184, 32}, rvDay, "10-01-2026");

    UIHelper::Label(cx + 216, fy, "Tháng:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 216, fy + 20, 68, 32}, rvMonth, "10");

    UIHelper::Label(cx + 300, fy, "Năm:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx + 300, fy + 20, 82, 32}, rvYear, "2026");

    bool doDay   = UIHelper::Button({cx + 398, fy + 20, 114, 32}, "Theo ngày", UI::PANEL, UI::SURFACE, UI::ACCENT, 12);
    bool doMonth = UIHelper::Button({cx + 524, fy + 20, 120, 32}, "Theo tháng", UI::PANEL, UI::SURFACE, UI::ACCENT, 12);
    if (rvSelectedMonth > 0 || !rvSelectedDay.empty())
    {
        if (UIHelper::SecondaryButton({cx + 656, fy + 20, 114, 32}, "Xem tất cả", 12))
        {
            rvSelectedMonth = 0;
            rvSelectedYear = 0;
            rvSelectedDay.clear();
            rvMsg.clear();
            rvCustPage = 0;
            rvScroll = 0.0f;
        }
    }
    bool doExport = UIHelper::Button({cx + panW - 186.0f, fy + 20, 170, 32}, "Xuất báo cáo (.TXT)", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 12);

    auto trimStr = [](const std::string& s) -> std::string {
        size_t first = s.find_first_not_of(" \t");
        if (first == std::string::npos) return "";
        size_t last = s.find_last_not_of(" \t");
        return s.substr(first, last - first + 1);
    };

    if (doDay)
    {
        rvMsg = "";
        std::string dayStr = trimStr(rvDay.text);
        if (dayStr.empty())
        {
            rvMsg = "Vui lòng nhập ngày.";
        }
        else
        {
            Ngay parsed;
            if (!ParseDateFlexible(dayStr, parsed))
            {
                rvMsg = "Ngày không hợp lệ (VD: 10-01-2026).";
            }
            else
            {
                Chuoi iso = parsed.sangChuoi(true);
                std::string dmy = FormatDateDMY(iso);
                double r = app.qlHD.tinhDoanhThuTheoNgay(iso);
                rvSelectedDay = iso.c_str();
                rvSelectedMonth = 0;
                rvSelectedYear = 0;
                rvCustPage = 0;
                rvScroll = 0.0f;
                rvMsg = "Doanh thu ngày " + dmy + ": " + UIHelper::FormatVND(r);
            }
        }
    }
    if (doMonth)
    {
        rvMsg = "";
        std::string monthStr = trimStr(rvMonth.text);
        std::string yearStr = trimStr(rvYear.text);
        if (monthStr.empty() || yearStr.empty())
        {
            rvMsg = "Vui lòng nhập tháng và năm.";
        }
        else
        {
            int m = 0, y2 = 0;
            bool ok = true;
            for (char c : monthStr) if (c < '0' || c > '9') ok = false;
            for (char c : yearStr) if (c < '0' || c > '9') ok = false;
            if (ok)
            {
                try
                {
                    m = std::stoi(monthStr);
                    y2 = std::stoi(yearStr);
                    ok = (m >= 1 && m <= 12 && y2 >= 1900 && y2 <= 2100);
                }
                catch (...) { ok = false; }
            }
            if (!ok)
            {
                rvMsg = "Tháng/năm không hợp lệ.";
            }
            else
            {
                double r = app.qlHD.tinhDoanhThuTheoThang(m, y2);
                rvSelectedMonth = m;
                rvSelectedYear = y2;
                rvSelectedDay.clear();
                rvCustPage = 0;
                rvScroll = 0.0f;
                rvMsg = "Doanh thu tháng " + std::to_string(m) + "/" + std::to_string(y2)
                      + ": " + UIHelper::FormatVND(r);
            }
        }
    }
    if (doExport)
    {
        std::string outPath;
        if (!rvSelectedDay.empty())
        {
            outPath = "export/baocao_doanhthu_ngay_" + FormatDateDMY(Chuoi(rvSelectedDay)) + ".txt";
        }
        else if (rvSelectedMonth > 0)
        {
            std::string mPad = (rvSelectedMonth < 10 ? "0" : "") + std::to_string(rvSelectedMonth);
            outPath = "export/baocao_doanhthu_thang_" + mPad + "_" + std::to_string(rvSelectedYear) + ".txt";
        }
        else
        {
            outPath = "export/baocao_doanhthu_tatca.txt";
        }

        if (ExportRevenueReport(app, curYear, monthRevs, unpaidCount,
                                rvSelectedMonth, rvSelectedYear, rvSelectedDay,
                                dsTop, outPath))
        {
            rvMsg = "Đã xuất báo cáo: " + outPath;
        }
        else
        {
            rvMsg = "Xuất báo cáo thất bại!";
        }
    }

    if (!rvMsg.empty())
    {
        bool rvIsError = (rvMsg.rfind("Doanh thu", 0) != 0 && rvMsg.rfind("Đã xuất", 0) != 0);
        UIHelper::BeginClip({cx + 106, cy + 4, panW - 122, 24});
        UIHelper::Label(cx + 106, cy + 6, rvMsg.c_str(), 13, rvIsError ? UI::DANGER : UI::ACCENT);
        UIHelper::EndClip();
    }
    cy += 96;

    // Recompute match flag in case button click updated filter this frame
    hasTargetDay = false;
    if (!rvSelectedDay.empty())
    {
        try
        {
            targetDay = Ngay::tuChuoi(Chuoi(rvSelectedDay));
            hasTargetDay = true;
        }
        catch (...) {}
    }

    int rvPaidCount = 0;
    for (const HoaDon& hd : app.qlHD.getDanhSach())
        if (matchesFilter(hd)) ++rvPaidCount;

    std::string listTitle;
    if (!rvSelectedDay.empty())
        listTitle = "Hóa đơn đã thanh toán ngày " + FormatDateDMY(Chuoi(rvSelectedDay)) + " (" + std::to_string(rvPaidCount) + " hóa đơn):";
    else if (rvSelectedMonth > 0)
        listTitle = "Hóa đơn đã thanh toán tháng " + std::to_string(rvSelectedMonth) + "/" + std::to_string(rvSelectedYear) + " (" + std::to_string(rvPaidCount) + " hóa đơn):";
    else
        listTitle = "Danh sách hóa đơn đã thanh toán (" + std::to_string(rvPaidCount) + " hóa đơn):";

    UIHelper::Label(cx, cy, listTitle.c_str(), 13, UI::TEXT_MUTED);
    cy += 24;
    float listH = (float)(H - cy - 10);
    float rvMaxScroll = static_cast<float>(rvPaidCount) * 42.0f - listH;
    if (rvMaxScroll < 0.0f) rvMaxScroll = 0.0f;
    rvScroll -= GetMouseWheelMove() * 18;
    if (rvScroll < 0.0f) rvScroll = 0.0f;
    if (rvScroll > rvMaxScroll) rvScroll = rvMaxScroll;

    UIHelper::BeginClip({cx, (float)cy, panW, listH});
    if (rvPaidCount == 0)
    {
        UIHelper::Label(cx + 14, cy + 12, "Không có hóa đơn đã thanh toán trong khoảng thời gian này.", 13, UI::TEXT_MUTED);
    }
    else
    {
        float iy = (float)cy - rvScroll;
        for (const HoaDon& hd : app.qlHD.getDanhSach())
        {
            if (!matchesFilter(hd)) continue;
            const DatSan* ds = app.qlDS.timTheoId(hd.getMaDatSan());
            const KhachHang* kh = ds ? app.qlKH.timTheoId(ds->getMaKhachHang()) : nullptr;

            UIHelper::Panel({cx, iy, panW, 38}, UI::SURFACE, 0.05f);
            std::string ngayDatStr = ds ? FormatDateDMY(ds->getNgay()) : "?";
            std::string ngayTTStr = FormatDateDMY(hd.getNgayThanhToan());
            std::string left = "Hóa đơn #" + std::to_string(hd.getId())
                             + "  |  " + (kh ? kh->getHoTen() : "?")
                             + "  |  " + ngayDatStr;
            UIHelper::Label(cx + 14, iy + 10, left.c_str(), 13, UI::TEXT);
            std::string right = UIHelper::FormatVND(hd.getTongTien()) + "   " + ngayTTStr;
            float rw = UIHelper::MeasureText(right.c_str(), 13);
            UIHelper::Label(cx + panW - rw - 14.0f, iy + 10.0f, right.c_str(), 13, UI::ACCENT);
            iy += 42;
        }
    }
    UIHelper::EndClip();
}
