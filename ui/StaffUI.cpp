#include "StaffUI.h"
#include "UIHelper.h"
#include "BoDatSan.h"
#include "raylib.h"
#include <string>
#include "ctdl/DanhSach.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>

static void DrawStaffHeader(AppState& app, const char* title)
{
    const int W = UIHelper::GetUIWidth();
    DrawRectangle(0, 0, W, 58, UI::SURFACE);
    DrawRectangle(0, 56, W, 2, UI::ACCENT);

    // Brand logo
    UIHelper::Label(20, 16, "FOOTBALL 24/7", 19, UI::ACCENT_DARK);

    // Screen title
    float tw = UIHelper::MeasureText(title, 18);
    UIHelper::Label((W - tw) / 2.0f, 18.0f, title, 18, UI::TEXT);

    // User info badge
    std::string info = "NV: " + app.session.getUsername();
    float iw = UIHelper::MeasureText(info.c_str(), 14);
    float badgeX = W - iw - 130.0f;
    DrawRectangleRounded({badgeX, 12, iw + 20, 32}, 0.5f, 6, {219, 234, 254, 255});
    DrawRectangleRoundedLines({badgeX, 12, iw + 20, 32}, 0.5f, 6, {147, 197, 253, 255});
    UIHelper::Label(badgeX + 10, 20, info.c_str(), 14, UI::PRIMARY_BLUE);

    // Logout button
    if (UIHelper::SecondaryButton({(float)W - 95.0f, 14.0f, 80.0f, 28.0f}, "Thoát", 12))
    {
        app.session.logout();
        app.goTo(Screen::LOGIN);
    }
}

static bool StaffBackButton(AppState& app)
{
    bool b = UIHelper::SecondaryButton({16, 68, 110, 32}, "< Quay lại", 13);
    if (b) app.goBack();
    return b;
}

static bool checkStaffAccess(AppState& app)
{
    if (!app.session.isLoggedIn() ||
        (!app.session.isStaff() && !app.session.isAdmin()))
    {
        app.session.logout();
        app.goTo(Screen::LOGIN);
        return false;
    }
    return true;
}

template<typename Container>
static int nextId(const Container& v)
{
    int mx = 0;
    for (const auto& x : v) if (x.getId() > mx) mx = x.getId();
    return mx + 1;
}

void DrawStaffDashboard(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "BẢNG ĐIỀU KHIỂN NHÂN VIÊN");

    float sx = 24, sy = 76, sw = (float)(W - 48) / 4.0f, sh = 74;
    UIHelper::StatCard({sx, sy, sw - 12, sh}, "SÂN BÓNG", std::to_string(app.qlSan.getDanhSach().size()).c_str(), "Sẵn sàng hoạt động", UI::ACCENT);
    UIHelper::StatCard({sx + sw, sy, sw - 12, sh}, "ĐẶT SÂN", std::to_string(app.qlDS.getDanhSach().size()).c_str(), "Tổng lượt đăng ký", UI::PRIMARY_BLUE);
    UIHelper::StatCard({sx + sw * 2, sy, sw - 12, sh}, "KHÁCH HÀNG", std::to_string(app.qlKH.getDanhSach().size()).c_str(), "Hội viên tích lũy", UI::TIER_GOLD);
    UIHelper::StatCard({sx + sw * 3, sy, sw - 12, sh}, "HÓA ĐƠN", std::to_string(app.qlHD.getDanhSach().size()).c_str(), "Phiếu thu tiền", {124, 58, 237, 255});

    struct Item { const char* label; Screen dest; bool highlight; };
    Item items[] = {
        { "QUẢN LÝ SÂN BÓNG",    Screen::STAFF_FIELDS,    false },
        { "QUẢN LÝ KHÁCH HÀNG",  Screen::STAFF_CUSTOMERS, false },
        { "DANH SÁCH ĐẶT SÂN",   Screen::STAFF_BOOKINGS,  false },
        { "LỊCH LƯỚI THEO GIỜ",  Screen::STAFF_GRID,      true  },
        { "QUẢN LÝ HÓA ĐƠN",     Screen::STAFF_INVOICES,  false },
        { "DỊCH VỤ & GIẢI KHÁT", Screen::STAFF_SERVICES,  false },
    };
    int n = (int)(sizeof(items)/sizeof(items[0]));

    float btnW = 280, btnH = 72, gapX = 30, gapY = 18;
    float startX = (W - (btnW * 2 + gapX)) / 2.0f;
    float startY = 180.0f;

    for (int i = 0; i < n; ++i)
    {
        int col = i % 2, row = i / 2;
        Rectangle r = { startX + col*(btnW+gapX), startY + row*(btnH+gapY), btnW, btnH };
        Color bg = items[i].highlight ? UI::ACCENT : UI::SURFACE;
        Color hov = items[i].highlight ? UI::ACCENT_HOVER : UI::SURFACE_HOVER;
        Color fgc = items[i].highlight ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button(r, items[i].label, bg, hov, fgc, 15))
            app.goTo(items[i].dest);
    }

    float logY = startY + 3*(btnH+gapY) + 16;
    if (UIHelper::DangerButton({(W - 240) / 2.0f, logY, 240, 42}, "ĐĂNG XUẤT", 14))
    {
        app.session.logout();
        app.saveAll();
        app.goTo(Screen::LOGIN);
    }
}

static float sfScrollY = 0;
static std::string sfMsg;

void DrawStaffFields(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Quản lý Sân bóng");
    StaffBackButton(app);

    if (UIHelper::Button({(float)(W - 150), 64, 130, 32}, "+ Thêm sân", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 14))
    {
        app.selectedSanId   = -1;
        app.formEditMode    = false;
        sfMsg = "";
        app.goTo(Screen::STAFF_FIELD_FORM);
    }

    if (!sfMsg.empty())
    {
        Color mc = (sfMsg.find("thanh cong") != std::string::npos || sfMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({20, 100, (float)(W-40), 30}, sfMsg.c_str(), mc, 13);
    }

    float listY = sfMsg.empty() ? 102.0f : 136.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 80;
    const auto& fields = app.qlSan.getDanhSach();
    float sfMaxScroll = static_cast<float>(fields.size()) * cardH - listH;
    if (sfMaxScroll < 0.0f) sfMaxScroll = 0.0f;
    sfScrollY -= GetMouseWheelMove() * 20;
    if (sfScrollY < 0.0f) sfScrollY = 0.0f;
    if (sfScrollY > sfMaxScroll) sfScrollY = sfMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - sfScrollY;
    for (const auto& sanPtr : fields)
    {
        const SanBong& sb = *sanPtr;
        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);

        std::string title = "Mã: #" + std::to_string(sb.getId()) + "  " + sb.getTenSan();
        UIHelper::Label(36, y+10, title.c_str(), 15, UI::ACCENT);
        UIHelper::Label(36, y+32, ("Loại sân: " + sb.getLoaiSan()).c_str(), 13, UI::TEXT);
        char heSo[48]; snprintf(heSo, sizeof(heSo), "Hệ số giá: x%.1f", sb.getHeSoGia());
        UIHelper::Label(36, y+50, heSo, 12, UI::TEXT_MUTED);

        UIHelper::StatusBadge((float)(W-220), y+10, sb.getTrangThai() ? "Hoạt động" : "Tạm dừng", 12);

        if (UIHelper::SecondaryButton({(float)(W-170), y+40, 70, 28}, "Sửa", 13))
        {
            app.selectedSanId = sb.getId();
            app.formEditMode  = true;
            sfMsg = "";
            app.goTo(Screen::STAFF_FIELD_FORM);
        }

        std::string toggleLbl = sb.getTrangThai() ? "Khóa" : "Mở";
        Color toggleBg = sb.getTrangThai() ? UI::DANGER : UI::ACCENT;
        if (UIHelper::Button({(float)(W-92), y+40, 68, 28}, toggleLbl.c_str(), toggleBg, toggleBg, UI::TEXT_DARK, 13))
        {
            bool ok = app.qlSan.capNhatTrangThai(sb.getId(), !sb.getTrangThai());
            if (ok) { app.saveAll(); sfMsg = "Cập nhật trạng thái sân thành công."; }
            else    { sfMsg = "Cập nhật trạng thái thất bại."; }
        }

        y += cardH;
    }
    UIHelper::EndClip();

    if (fields.empty())
        UIHelper::Label(30, (float)(H/2), "Chưa có sân bóng nào.", 15, UI::TEXT_MUTED);
}

static TextBox ffName, ffLoai;
static std::string ffMsg;
static bool ffInit = false;
static int ffLoadedId = -2;
static bool ffLoadedEdit = false;

static void initFieldForm(AppState& app)
{
    if (ffInit && ffLoadedId == app.selectedSanId && ffLoadedEdit == app.formEditMode) return;
    ffName = ffLoai = TextBox{};
    ffMsg  = "";
    if (app.formEditMode && app.selectedSanId > 0)
    {
        const SanBong* sb = app.qlSan.timTheoId(app.selectedSanId);
        if (sb)
        {
            ffName.text = sb->getTenSan();
            ffLoai.text = std::to_string(sb->getSoNguoi());
        }
    }
    ffInit       = true;
    ffLoadedId   = app.selectedSanId;
    ffLoadedEdit = app.formEditMode;
}

void DrawStaffFieldForm(AppState& app)
{
    if (!checkStaffAccess(app)) return;
    initFieldForm(app);

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, app.formEditMode ? "Sửa thông tin sân" : "Thêm sân bóng mới");
    if (StaffBackButton(app)) { ffInit = false; sfMsg = ""; return; }

    float cardW = 460, cy = 100;
    float cx = (W - cardW) / 2.0f;
    UIHelper::Panel({cx, cy, cardW, 340}, UI::SURFACE, 0.05f);

    float fy = cy + 20;
    UIHelper::Label(cx+24, fy, "Tên sân:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, ffName, "Ví dụ: Sân 1");
    fy += 68;
    UIHelper::Label(cx+24, fy, "Loại sân (5 / 7 / 11 người):", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, ffLoai, "5");
    fy += 68;
    UIHelper::Label(cx+24, fy, "Giá = giá theo từng giờ x hệ số (5:x1.0  7:x1.5  11:x2.5)", 12, UI::TEXT_MUTED);
    fy += 30;

    if (!ffMsg.empty())
    {
        Color mc = (ffMsg.find("thanh cong") != std::string::npos || ffMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx+24, fy, cardW-48, 32}, ffMsg.c_str(), mc, 13);
    }
    fy += 42;

    if (UIHelper::Button({cx+24, fy, 200, 44}, app.formEditMode ? "LƯU THAY ĐỔI" : "THÊM SÂN"))
    {
        ffMsg = "";
        if (ffName.text.empty()) { ffMsg = "Tên sân không được để trống."; return; }

        bool ok = false;
        if (app.formEditMode)
        {
            ok = app.qlSan.suaSan(app.selectedSanId, ffName.text, ffLoai.text);
            ffMsg = ok ? "Cập nhật sân thành công!" : "Cập nhật thất bại (tên trùng hoặc loại sân sai).";
        }
        else
        {
            if (ffLoai.text != "5" && ffLoai.text != "7" && ffLoai.text != "11")
            {
                ffMsg = "Loại sân chỉ nhận 5, 7 hoặc 11.";
            }
            else
            {
                SanBong* sanMoi = taoSanBongTho(app.qlSan.sinhIdMoi(), ffName.text, ffLoai.text);
                ok = app.qlSan.themSan(sanMoi);
                if (!ok) delete sanMoi;
                ffMsg = ok ? "Thêm sân thành công!" : "Thêm sân thất bại (tên sân bị trùng).";
            }
        }
        if (ok)
        {
            app.saveAll();
            if (!app.formEditMode) ffName = ffLoai = TextBox{};
        }
    }
    if (UIHelper::SecondaryButton({cx+242, fy, 170, 44}, "HỦY"))
    {
        ffInit = false; sfMsg = (ffMsg.find("thanh cong") != std::string::npos || ffMsg.find("thành công") != std::string::npos) ? ffMsg : "";
        ffMsg = "";
        app.goTo(Screen::STAFF_FIELDS);
    }
}

static float scScrollY = 0;
static std::string scSearch, scMsg;
static TextBox scSearchBox;

void DrawStaffCustomers(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Quản lý Khách hàng");
    StaffBackButton(app);

    UIHelper::DrawTextBox({136, 68, (float)(W-434), 32}, scSearchBox, "Tìm kiếm tên / sđt / email...");
    scSearch = scSearchBox.text;

    static int scSortMode = 0;
    if (UIHelper::Button({(float)(W-290), 68, 120, 32}, scSortMode == 0 ? "Sắp xếp: A-Z" : "Điểm: Cao -> Thấp", UI::PANEL, UI::SURFACE, UI::ACCENT, 11))
    {
        scSortMode = (scSortMode + 1) % 2;
    }

    if (UIHelper::Button({(float)(W-160), 68, 140, 32}, "+ Thêm KH", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 13))
    {
        app.selectedKhachHangId = -1;
        app.formEditMode = false;
        scMsg = "";
        app.goTo(Screen::STAFF_CUSTOMER_FORM);
    }

    if (!scMsg.empty())
        UIHelper::Message({20, 108, (float)(W-40), 30}, scMsg.c_str(), UI::ACCENT_DARK, 13);

    float listY = scMsg.empty() ? 108.0f : 144.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 92;

    DanhSach<const KhachHang*> khList;
    for (const KhachHang& kh : app.qlKH.getDanhSach())
    {
        if (!scSearch.empty())
        {
            Chuoi key = Chuoi(scSearch).chuThuong();
            bool nameMatch  = kh.getHoTen().chuThuong().chua(key);
            bool sdtMatch   = kh.getSoDienThoai().chua(key);
            bool emailMatch = kh.getEmail().chuThuong().chua(key);
            if (!nameMatch && !sdtMatch && !emailMatch) continue;
        }
        khList.them(&kh);
    }

    ThuatToan::sapXep(khList, [](const KhachHang* a, const KhachHang* b) {
        if (scSortMode == 1)
            return b->getDiemTichLuy() < a->getDiemTichLuy();
        return a->getHoTen() < b->getHoTen();
    });

    float scMaxScroll = static_cast<float>(khList.size()) * cardH - listH;
    if (scMaxScroll < 0.0f) scMaxScroll = 0.0f;
    scScrollY -= GetMouseWheelMove() * 18;
    if (scScrollY < 0.0f) scScrollY = 0.0f;
    if (scScrollY > scMaxScroll) scScrollY = scMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - scScrollY;

    for (const KhachHang* khPtr : khList)
    {
        const KhachHang& kh = *khPtr;
        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);

        UIHelper::Label(36, y+8, ("Mã: #" + std::to_string(kh.getId()) + "  " + kh.getHoTen()).c_str(), 15, UI::ACCENT);
        UIHelper::Label(36, y+28, ("SĐT: " + kh.getSoDienThoai() + "   Email: " + kh.getEmail()).c_str(), 13, UI::TEXT);
        std::string tierStr = "Hạng: " + std::string(kh.getTenHang().c_str()) +
                              " (Giảm " + std::to_string(static_cast<int>(kh.getTyLeGiamGia() * 100)) + "%)   |   Điểm tích lũy: " +
                              std::to_string(kh.getDiemTichLuy()) + " điểm";
        UIHelper::Label(36, y+48, tierStr.c_str(), 12, UI::TEXT_MUTED);

        if (UIHelper::SecondaryButton({(float)(W-100), y+30, 76, 28}, "Sửa", 13))
        {
            app.selectedKhachHangId = kh.getId();
            app.formEditMode = true;
            scMsg = "";
            app.goTo(Screen::STAFF_CUSTOMER_FORM);
        }
        y += cardH;
    }
    UIHelper::EndClip();

    if (app.qlKH.getDanhSach().empty())
        UIHelper::Label(30, (float)(H/2), "Chưa có khách hàng nào.", 15, UI::TEXT_MUTED);
}

static TextBox cfName, cfPhone, cfEmail;
static std::string cfMsg;
static bool cfInit = false;
static int cfLoadedId = -2;
static bool cfLoadedEdit = false;

static void initCustomerForm(AppState& app)
{
    if (cfInit && cfLoadedId == app.selectedKhachHangId && cfLoadedEdit == app.formEditMode) return;
    cfName = cfPhone = cfEmail = TextBox{};
    cfMsg  = "";
    if (app.formEditMode && app.selectedKhachHangId > 0)
    {
        const KhachHang* kh = app.qlKH.timTheoId(app.selectedKhachHangId);
        if (kh)
        {
            cfName.text  = kh->getHoTen();
            cfPhone.text = kh->getSoDienThoai();
            cfEmail.text = kh->getEmail();
        }
    }
    cfInit       = true;
    cfLoadedId   = app.selectedKhachHangId;
    cfLoadedEdit = app.formEditMode;
}

void DrawStaffCustomerForm(AppState& app)
{
    if (!checkStaffAccess(app)) return;
    initCustomerForm(app);

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, app.formEditMode ? "Sửa khách hàng" : "Thêm khách hàng mới");
    if (StaffBackButton(app)) { cfInit = false; return; }

    float cardW = 460, cy = 100;
    float cx = (W - cardW) / 2.0f;
    UIHelper::Panel({cx, cy, cardW, 360}, UI::SURFACE, 0.05f);

    float fy = cy + 20;
    auto field = [&](const char* lbl, TextBox& tb, const char* ph) {
        UIHelper::Label(cx+24, fy, lbl, 13, UI::TEXT_MUTED);
        UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, tb, ph);
        fy += 68;
    };
    field("Họ tên:", cfName, "Nguyễn Văn A");
    field("Số điện thoại:", cfPhone, "09xxxxxxxx");
    field("Email:", cfEmail, "email@example.com");

    if (!cfMsg.empty())
    {
        Color mc = (cfMsg.find("thanh cong") != std::string::npos || cfMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx+24, fy, cardW-48, 32}, cfMsg.c_str(), mc, 13);
    }
    fy += 42;

    if (UIHelper::Button({cx+24, fy, 200, 44}, app.formEditMode ? "LƯU THAY ĐỔI" : "THÊM KHÁCH HÀNG"))
    {
        cfMsg = "";
        auto trimStr = [](const std::string& raw) {
            size_t a = 0;
            while (a < raw.size() && (raw[a] == ' ' || raw[a] == '\t')) ++a;
            size_t b = raw.size();
            while (b > a && (raw[b - 1] == ' ' || raw[b - 1] == '\t')) --b;
            return raw.substr(a, b - a);
        };
        std::string name  = trimStr(cfName.text);
        std::string phone = trimStr(cfPhone.text);
        std::string email = trimStr(cfEmail.text);

        if (name.empty())  { cfMsg = "Họ tên không được để trống."; return; }
        if (!Validator::hoTenHopLe(name)) { cfMsg = "Họ tên không hợp lệ (không chứa dấu phẩy)."; return; }
        if (phone.empty()) { cfMsg = "Số điện thoại không được để trống."; return; }
        if (!Validator::soDienThoaiHopLe(phone)) { cfMsg = "SĐT không hợp lệ (cần 9-15 chữ số)."; return; }
        if (email.empty()) { cfMsg = "Email không được để trống."; return; }
        if (!Validator::emailHopLe(email)) { cfMsg = "Email không hợp lệ (VD: ten@gmail.com)."; return; }

        const KhachHang* dupSdt = app.qlKH.timTheoSoDienThoai(phone);
        if (dupSdt && (!app.formEditMode || dupSdt->getId() != app.selectedKhachHangId))
        {
            cfMsg = "Số điện thoại đã tồn tại.";
            return;
        }
        const KhachHang* dupEmail = app.qlKH.timTheoEmail(email);
        if (dupEmail && (!app.formEditMode || dupEmail->getId() != app.selectedKhachHangId))
        {
            cfMsg = "Email đã tồn tại.";
            return;
        }

        if (app.formEditMode)
        {
            bool ok = app.qlKH.suaKhachHang(app.selectedKhachHangId, name, phone, email);
            if (ok)
            {
                cfName.text = name;
                cfPhone.text = phone;
                cfEmail.text = email;
                app.saveAll();
                cfMsg = "Cập nhật khách hàng thành công!";
            }
            else
            {
                cfMsg = "Cập nhật thất bại.";
            }
        }
        else
        {
            int newId = app.qlKH.sinhIdMoi();
            KhachHang kh(newId, name, phone, email);
            bool ok = app.qlKH.themKhachHang(kh);
            if (ok)
            {
                app.saveAll();
                cfName = cfPhone = cfEmail = TextBox{};
                cfMsg = "Thêm khách hàng thành công! Mã: #" + std::to_string(newId);
            }
            else
            {
                cfMsg = "Thêm khách hàng thất bại (kiểm tra lại SĐT/Email).";
            }
        }
    }
    if (UIHelper::SecondaryButton({cx+242, fy, 170, 44}, "HỦY"))
    {
        cfInit = false;
        app.goTo(Screen::STAFF_CUSTOMERS);
    }
}

static bool staffLaDonXuyenDem(const DatSan& ds)
{
    int bd = BoDatSan::phanTichGio(ds.getGioBatDau());
    int kt = BoDatSan::phanTichGio(ds.getGioKetThuc());
    return (bd >= 0 && kt >= 0 && kt < bd);
}

static std::string staffDinhDangThoiGian(const DatSan& ds)
{
    std::string kq = std::string(ds.getNgay().c_str()) + "  "
                   + ds.getGioBatDau().c_str() + " - " + ds.getGioKetThuc().c_str();
    if (staffLaDonXuyenDem(ds)) kq += " (+1 ngày)";
    return kq;
}

static float sbScrollY = 0;
static TextBox sbSearchBox;
static std::string sbSearch, sbMsg;
static int sbCancelId = -1;

void DrawStaffBookings(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Quản lý Đặt sân");
    StaffBackButton(app);

    UIHelper::DrawTextBox({136, 68, (float)(W-586), 32}, sbSearchBox, "Tìm ID / khách hàng / sân / trạng thái...");
    sbSearch = sbSearchBox.text;

    static bool sbOnlyUnpaid = false;
    if (UIHelper::Button({(float)(W-442), 68, 140, 32},
                         sbOnlyUnpaid ? "Chưa thanh toán" : "Lọc: Tất cả",
                         sbOnlyUnpaid ? UI::WARNING : UI::PANEL,
                         sbOnlyUnpaid ? Color{234, 138, 12, 255} : UI::SURFACE_HOVER,
                         sbOnlyUnpaid ? UI::TEXT_DARK : UI::TEXT, 11))
    {
        sbOnlyUnpaid = !sbOnlyUnpaid;
        sbScrollY = 0.0f;
    }

    static int sbSortMode = 0;
    const char* sbSortLabel = (sbSortMode == 0) ? "TG: Mới nhất"
                            : (sbSortMode == 1) ? "TG: Cũ nhất"
                            : (sbSortMode == 2) ? "Tiền: Giảm dần"
                            : "Tiền: Tăng dần";
    if (UIHelper::Button({(float)(W-294), 68, 130, 32}, sbSortLabel, UI::PANEL, UI::SURFACE, UI::ACCENT, 11))
    {
        sbSortMode = (sbSortMode + 1) % 4;
    }

    if (UIHelper::Button({(float)(W-156), 68, 136, 32}, "+ Tạo đặt sân", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 12))
    {
        app.formEditMode = false;
        sbMsg = "";
        app.goTo(Screen::STAFF_BOOKING_FORM);
    }

    if (!sbMsg.empty())
    {
        Color mc = (sbMsg.find("thanh cong") != std::string::npos || sbMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({20, 108, (float)(W-40), 30}, sbMsg.c_str(), mc, 13);
    }

    float listY = sbMsg.empty() ? 108.0f : 144.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 96;

    DanhSach<const DatSan*> dsList;
    for (const DatSan& ds : app.qlDS.getDanhSach())
    {
        if (sbOnlyUnpaid)
        {
            if (ds.getTrangThai() == "CANCELLED") continue;
            const HoaDon* hdCheck = app.qlHD.timTheoMaDatSan(ds.getId());
            if (hdCheck && hdCheck->getTrangThai() == "PAID") continue;
        }
        if (!sbSearch.empty())
        {
            const KhachHang* kh = app.qlKH.timTheoId(ds.getMaKhachHang());
            const SanBong* sb   = app.qlSan.timTheoId(ds.getMaSan());
            bool idM = std::to_string(ds.getId()).find(sbSearch) != std::string::npos;
            bool khM = std::to_string(ds.getMaKhachHang()).find(sbSearch) != std::string::npos;
            bool khNameM = kh && kh->getHoTen().chua(sbSearch.c_str());
            bool sbNameM = sb && sb->getTenSan().chua(sbSearch.c_str());
            bool ttM = ds.getTrangThai().chua(sbSearch.c_str());
            if (!idM && !khM && !khNameM && !sbNameM && !ttM) continue;
        }
        dsList.them(&ds);
    }

    auto timeKey = [](const DatSan* ds) -> std::string {
        std::string ngayStr = ds->getNgay().c_str();
        if (ngayStr.find('/') != std::string::npos)
        {
            try
            {
                ngayStr = Ngay::tuChuoi(ds->getNgay()).sangChuoi(true).c_str();
            }
            catch (...) {}
        }
        return ngayStr + " " + ds->getGioBatDau().c_str();
    };

    ThuatToan::sapXep(dsList, [&](const DatSan* a, const DatSan* b) {
        if (sbSortMode == 0)
        {
            std::string ka = timeKey(a), kb = timeKey(b);
            if (ka != kb) return kb < ka;
            return b->getId() < a->getId();
        }
        if (sbSortMode == 1)
        {
            std::string ka = timeKey(a), kb = timeKey(b);
            if (ka != kb) return ka < kb;
            return a->getId() < b->getId();
        }
        if (sbSortMode == 2) return b->getTongTien() < a->getTongTien();
        return a->getTongTien() < b->getTongTien();
    });

    float sbMaxScroll = static_cast<float>(dsList.size()) * cardH - listH;
    if (sbMaxScroll < 0.0f) sbMaxScroll = 0.0f;
    sbScrollY -= GetMouseWheelMove() * 20;
    if (sbScrollY < 0.0f) sbScrollY = 0.0f;
    if (sbScrollY > sbMaxScroll) sbScrollY = sbMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - sbScrollY;

    for (const DatSan* dsPtr : dsList)
    {
        const DatSan& ds = *dsPtr;

        const SanBong* sb    = app.qlSan.timTheoId(ds.getMaSan());
        const KhachHang* kh  = app.qlKH.timTheoId(ds.getMaKhachHang());

        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);

        UIHelper::Label(36, y+8, ("Mã: #" + std::to_string(ds.getId())
                         + "  " + (kh ? kh->getHoTen() : "?")).c_str(), 15, UI::ACCENT);
        UIHelper::Label(36, y+28, ("Sân: " + (sb ? sb->getTenSan() : "?")).c_str(), 13, UI::TEXT);
        UIHelper::Label(36, y+46, staffDinhDangThoiGian(ds).c_str(), 13, UI::TEXT_MUTED);
        UIHelper::Label(36, y+64, ("Tiền: " + UIHelper::FormatVND(ds.getTongTien())).c_str(), 13, UI::TEXT);

        UIHelper::StatusBadge((float)(W-200), y+8, ds.getTrangThai().c_str(), 12);

        const HoaDon* existHD = app.qlHD.timTheoMaDatSan(ds.getId());
        bool confirmingCancel = (ds.getTrangThai() == "BOOKED" && sbCancelId == ds.getId());

        if (!confirmingCancel)
        {
            if (!existHD && ds.getTrangThai() != "CANCELLED")
            {
                if (UIHelper::Button({(float)(W-200), y+50, 90, 28}, "Tạo HĐ", UI::ACCENT_DARK, UI::ACCENT, UI::TEXT_DARK, 12))
                {
                    int hdId = nextId(app.qlHD.getDanhSach());
                    bool ok  = app.qlHD.taoHoaDon(hdId, ds.getId());
                    if (ok) { app.saveAll(); sbMsg = "Tạo hóa đơn thành công! Mã: #" + std::to_string(hdId); }
                    else    { sbMsg = "Tạo hóa đơn thất bại."; }
                }
            }
            else if (existHD)
            {
                if (UIHelper::SecondaryButton({(float)(W-200), y+50, 90, 28}, "Xem HĐ", 12))
                {
                    app.selectedHoaDonId = existHD->getId();
                    app.goTo(Screen::STAFF_INVOICE_DETAIL);
                }
            }

            if (ds.getTrangThai() == "BOOKED")
            {
                if (UIHelper::DangerButton({(float)(W-104), y+50, 80, 28}, "Hủy ĐS", 12))
                    sbCancelId = ds.getId();
            }
        }
        else
        {
            const char* q = "Xác nhận hủy?";
            float qw = UIHelper::MeasureText(q, 12);
            UIHelper::Label((float)(W - 184) - qw, y + 52, q, 12, UI::WARNING);
            if (UIHelper::DangerButton({(float)(W - 174), y + 48, 64, 28}, "CÓ", 12))
            {
                bool ok = app.qlDS.huyDatSan(ds.getId());
                if (ok) { app.saveAll(); sbMsg = "Hủy đặt sân thành công."; }
                else    { sbMsg = "Hủy đặt sân thất bại."; }
                sbCancelId = -1;
            }
            if (UIHelper::SecondaryButton({(float)(W - 104), y + 48, 80, 28}, "KHÔNG", 12))
                sbCancelId = -1;
        }

        y += cardH;
    }
    UIHelper::EndClip();

    if (app.qlDS.getDanhSach().empty())
        UIHelper::Label(30, (float)(H/2), "Chưa có đặt sân nào.", 15, UI::TEXT_MUTED);
    else if (dsList.empty())
        UIHelper::Label(30, (float)(H/2), "Không tìm thấy đặt sân phù hợp.", 15, UI::TEXT_MUTED);
}

static TextBox bfDate;
static TextBox bfStartTimeBox;
static TextBox bfHoursBox;
static int bfKhId = -1, bfSanId = -1;
static int bfKhPage = 0;
static int bfStartMin = 18 * 60;
static int bfDurationMin = 120;
static bool bfEarlyMorning = false;
static std::string bfMsg;
static bool bfMsgSuccess = false;
static bool bfInit = false;
static BangBam<int, int> bfSvcQty;
static bool bfShowServices = false;
static float bfSvcScrollY = 0.0f;

static std::string staffFormatPhut(int phut)
{
    int p = ((phut % 1440) + 1440) % 1440;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d", p / 60, p % 60);
    return buf;
}

static std::string staffCongMotNgay(const std::string& ngayStr)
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

static std::string staffGetDateOffsetStr(int dayOffset)
{
    time_t t = time(nullptr) + dayOffset * 86400;
    tm* now = localtime(&t);
    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d",
             now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);
    return buf;
}

static std::string staffFormatHours(int durationMin)
{
    double hours = static_cast<double>(durationMin) / 60.0;
    char buf[32];
    snprintf(buf, sizeof(buf), "%.2f", hours);
    std::string s = buf;
    while (!s.empty() && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s.empty() ? "0" : s;
}

static void syncStaffTimeBoxes()
{
    bfStartTimeBox.text = staffFormatPhut(bfStartMin);
    bfStartTimeBox.cursorPos = -1;
    bfStartTimeBox.selectAll = false;
    bfStartTimeBox.scrollX = 0.0f;
    bfHoursBox.text = staffFormatHours(bfDurationMin);
    bfHoursBox.cursorPos = -1;
    bfHoursBox.selectAll = false;
    bfHoursBox.scrollX = 0.0f;
}

static std::string staffTrimSpaces(const std::string& raw)
{
    size_t start = 0;
    while (start < raw.size() && (raw[start] == ' ' || raw[start] == '\t')) ++start;
    size_t end = raw.size();
    while (end > start && (raw[end - 1] == ' ' || raw[end - 1] == '\t')) --end;
    return raw.substr(start, end - start);
}

static bool staffParseStartMin(const std::string& raw, int& outMin)
{
    std::string s = staffTrimSpaces(raw);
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

static bool staffParseHoursToMin(const std::string& raw, int& outDurationMin)
{
    std::string s = staffTrimSpaces(raw);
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

static void resetBF()
{
    bfDate = TextBox{};
    bfDate.text = staffGetDateOffsetStr(0);
    bfStartTimeBox = TextBox{};
    bfStartTimeBox.maxLen = 8;
    bfHoursBox = TextBox{};
    bfHoursBox.maxLen = 8;
    bfKhId = bfSanId = -1;
    bfKhPage = 0;
    bfStartMin = 18 * 60;
    bfDurationMin = 120;
    bfEarlyMorning = false;
    syncStaffTimeBoxes();
    bfMsg  = "";
    bfMsgSuccess = false;
    bfSvcQty = BangBam<int, int>{};
    bfShowServices = false;
    bfSvcScrollY = 0.0f;
    bfInit = true;
}

void DrawStaffBookingForm(AppState& app)
{
    if (!checkStaffAccess(app)) return;
    if (!bfInit) resetBF();

    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Tạo đặt sân");
    if (StaffBackButton(app)) { resetBF(); return; }

    if (bfKhId < 0 && !app.qlKH.getDanhSach().empty())
        bfKhId = app.qlKH.getDanhSach().front().getId();
    if (bfSanId < 0 && !app.qlSan.getDanhSach().empty())
        bfSanId = app.qlSan.getDanhSach().front()->getId();

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    const float totalW = 1232.0f; // 470 + 16 + 746
    float lx = (static_cast<float>(W) - totalW) / 2.0f;
    if (lx < 24.0f) lx = 24.0f;
    float ly = 110.0f, lw = 470.0f;
    float lh = (H > 720) ? static_cast<float>(H - 125) : 595.0f;
    UIHelper::Panel({lx, ly, lw, lh}, UI::SURFACE, 0.05f);

    float curY = ly + 14.0f;

    UIHelper::Label(lx + 20.0f, curY, "1. CHỌN KHÁCH HÀNG:", 14, UI::ACCENT);
    const auto& khList = app.qlKH.getDanhSach();
    int totalKh = khList.kichThuoc();
    int totalPages = (totalKh + 5) / 6;
    if (totalPages < 1) totalPages = 1;
    if (bfKhPage >= totalPages) bfKhPage = totalPages - 1;
    if (bfKhPage < 0) bfKhPage = 0;

    if (totalPages > 1)
    {
        if (UIHelper::SecondaryButton({lx + lw - 114.0f, curY - 2.0f, 26.0f, 22.0f}, "<", 11))
        {
            if (bfKhPage > 0) --bfKhPage;
        }
        std::string pgStr = std::to_string(bfKhPage + 1) + "/" + std::to_string(totalPages);
        float pgW = UIHelper::MeasureText(pgStr.c_str(), 11);
        UIHelper::Label(lx + lw - 88.0f + (42.0f - pgW) * 0.5f, curY + 1.0f, pgStr.c_str(), 11, UI::TEXT_MUTED);
        if (UIHelper::SecondaryButton({lx + lw - 46.0f, curY - 2.0f, 26.0f, 22.0f}, ">", 11))
        {
            if (bfKhPage < totalPages - 1) ++bfKhPage;
        }
    }

    curY += 24.0f;
    Color unselHover = {214, 240, 228, 255};
    int totalSvcCount = 0;
    double totalSvcPrice = 0.0;
    for (const DichVu& dv : app.qlDV.getDanhSach())
    {
        int* qp = bfSvcQty.tim(dv.getId());
        if (qp && *qp > 0)
        {
            totalSvcCount += *qp;
            totalSvcPrice += dv.getDonGia() * (*qp);
        }
    }
    float bx = lx + 20.0f;
    int khCol = 0;
    int startIdx = bfKhPage * 6;
    int endIdx = (startIdx + 6 < totalKh) ? (startIdx + 6) : totalKh;
    for (int idx = startIdx; idx < endIdx; ++idx)
    {
        const KhachHang& kh = khList[idx];
        bool sel = (bfKhId == kh.getId());
        Color bg  = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fgc = sel ? UI::TEXT_DARK : UI::TEXT;
        std::string lbl = kh.getHoTen();
        if (UIHelper::Button({bx, curY, 138.0f, 32.0f}, lbl.c_str(), bg, hov, fgc, 12))
        {
            bfKhId = kh.getId();
            bfMsg = "";
        }
        bx += 146.0f;
        if (++khCol == 3) { khCol = 0; bx = lx + 20.0f; curY += 36.0f; }
    }
    if (khCol > 0) curY += 36.0f;
    curY += 8.0f;

    UIHelper::Label(lx + 20.0f, curY, "2. CHỌN SÂN BÓNG:", 14, UI::ACCENT);
    curY += 24.0f;
    bx = lx + 20.0f;
    int sanCol = 0;
    for (const auto& sanPtr : app.qlSan.getDanhSach())
    {
        const SanBong& sb = *sanPtr;
        if (!sb.getTrangThai()) continue;
        bool sel = (bfSanId == sb.getId());
        Color bg  = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fgc = sel ? UI::TEXT_DARK : UI::TEXT;
        std::string lbl = sb.getTenSan() + " (" + sb.getLoaiSan() + ")";
        if (UIHelper::Button({bx, curY, 211.0f, 32.0f}, lbl.c_str(), bg, hov, fgc, 12))
        {
            bfSanId = sb.getId();
            bfMsg = "";
        }
        bx += 219.0f;
        if (++sanCol == 2) { sanCol = 0; bx = lx + 20.0f; curY += 36.0f; }
    }
    if (sanCol > 0) curY += 36.0f;
    curY += 8.0f;

    UIHelper::Label(lx + 20.0f, curY, "3. CHỌN NGÀY ĐÁ:", 14, UI::ACCENT);
    std::string svcBtnLbl = bfShowServices
        ? "Chọn giờ"
        : (totalSvcCount > 0 ? ("Dịch vụ (" + std::to_string(totalSvcCount) + ")") : "+ Dịch vụ");
    bool svcActive = bfShowServices || (totalSvcCount > 0);
    if (UIHelper::Button({lx + lw - 148.0f, curY - 3.0f, 128.0f, 26.0f}, svcBtnLbl.c_str(),
                         svcActive ? UI::ACCENT : UI::PANEL,
                         svcActive ? UI::ACCENT_HOVER : unselHover,
                         svcActive ? UI::TEXT_DARK : UI::TEXT, 11))
    {
        bfShowServices = !bfShowServices;
    }
    curY += 24.0f;
    std::string t0 = staffGetDateOffsetStr(0);
    std::string t1 = staffGetDateOffsetStr(1);
    std::string t2 = staffGetDateOffsetStr(2);

    float dbx = lx + 20.0f;
    auto quickDateBtn = [&](const char* label, const std::string& dVal, float btnW) {
        bool sel = (bfDate.text == dVal);
        Color bg = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fg = sel ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button({dbx, curY, btnW, 30.0f}, label, bg, hov, fg, 12))
        {
            bfDate.text = dVal;
            bfMsg = "";
        }
        dbx += btnW + 8.0f;
    };
    quickDateBtn("Hôm nay", t0, 138.0f);
    quickDateBtn("Ngày mai", t1, 138.0f);
    quickDateBtn("Hôm sau", t2, 138.0f);
    curY += 36.0f;

    std::string prevStartText = bfStartTimeBox.text;
    std::string prevHoursText = bfHoursBox.text;

    UIHelper::Label(lx + 20.0f, curY, "Ngày (YYYY-MM-DD):", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 20.0f, curY + 21.0f, 178.0f, 34.0f}, bfDate, "YYYY-MM-DD");

    UIHelper::Label(lx + 206.0f, curY, "Giờ bắt đầu:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 206.0f, curY + 21.0f, 124.0f, 34.0f}, bfStartTimeBox, "18:00");

    UIHelper::Label(lx + 338.0f, curY, "Số tiếng:", 12, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({lx + 338.0f, curY + 21.0f, 112.0f, 34.0f}, bfHoursBox, "2");

    curY += 62.0f;

    if (bfStartTimeBox.text != prevStartText)
    {
        bfMsg = "";
        int parsedStart = 0;
        if (staffParseStartMin(bfStartTimeBox.text, parsedStart))
        {
            if (parsedStart < 6 * 60) bfEarlyMorning = true;
            bfStartMin = parsedStart;
        }
    }
    if (bfHoursBox.text != prevHoursText)
    {
        bfMsg = "";
        int parsedDur = 0;
        if (staffParseHoursToMin(bfHoursBox.text, parsedDur))
        {
            bfDurationMin = parsedDur;
        }
    }

    UIHelper::Divider(lx + 16.0f, curY, lw - 32.0f);
    curY += 10.0f;

    int parsedStartCheck = 0;
    int parsedDurCheck = 0;
    bool startValid = staffParseStartMin(bfStartTimeBox.text, parsedStartCheck);
    bool hoursValid = staffParseHoursToMin(bfHoursBox.text, parsedDurCheck);
    bool timeValid  = startValid && hoursValid;

    bool dateValid = BoDatSan::ngayHopLe(bfDate.text);
    std::string actualDate = (dateValid && bfStartMin >= 1440) ? staffCongMotNgay(bfDate.text) : bfDate.text;
    int actualStartMin = (bfStartMin >= 1440) ? (bfStartMin - 1440) : bfStartMin;
    int actualEndMin   = actualStartMin + bfDurationMin;

    std::string sStart = staffFormatPhut(actualStartMin);
    std::string sEnd   = staffFormatPhut(actualEndMin);
    bool isXuyenDem    = (actualEndMin > 1440);

    std::string timeStr = timeValid
        ? ("Khung giờ: " + sStart + " - " + sEnd
           + (isXuyenDem ? " (+1 ngày)" : "")
           + " (" + staffFormatHours(bfDurationMin) + " giờ)")
        : "Khung giờ: ---";
    if (timeValid && bfStartMin >= 1440 && dateValid)
        timeStr = "Ngày " + actualDate + " | " + sStart + " - " + sEnd + " (" + staffFormatHours(bfDurationMin) + " giờ)";
    UIHelper::Label(lx + 20.0f, curY, timeStr.c_str(), 14, UI::TEXT);
    curY += 24.0f;

    double price = timeValid ? app.qlDS.tinhTienTheoGioChoKhach(bfSanId, bfKhId, sStart, sEnd) : -1.0;
    bool avail   = dateValid && timeValid && app.qlDS.kiemTraSanTrong(bfSanId, actualDate, sStart, sEnd);

    if (totalSvcPrice > 0.0)
    {
        std::string tienStr = "Tạm tính: " + (price >= 0 ? UIHelper::FormatVND(price + totalSvcPrice) : "---")
                            + " (DV: " + UIHelper::FormatVND(totalSvcPrice) + ")";
        UIHelper::Label(lx + 20.0f, curY, tienStr.c_str(), 13, UI::WARNING);
    }
    else
    {
        std::string tienStr = "Tiền sân: " + (price >= 0 ? UIHelper::FormatVND(price) : "---");
        UIHelper::Label(lx + 20.0f, curY, tienStr.c_str(), 15, UI::WARNING);
    }
    curY += 24.0f;

    if (!dateValid)
        UIHelper::Label(lx + 20.0f, curY, "Vui lòng nhập ngày hợp lệ!", 13, UI::DANGER);
    else if (!startValid)
        UIHelper::Label(lx + 20.0f, curY, "Giờ bắt đầu không hợp lệ (VD: 18:00)!", 13, UI::DANGER);
    else if (!hoursValid)
        UIHelper::Label(lx + 20.0f, curY, "Số tiếng không hợp lệ (> 0 và < 24)!", 13, UI::DANGER);
    else if (avail)
        UIHelper::Label(lx + 20.0f, curY, "Sân còn trống trong khung giờ này", 13, UI::ACCENT);
    else
        UIHelper::Label(lx + 20.0f, curY, "Bị trùng lịch với đơn đặt khác!", 13, UI::DANGER);
    curY += 30.0f;

    if (!bfMsg.empty())
    {
        UIHelper::Message({lx + 20.0f, curY, lw - 40.0f, 32.0f}, bfMsg.c_str(),
                          bfMsgSuccess ? UI::ACCENT_DARK : UI::DANGER, 13);
        curY += 38.0f;
    }

    if (bfMsgSuccess)
    {
        if (UIHelper::Button({lx + 20.0f, curY, 205.0f, 42.0f}, "XEM DANH SÁCH", UI::ACCENT_DARK, UI::ACCENT, UI::TEXT, 13))
        {
            resetBF();
            app.goTo(Screen::STAFF_BOOKINGS);
            return;
        }
        if (UIHelper::SecondaryButton({lx + 235.0f, curY, 205.0f, 42.0f}, "TẠO ĐƠN KHÁC", 13))
        {
            bfMsg = "";
            bfMsgSuccess = false;
        }
    }
    else
    {
        bool canBook = (bfKhId > 0) && (bfSanId > 0) && avail && dateValid && timeValid && (price > 0);
        if (UIHelper::Button({lx + 20.0f, curY, 215.0f, 42.0f}, "TẠO ĐẶT SÂN",
                             canBook ? UI::ACCENT : UI::PANEL, UI::ACCENT_HOVER,
                             canBook ? UI::TEXT_DARK : UI::TEXT_MUTED, 13))
        {
            if (bfKhId < 0)  { bfMsg = "Vui lòng chọn khách hàng."; bfMsgSuccess = false; }
            else if (bfSanId < 0) { bfMsg = "Vui lòng chọn sân."; bfMsgSuccess = false; }
            else if (!dateValid) { bfMsg = "Ngày không hợp lệ."; bfMsgSuccess = false; }
            else if (!startValid) { bfMsg = "Giờ bắt đầu không hợp lệ (VD: 18:00)."; bfMsgSuccess = false; }
            else if (!hoursValid) { bfMsg = "Số tiếng không hợp lệ (> 0 và < 24)."; bfMsgSuccess = false; }
            else if (!avail) { bfMsg = "Khung giờ này đã bị trùng lịch!"; bfMsgSuccess = false; }
            else
            {
                int newId = app.qlDS.taoDatSan(bfSanId, bfKhId, actualDate, sStart, sEnd);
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
                                int* qp = bfSvcQty.tim(dv.getId());
                                if (qp && *qp > 0)
                                    app.qlHD.themDichVuVaoHoaDon(hdId, dv.getId(), *qp);
                            }
                        }
                        bfSvcQty = BangBam<int, int>{};
                        bfShowServices = false;
                        bfSvcScrollY = 0.0f;
                    }
                    app.saveAll();
                    bfMsg = "Đặt sân thành công! Mã đơn: #" + std::to_string(newId)
                          + (hdId > 0 ? (" (HĐ #" + std::to_string(hdId) + ")") : "");
                    bfMsgSuccess = true;
                }
                else
                {
                    bfMsg = "Đặt sân thất bại: trùng lịch hoặc dữ liệu sai.";
                    bfMsgSuccess = false;
                }
            }
        }
        if (UIHelper::SecondaryButton({lx + 245.0f, curY, 195.0f, 42.0f}, "< QUAY LẠI", 13))
        {
            resetBF();
            app.goBack();
            return;
        }
    }

    float rx = lx + lw + 16.0f, ry = ly, rw = 746.0f, rh = lh;
    UIHelper::Panel({rx, ry, rw, rh}, UI::SURFACE, 0.05f);

    if (bfShowServices)
    {
        UIHelper::Label(rx + 20.0f, ry + 14.0f, "CHỌN DỊCH VỤ ĐI KÈM:", 15, UI::ACCENT);
        if (UIHelper::SecondaryButton({rx + rw - 200.0f, ry + 10.0f, 180.0f, 28.0f}, "< Quay lại chọn giờ", 11))
        {
            bfShowServices = false;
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
                bfSvcQty = BangBam<int, int>{};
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
        bfSvcScrollY -= GetMouseWheelMove() * 22.0f;
        if (bfSvcScrollY < 0.0f) bfSvcScrollY = 0.0f;
        if (bfSvcScrollY > maxScroll) bfSvcScrollY = maxScroll;

        UIHelper::BeginClip({listX, listY, listW, listH});
        for (int i = 0; i < dvList.size(); ++i)
        {
            const DichVu& dv = dvList[i];
            int col = i % 2;
            int row = i / 2;
            float cx = listX + col * (colW + 12.0f);
            float cy = listY + row * rowStep - bfSvcScrollY;

            int* qp = bfSvcQty.tim(dv.getId());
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
                if (qty > 0) bfSvcQty[dv.getId()] = qty - 1;
            }
            std::string qStr = std::to_string(qty);
            float qw = UIHelper::MeasureText(qStr.c_str(), 13);
            UIHelper::Label(stX + 30.0f + (34.0f - qw) * 0.5f, stY + 6.0f, qStr.c_str(), 13,
                            (qty > 0) ? UI::ACCENT_DARK : UI::TEXT_MUTED);
            if (UIHelper::Button({stX + 64.0f, stY, 30.0f, 30.0f}, "+", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 14))
            {
                if (qty < 99) bfSvcQty[dv.getId()] = qty + 1;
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
            bfShowServices = false;
        }
        return;
    }

    UIHelper::Label(rx + 20.0f, ry + 14.0f, "CHỌN KHUNG GIỜ (30 PHÚT / Ô):", 15, UI::ACCENT);

    const char* modeLbl = bfEarlyMorning ? "Khung: 00:00 - 24:00 (Đổi)" : "Khung: 06:00 - 06:00 +1 (Đổi)";
    if (UIHelper::SecondaryButton({rx + 496.0f, ry + 10.0f, 230.0f, 28.0f}, modeLbl, 11))
    {
        bfEarlyMorning = !bfEarlyMorning;
        bfStartMin = bfEarlyMorning ? 0 : (18 * 60);
        syncStaffTimeBoxes();
        bfMsg = "";
    }

    UIHelper::Label(rx + 20.0f, ry + 46.0f, "Thời lượng:", 13, UI::TEXT_MUTED);
    int durations[] = {30, 60, 90, 120, 150, 180};
    const char* durLabels[] = {"30 phút", "60p (1h)", "90p (1.5h)", "120p (2h)", "150p (2.5h)", "180p (3h)"};
    float dx = rx + 116.0f;
    for (int i = 0; i < 6; ++i)
    {
        bool sel = (bfDurationMin == durations[i]);
        Color bg = sel ? UI::ACCENT : UI::PANEL;
        Color hov = sel ? UI::ACCENT_HOVER : unselHover;
        Color fg = sel ? UI::TEXT_DARK : UI::TEXT;
        if (UIHelper::Button({dx, ry + 42.0f, 95.0f, 28.0f}, durLabels[i], bg, hov, fg, 11))
        {
            bfDurationMin = durations[i];
            syncStaffTimeBoxes();
            bfMsg = "";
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
    int baseMin = bfEarlyMorning ? 0 : (6 * 60);
    std::string nextDateStr = dateValid ? staffCongMotNgay(bfDate.text) : "";

    for (int i = 0; i < 48; ++i)
    {
        int p = baseMin + i * 30;
        int col = i / 12;
        int row = i % 12;

        float slotX = rx + 20.0f + col * 178.0f;
        float slotY = gy + row * 38.0f;

        bool nextDaySlot = (p >= 1440);
        const std::string& checkDate = nextDaySlot ? nextDateStr : bfDate.text;

        std::string slotStart = staffFormatPhut(p);
        std::string slotEnd   = staffFormatPhut(p + 30);

        bool daDat = false;
        if (bfSanId > 0 && dateValid)
        {
            daDat = !app.qlDS.kiemTraSanTrong(bfSanId, checkDate, slotStart, slotEnd);
        }

        bool dangChon = timeValid && (p < bfStartMin + bfDurationMin) && ((p + 30) > bfStartMin);
        std::string suffix = nextDaySlot ? "*" : "";

        if (daDat)
        {
            std::string lbl = slotStart + suffix + " (Đã đặt)";
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 {254, 226, 226, 255}, {252, 165, 165, 255}, UI::DANGER, 11))
            {
                bfMsg = "Khung giờ " + slotStart + " - " + slotEnd + (nextDaySlot ? " (+1 ngày)" : "") + " đã có người đặt trước!";
                bfMsgSuccess = false;
            }
        }
        else if (dangChon)
        {
            std::string lbl = slotStart + suffix + " - " + slotEnd + suffix;
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 11))
            {
                bfStartMin = p;
                syncStaffTimeBoxes();
                bfMsg = "";
            }
        }
        else
        {
            std::string lbl = slotStart + suffix + " - " + slotEnd + suffix;
            if (UIHelper::Button({slotX, slotY, 170.0f, 33.0f}, lbl.c_str(),
                                 UI::PANEL, unselHover, UI::TEXT, 11))
            {
                if (p > bfStartMin && p <= bfStartMin + 300)
                {
                    bfDurationMin = (p + 30) - bfStartMin;
                }
                else
                {
                    bfStartMin = p;
                }
                syncStaffTimeBoxes();
                bfMsg = "";
            }
        }
    }
}

static float siScrollY = 0;
static std::string siMsg;

void DrawStaffInvoices(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Quản lý Hóa đơn");
    StaffBackButton(app);

    if (!siMsg.empty())
        UIHelper::Message({20, 100, (float)(W-40), 30}, siMsg.c_str(), UI::ACCENT_DARK, 13);

    float listY = siMsg.empty() ? 100.0f : 136.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 88;
    float siMaxScroll = static_cast<float>(app.qlHD.getDanhSach().size()) * cardH - listH;
    if (siMaxScroll < 0.0f) siMaxScroll = 0.0f;
    siScrollY -= GetMouseWheelMove() * 20;
    if (siScrollY < 0.0f) siScrollY = 0.0f;
    if (siScrollY > siMaxScroll) siScrollY = siMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - siScrollY;

    DanhSach<const HoaDon*> hdList;
    for (const HoaDon& hd : app.qlHD.getDanhSach())
        hdList.them(&hd);
    ThuatToan::sapXep(hdList, [](const HoaDon* a, const HoaDon* b) {
        return b->getId() < a->getId();
    });

    for (const HoaDon* hdPtr : hdList)
    {
        const HoaDon& hd = *hdPtr;
        const DatSan* ds = app.qlDS.timTheoId(hd.getMaDatSan());
        const KhachHang* kh = ds ? app.qlKH.timTheoId(ds->getMaKhachHang()) : nullptr;

        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);

        std::string title = "Hóa đơn #" + std::to_string(hd.getId())
                          + "  |  Đặt sân #" + std::to_string(hd.getMaDatSan())
                          + "  |  " + (kh ? kh->getHoTen() : "?");
        UIHelper::Label(36, y+8, title.c_str(), 14, UI::ACCENT);

        std::string amounts = "Sân: " + UIHelper::FormatVND(hd.getTienSan())
                            + "  DV: " + UIHelper::FormatVND(hd.getTienDichVu())
                            + "  Tổng: " + UIHelper::FormatVND(hd.getTongTien());
        UIHelper::Label(36, y+28, amounts.c_str(), 13, UI::TEXT);

        if (ds)
            UIHelper::Label(36, y+46, staffDinhDangThoiGian(*ds).c_str(), 12, UI::TEXT_MUTED);

        UIHelper::StatusBadge((float)(W-190), y+8, hd.getTrangThai().c_str(), 12);

        if (UIHelper::SecondaryButton({(float)(W-150), y+46, 126, 28}, "Chi tiết / Thanh toán", 11))
        {
            app.selectedHoaDonId = hd.getId();
            siMsg = "";
            app.goTo(Screen::STAFF_INVOICE_DETAIL);
        }
        y += cardH;
    }
    UIHelper::EndClip();

    if (app.qlHD.getDanhSach().empty())
        UIHelper::Label(30, (float)(H/2), "Chưa có hóa đơn nào.", 15, UI::TEXT_MUTED);
}

static TextBox idSvcId, idSvcQty, payDate;
static std::string idMsg;
static bool idInit = false;
static int idLoadedHoaDonId = -2;

static void resetIdForm()
{
    idSvcId = idSvcQty = payDate = TextBox{};
    payDate.text = Ngay::homNay().sangChuoi(true).c_str();
    idMsg   = "";
    idInit  = true;
}

void DrawStaffInvoiceDetail(AppState& app)
{
    if (!checkStaffAccess(app)) return;
    if (!idInit || idLoadedHoaDonId != app.selectedHoaDonId)
    {
        resetIdForm();
        idLoadedHoaDonId = app.selectedHoaDonId;
    }

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Chi tiết Hóa đơn");
    if (StaffBackButton(app)) { idInit = false; idMsg = ""; return; }

    HoaDon* hd = app.qlHD.timTheoId(app.selectedHoaDonId);
    if (!hd)
    {
        UIHelper::Label(30, 100, "Không tìm thấy hóa đơn.", 15, UI::DANGER);
        return;
    }

    const DatSan* ds = app.qlDS.timTheoId(hd->getMaDatSan());
    const SanBong* sb = ds ? app.qlSan.timTheoId(ds->getMaSan()) : nullptr;
    const KhachHang* kh = ds ? app.qlKH.timTheoId(ds->getMaKhachHang()) : nullptr;

    float lx = 24, fy = 100;
    float panW = (float)(W/2 - 34);

    UIHelper::Panel({lx, fy, panW, (float)(H - fy - 10)}, UI::SURFACE, 0.04f);

    float px = lx + 16;
    float py = fy + 14;
    auto rowI = [&](const char* l, const std::string& v, Color vc = UI::TEXT){
        UIHelper::Label(px, py, l, 13, UI::TEXT_MUTED);
        UIHelper::Label(px + 160, py, v.c_str(), 13, vc);
        py += 24;
    };

    rowI("Hóa đơn #:", std::to_string(hd->getId()));
    rowI("Đặt sân #:", std::to_string(hd->getMaDatSan()));
    rowI("Khách hàng:", kh ? kh->getHoTen() : "?");
    rowI("Sân:", sb ? sb->getTenSan() : "?");
    if (ds) rowI("Thời gian:", staffDinhDangThoiGian(*ds));
    UIHelper::Divider(px, py, panW - 32); py += 10;
    rowI("Tiền sân:", UIHelper::FormatVND(hd->getTienSan()));

    float svcValX = px + 160.0f;
    for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
    {
        const DichVu* dv = app.qlDV.timTheoId(ct.getMaDichVu());
        std::string line = (dv ? dv->getTenDichVu() : "?") + "  x" + std::to_string(ct.getSoLuong());
        float needed = px + UIHelper::MeasureText(line.c_str(), 13) + 20.0f;
        if (needed > svcValX) svcValX = needed;
    }
    float maxValX = px + panW - 140.0f;
    if (svcValX > maxValX) svcValX = maxValX;

    for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
    {
        const DichVu* dv = app.qlDV.timTheoId(ct.getMaDichVu());
        std::string line = (dv ? dv->getTenDichVu() : "?") + "  x" + std::to_string(ct.getSoLuong());
        double sub = dv ? dv->getDonGia() * ct.getSoLuong() : 0;
        std::string subStr = UIHelper::FormatVND(sub);
        float subW = UIHelper::MeasureText(subStr.c_str(), 13);
        float vx = svcValX;
        if (vx + subW > px + panW - 32.0f) vx = px + panW - 32.0f - subW;
        UIHelper::Label(px, py, line.c_str(), 13, UI::TEXT_MUTED);
        UIHelper::Label(vx, py, subStr.c_str(), 13, UI::TEXT);
        py += 24;
    }
    UIHelper::Divider(px, py, panW - 32); py += 10;
    rowI("Tổng cộng:", UIHelper::FormatVND(hd->getTongTien()), UI::ACCENT);
    rowI("Trạng thái:", hd->getTrangThai(),
         hd->getTrangThai() == "PAID" ? UI::ACCENT : UI::WARNING);
    if (!hd->getNgayThanhToan().empty())
        rowI("Ngày thanh toán:", hd->getNgayThanhToan());

    float rx = (float)(W/2 + 10);
    UIHelper::Panel({rx, (float)fy, panW, (float)(H - fy - 10)}, UI::SURFACE, 0.04f);

    float ry = (float)fy + 14;
    float rpx = rx + 16;

    if (!idMsg.empty())
    {
        Color mc = (idMsg.find("thanh cong") != std::string::npos || idMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({rpx, ry, panW-32, 30}, idMsg.c_str(), mc, 12);
    }
    ry += 38;

    if (hd->getTrangThai() == "UNPAID")
    {
        UIHelper::Label(rpx, ry, "Thêm dịch vụ:", 13, UI::TEXT_MUTED);
        ry += 22;

        float svcGap = 8.0f;
        float svcBtnW = (panW - 32.0f - svcGap) / 2.0f;
        float svcBtnH = 32.0f;
        int svcCol = 0;
        for (const DichVu& dv : app.qlDV.getDanhSach())
        {
            std::string dvLbl = dv.getTenDichVu() + " (" + UIHelper::FormatVND(dv.getDonGia()) + ")";
            float sx = rpx + svcCol * (svcBtnW + svcGap);
            if (UIHelper::Button({sx, ry, svcBtnW, svcBtnH}, dvLbl.c_str(), UI::PANEL, UI::DIVIDER, UI::TEXT, 12))
            {
                bool ok = app.qlHD.themDichVuVaoHoaDon(hd->getId(), dv.getId(), 1);
                if (ok) { app.saveAll(); idMsg = "Đã thêm " + dv.getTenDichVu() + "."; }
                else    { idMsg = "Thêm dịch vụ thất bại."; }
            }
            if (++svcCol == 2)
            {
                svcCol = 0;
                ry += 36;
            }
        }
        if (svcCol > 0) ry += 36;
        ry += 6;

        UIHelper::Divider(rpx, ry, panW-32); ry += 10;

        UIHelper::Label(rpx, ry, "Thanh toán:", 14, UI::TEXT);
        ry += 20;
        UIHelper::Label(rpx, ry, "Ngày (YYYY-MM-DD / DD/MM/YYYY):", 12, UI::TEXT_MUTED);
        UIHelper::DrawTextBox({rpx, ry+20, panW-32, 36}, payDate, "2026-11-13");
        ry += 64;

        if (UIHelper::Button({rpx, ry, panW-32, 44}, "XÁC NHẬN THANH TOÁN", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 14))
        {
            idMsg = "";
            if (payDate.text.empty())
            {
                idMsg = "Vui lòng nhập ngày thanh toán.";
            }
            else if (app.qlHD.thanhToan(hd->getId(), payDate.text))
            {
                app.saveAll();
                idMsg = "Thanh toán thành công! Đã tích điểm cho khách.";
                payDate = TextBox{};
            }
            else
            {
                idMsg = "Thanh toán thất bại (đã thanh toán, đơn hủy hoặc ngày sai).";
            }
        }
        ry += 54;
    }
    else
    {
        UIHelper::Label(rpx, ry, "Hóa đơn này đã được thanh toán.", 14, UI::ACCENT);
        ry += 30;
        UIHelper::Label(rpx, ry, ("Ngày: " + hd->getNgayThanhToan()).c_str(), 13, UI::TEXT_MUTED);
        ry += 40;
    }

    if (UIHelper::Button({rpx, ry, panW-32, 40}, "XUẤT HÓA ĐƠN (.TXT)", UI::PANEL, UI::SURFACE, UI::ACCENT, 13))
    {
        Chuoi path = Chuoi("export/hoadon_") + Chuoi::tuSo(hd->getId()) + ".txt";
        if (app.qlHD.xuatHoaDonRaFile(hd->getId(), path))
        {
            idMsg = (Chuoi("Đã xuất hóa đơn ra: ") + path).c_str();
        }
        else
        {
            idMsg = "Xuất hóa đơn thất bại!";
        }
    }
}

static float svcScrollY = 0;
static std::string svcMsg;

void DrawStaffServices(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "Quản lý Dịch vụ");
    StaffBackButton(app);

    if (UIHelper::Button({(float)(W-150), 64, 130, 30}, "+ Thêm DV", UI::ACCENT, UI::ACCENT_HOVER, UI::TEXT_DARK, 13))
    {
        app.selectedDichVuId = -1;
        app.formEditMode     = false;
        svcMsg = "";
        app.goTo(Screen::STAFF_SERVICE_FORM);
    }

    if (!svcMsg.empty())
    {
        Color mc = (svcMsg.find("thanh cong") != std::string::npos || svcMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({20, 100, (float)(W-40), 30}, svcMsg.c_str(), mc, 13);
    }

    float listY = svcMsg.empty() ? 100.0f : 136.0f;
    float listH = (float)(H - listY - 10);
    float cardH = 64;
    float svcMaxScroll = static_cast<float>(app.qlDV.getDanhSach().size()) * cardH - listH;
    if (svcMaxScroll < 0.0f) svcMaxScroll = 0.0f;
    svcScrollY -= GetMouseWheelMove() * 18;
    if (svcScrollY < 0.0f) svcScrollY = 0.0f;
    if (svcScrollY > svcMaxScroll) svcScrollY = svcMaxScroll;

    UIHelper::BeginClip({20, listY, (float)(W-40), listH});
    float y = listY - svcScrollY;

    for (const DichVu& dv : app.qlDV.getDanhSach())
    {
        UIHelper::Panel({20, y, (float)(W-40), cardH-4}, UI::SURFACE, 0.05f);
        UIHelper::Label(36, y+10, ("Mã: #" + std::to_string(dv.getId()) + "  " + dv.getTenDichVu()).c_str(), 14, UI::ACCENT);
        UIHelper::Label(36, y+30, ("Đơn giá: " + UIHelper::FormatVND(dv.getDonGia())).c_str(), 13, UI::TEXT);

        if (UIHelper::SecondaryButton({(float)(W-100), y+16, 76, 28}, "Sửa", 13))
        {
            app.selectedDichVuId = dv.getId();
            app.formEditMode     = true;
            svcMsg = "";
            app.goTo(Screen::STAFF_SERVICE_FORM);
        }
        y += cardH;
    }
    UIHelper::EndClip();

    if (app.qlDV.getDanhSach().empty())
        UIHelper::Label(30, (float)(H/2), "Chưa có dịch vụ nào.", 15, UI::TEXT_MUTED);
}

static TextBox svfName, svfGia;
static std::string svfMsg;
static bool svfInit = false;
static int svfLoadedId = -2;
static bool svfLoadedEdit = false;

static void initSvcForm(AppState& app)
{
    if (svfInit && svfLoadedId == app.selectedDichVuId && svfLoadedEdit == app.formEditMode) return;
    svfName = svfGia = TextBox{};
    svfMsg  = "";
    if (app.formEditMode && app.selectedDichVuId > 0)
    {
        const DichVu* dv = app.qlDV.timTheoId(app.selectedDichVuId);
        if (dv)
        {
            svfName.text = dv->getTenDichVu();
            char buf[32]; snprintf(buf, sizeof(buf), "%.0f", dv->getDonGia());
            svfGia.text  = buf;
        }
    }
    svfInit       = true;
    svfLoadedId   = app.selectedDichVuId;
    svfLoadedEdit = app.formEditMode;
}

void DrawStaffServiceForm(AppState& app)
{
    if (!checkStaffAccess(app)) return;
    initSvcForm(app);

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, app.formEditMode ? "Sửa dịch vụ" : "Thêm dịch vụ mới");
    if (StaffBackButton(app)) { svfInit = false; return; }

    float cardW = 420, cy = 110;
    float cx = (W - cardW) / 2.0f;
    UIHelper::Panel({cx, cy, cardW, 285}, UI::SURFACE, 0.05f);

    float fy = cy + 20;
    UIHelper::Label(cx+24, fy, "Tên dịch vụ:", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, svfName, "Ví dụ: Nước uống");
    fy += 68;
    UIHelper::Label(cx+24, fy, "Đơn giá (VND):", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cx+24, fy+22, cardW-48, 38}, svfGia, "10000");
    fy += 68;

    if (!svfMsg.empty())
    {
        Color mc = (svfMsg.find("thanh cong") != std::string::npos || svfMsg.find("thành công") != std::string::npos) ? UI::ACCENT_DARK : UI::DANGER;
        UIHelper::Message({cx+24, fy, cardW-48, 32}, svfMsg.c_str(), mc, 13);
    }
    fy += 42;

    if (UIHelper::Button({cx+24, fy, 190, 44}, app.formEditMode ? "LƯU THAY ĐỔI" : "THÊM DỊCH VỤ"))
    {
        svfMsg = "";
        if (svfName.text.empty()) { svfMsg = "Tên dịch vụ không được để trống."; return; }
        double gia = 0;
        try { gia = std::stod(svfGia.text); } catch(...) {}
        if (gia < 0) { svfMsg = "Đơn giá phải >= 0."; return; }

        bool ok = false;
        if (app.formEditMode)
        {
            ok = app.qlDV.suaDichVu(app.selectedDichVuId, svfName.text, gia);
            svfMsg = ok ? "Cập nhật dịch vụ thành công!" : "Cập nhật thất bại.";
        }
        else
        {
            int newId = nextId(app.qlDV.getDanhSach());
            ok = app.qlDV.themDichVu(DichVu(newId, svfName.text, gia));
            svfMsg = ok ? "Thêm dịch vụ thành công!" : "Mã trùng hoặc dữ liệu không hợp lệ.";
        }
        if (ok)
        {
            app.saveAll();
            if (!app.formEditMode) svfName = svfGia = TextBox{};
        }
    }
    if (UIHelper::SecondaryButton({cx+238, fy, 148, 44}, "HỦY"))
    {
        svfInit = false;
        app.goTo(Screen::STAFF_SERVICES);
    }
}

void DrawStaffGrid(AppState& app)
{
    if (!checkStaffAccess(app)) return;

    const int W = UIHelper::GetUIWidth();
    ClearBackground(UI::BG);
    DrawStaffHeader(app, "LỊCH SÂN DẠNG LƯỚI THEO GIỜ");
    StaffBackButton(app);

    static Ngay gridNgay = Ngay::homNay();

    // Thanh dieu khien ngay dang Floating Capsule Bar
    float ctrlY = 66;
    float barX = 140;
    DrawRectangleRounded({barX, ctrlY, 340, 36}, 0.5f, 8, UI::SURFACE);
    DrawRectangleRoundedLines({barX, ctrlY, 340, 36}, 0.5f, 8, UI::BORDER);

    if (UIHelper::Button({barX + 4, ctrlY + 3, 36, 30}, "<", UI::PANEL, UI::SURFACE_HOVER, UI::TEXT, 14))
    {
        gridNgay = gridNgay + (-1);
    }

    std::string ngayHienThi = std::string(gridNgay.sangChuoi().c_str());
    static const char* thuStr[] = {"Chủ Nhật", "Thứ 2", "Thứ 3", "Thứ 4", "Thứ 5", "Thứ 6", "Thứ 7"};
    ngayHienThi += " (" + std::string(thuStr[gridNgay.thuTrongTuan()]) + ")";
    float nw = UIHelper::MeasureText(ngayHienThi.c_str(), 14);
    UIHelper::Label(barX + (340 - nw) / 2.0f, ctrlY + 9, ngayHienThi.c_str(), 14, UI::ACCENT_DARK);

    if (UIHelper::Button({barX + 340 - 40, ctrlY + 3, 36, 30}, ">", UI::PANEL, UI::SURFACE_HOVER, UI::TEXT, 14))
    {
        gridNgay = gridNgay + 1;
    }

    if (UIHelper::SecondaryButton({barX + 355, ctrlY + 3, 90, 30}, "Hôm nay", 12))
    {
        gridNgay = Ngay::homNay();
    }

    static bool gridNightMode = false;
    const char* gridModeLbl = gridNightMode ? "Ca đêm (18h-06h+1)" : "Ca ngày (06h-22h)";
    if (UIHelper::Button({barX + 455, ctrlY + 3, 175, 30}, gridModeLbl,
                         gridNightMode ? UI::ACCENT : UI::PANEL, UI::ACCENT_HOVER,
                         gridNightMode ? UI::TEXT_DARK : UI::TEXT, 12))
    {
        gridNightMode = !gridNightMode;
    }

    // Chu thich trang thai dang pill
    float legX = (float)(W - 320);
    DrawRectangleRounded({legX, ctrlY + 4, 150, 28}, 0.5f, 6, {209, 250, 229, 255});
    DrawRectangleRoundedLines({legX, ctrlY + 4, 150, 28}, 0.5f, 6, {110, 231, 183, 255});
    UIHelper::Label(legX + 14, ctrlY + 9, "Trống (Đặt nhanh)", 12, UI::ACCENT_DARK);

    DrawRectangleRounded({legX + 160, ctrlY + 4, 120, 28}, 0.5f, 6, {254, 226, 226, 255});
    DrawRectangleRoundedLines({legX + 160, ctrlY + 4, 120, 28}, 0.5f, 6, {252, 165, 165, 255});
    UIHelper::Label(legX + 188, ctrlY + 9, "Đã có lịch", 12, UI::DANGER);

    // Bang luoi
    float tableX = 20;
    float tableY = 114;
    float nameColW = 210;
    int startHour = gridNightMode ? 18 : 6;
    int endHour = gridNightMode ? 30 : 22;
    int numHours = endHour - startHour;
    float slotW = (float)(W - tableX - nameColW - 20) / (float)numHours;
    float rowH = 48;

    // Dong tieu de gio
    UIHelper::Panel({tableX, tableY, (float)(W - 40), 32}, UI::PANEL, 0.08f);
    UIHelper::Label(tableX + 14, tableY + 8, "SÂN BÓNG", 12, UI::TEXT);

    for (int h = startHour; h < endHour; ++h)
    {
        float hx = tableX + nameColW + (h - startHour) * slotW;
        char hBuf[16];
        if (h < 24)
            std::snprintf(hBuf, sizeof(hBuf), "%02d:00", h);
        else
            std::snprintf(hBuf, sizeof(hBuf), "%02d:00*", h - 24);
        UIHelper::Label(hx + 3, tableY + 8, hBuf, 11, (h >= 24) ? UI::WARNING : UI::TEXT_MUTED);
    }

    float curY = tableY + 40;
    Vector2 mousePos = GetMousePosition();

    for (const auto* san : app.qlSan.getDanhSach())
    {
        if (!san) continue;

        UIHelper::Card({tableX, curY, nameColW - 6, rowH}, UI::SURFACE, 0.12f, UI::BORDER);
        UIHelper::BeginClip({tableX + 2, curY + 2, nameColW - 10, rowH - 4});
        int nameFont = (UIHelper::MeasureText(san->getTenSan().c_str(), 12) <= nameColW - 22.0f) ? 12 : 10;
        UIHelper::Label(tableX + 10, curY + 8, san->getTenSan().c_str(), nameFont, UI::TEXT);
        std::string sub = "Sức chứa: " + std::string(san->getLoaiSan().c_str()) + " người";
        UIHelper::Label(tableX + 10, curY + 27, sub.c_str(), 11, UI::TEXT_MUTED);
        UIHelper::EndClip();

        for (int h = startHour; h < endHour; ++h)
        {
            float sx = tableX + nameColW + (h - startHour) * slotW;
            Rectangle slotRect = {sx, curY, slotW - 3, rowH};

            bool isNextDay = (h >= 24);
            int realH = h % 24;
            Ngay checkNgay = isNextDay ? (gridNgay + 1) : gridNgay;

            char sStart[8], sEnd[8];
            std::snprintf(sStart, sizeof(sStart), "%02d:00", realH);
            std::snprintf(sEnd, sizeof(sEnd), "%02d:00", (realH + 1) % 24);

            bool trong = app.qlDS.kiemTraSanTrong(san->getId(), checkNgay.sangChuoi(), sStart, sEnd);
            bool hovered = CheckCollisionPointRec(mousePos, slotRect);

            if (trong)
            {
                Color fill = hovered ? UI::ACCENT : Color{236, 253, 245, 255};
                Color border = hovered ? UI::ACCENT_DARK : Color{167, 243, 208, 255};
                DrawRectangleRounded(slotRect, 0.15f, 4, fill);
                DrawRectangleRoundedLines(slotRect, 0.15f, 4, border);

                if (hovered)
                {
                    const char* txt = "+ ĐẶT";
                    float tw = UIHelper::MeasureText(txt, 11);
                    UIHelper::Label(sx + (slotW - tw) / 2.0f, curY + (rowH - 11) / 2.0f, txt, 11, UI::TEXT_DARK);

                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
                    {
                        bfSanId = san->getId();
                        bfDate.text = checkNgay.sangChuoi().c_str();
                        bfDate.cursorPos = -1;
                        bfDate.selectAll = false;
                        bfDate.scrollX = 0.0f;
                        bfStartMin = realH * 60;
                        bfDurationMin = 60;
                        bfEarlyMorning = (realH < 6);
                        bfStartTimeBox.maxLen = 8;
                        bfHoursBox.maxLen = 8;
                        syncStaffTimeBoxes();
                        bfMsg = "";
                        bfMsgSuccess = false;
                        bfSvcQty = BangBam<int, int>{};
                        bfShowServices = false;
                        bfSvcScrollY = 0.0f;
                        bfInit = true;
                        app.selectedDatSanId = -1;
                        app.formEditMode = false;
                        app.goTo(Screen::STAFF_BOOKING_FORM);
                    }
                }
            }
            else
            {
                Color fill = Color{254, 226, 226, 255};
                DrawRectangleRounded(slotRect, 0.15f, 4, fill);
                DrawRectangleRoundedLines(slotRect, 0.15f, 4, {252, 165, 165, 255});
                const char* txt = "ĐÃ ĐẶT";
                float tw = UIHelper::MeasureText(txt, 10);
                UIHelper::Label(sx + (slotW - tw) / 2.0f, curY + (rowH - 10) / 2.0f, txt, 10, UI::DANGER);
            }
        }
        curY += rowH + 6;
    }
}

