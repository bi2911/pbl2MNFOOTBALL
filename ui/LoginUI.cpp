#include "LoginUI.h"
#include "UIHelper.h"
#include "raylib.h"
#include <string>

static TextBox loginUsername;
static TextBox loginPassword;
static std::string loginError;

static bool loginStateInit = false;

static void initLoginState()
{
    if (!loginStateInit)
    {
        loginPassword.masked = true;
        loginStateInit = true;
    }
}

static void resetLoginState()
{
    loginUsername = TextBox{};
    loginPassword = TextBox{};
    loginPassword.masked = true;
    loginError    = "";
    loginStateInit = true;
}

void DrawLoginScreen(AppState& app)
{
    initLoginState();

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);

    // Soft top light gradient
    DrawRectangleGradientV(0, 0, W, 220, {226, 244, 236, 255}, UI::BG);

    const char* logo = "MINI FOOTBALL 24/7";
    float tw = UIHelper::MeasureText(logo, 38);
    UIHelper::Label((W - tw) / 2.0f, 44.0f, logo, 38, UI::ACCENT_DARK);

    const char* sub = "Hệ thống quản lý đặt sân & thanh toán chuyên nghiệp";
    float sw = UIHelper::MeasureText(sub, 15);
    UIHelper::Label((W - sw) / 2.0f, 94.0f, sub, 15, UI::TEXT_MUTED);

    float cardW = 440, cardH = 370;
    float cardX = (W - cardW) / 2.0f;
    float cardY = (H - cardH) / 2.0f + 10;
    UIHelper::Card({cardX, cardY, cardW, cardH}, UI::SURFACE, 0.08f, UI::BORDER);

    UIHelper::Label(cardX + 30, cardY + 22, "ĐĂNG NHẬP HỆ THỐNG", 18, UI::TEXT);
    UIHelper::Divider(cardX + 24, cardY + 50, cardW - 48);

    UIHelper::Label(cardX + 30, cardY + 66, "Tên đăng nhập", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cardX + 30, cardY + 86, cardW - 60, 42},
                           loginUsername, "Nhập username...");

    UIHelper::Label(cardX + 30, cardY + 140, "Mật khẩu", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({cardX + 30, cardY + 160, cardW - 60, 42},
                           loginPassword, "Nhập mật khẩu...");

    if (!loginError.empty())
    {
        UIHelper::Message({cardX + 30, cardY + 212, cardW - 60, 32},
                           loginError.c_str(), UI::DANGER, 13);
    }

    float btnY = cardY + 256;

    bool doLogin = UIHelper::Button({cardX + 30, btnY, 180, 44}, "ĐĂNG NHẬP")
                   || IsKeyPressed(KEY_ENTER);

    bool doRegister = UIHelper::SecondaryButton({cardX + 230, btnY, 180, 44}, "ĐĂNG KÝ");

    bool doExit = UIHelper::DangerButton({cardX + 30, btnY + 54, cardW - 60, 36}, "THOÁT ỨNG DỤNG");

    if (doLogin)
    {
        loginError = "";
        TaiKhoan* tk = app.qlTK.dangNhap(loginUsername.text, loginPassword.text);
        if (tk == nullptr)
        {
            loginError = "Tên đăng nhập hoặc mật khẩu không đúng.";

            const TaiKhoan* check = app.qlTK.timTheoUsername(loginUsername.text);
            if (check && !check->getTrangThai())
                loginError = "Tài khoản đang bị khóa.";
        }
        else
        {
            app.session.login(*tk);
            resetLoginState();

            if (tk->getRole() == "CUSTOMER")
                app.goTo(Screen::CUSTOMER_DASHBOARD);
            else if (tk->getRole() == "ADMIN")
                app.goTo(Screen::ADMIN_DASHBOARD);
            else
                app.goTo(Screen::STAFF_DASHBOARD);
        }
    }

    if (doRegister)
    {
        resetLoginState();
        app.goTo(Screen::REGISTER);
    }

    if (doExit)
    {
        app.goTo(Screen::EXIT);
    }

    const char* footer = "Hệ thống quản lý sân bóng Football 24/7";
    float fw = UIHelper::MeasureText(footer, 13);
    UIHelper::Label((W - fw) / 2.0f, (float)(H - 26), footer, 13, UI::TEXT_MUTED);
}

static TextBox regName, regPhone, regEmail, regUser, regPass, regConfirm;
static std::string regError, regSuccess;
static bool regInit = false;

static void initRegState()
{
    if (!regInit)
    {
        regPass.masked    = true;
        regConfirm.masked = true;
        regInit = true;
    }
}

static void resetRegState()
{
    regName = regPhone = regEmail = regUser = regPass = regConfirm = TextBox{};
    regPass.masked    = true;
    regConfirm.masked = true;
    regError = regSuccess = "";
    regInit = true;
}

void DrawRegisterScreen(AppState& app)
{
    initRegState();

    const int W = UIHelper::GetUIWidth();
    const int H = UIHelper::GetUIHeight();

    ClearBackground(UI::BG);
    DrawRectangleGradientV(0, 0, W, 140, {226, 244, 236, 255}, UI::BG);

    const char* title = "ĐĂNG KÝ TÀI KHOẢN";
    float tw = UIHelper::MeasureText(title, 32);
    UIHelper::Label((W - tw) / 2.0f, 44.0f, title, 32, UI::ACCENT_DARK);

    float cardW = 500, cardH = 420;
    float cardX = (W - cardW) / 2.0f;
    float cardY = (H - cardH) / 2.0f;
    UIHelper::Panel({cardX, cardY, cardW, cardH}, UI::SURFACE, 0.05f);

    float col1 = cardX + 24;
    float col2 = cardX + cardW / 2 + 8;
    float cw   = cardW / 2 - 32;
    float row  = cardY + 24;
    float rowH = 74;

    UIHelper::Label(col1, row + 2, "Họ tên *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col1, row + 22, cw, 38}, regName, "Nguyễn Văn A...");
    UIHelper::Label(col2, row + 2, "Số điện thoại *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col2, row + 22, cw, 38}, regPhone, "09xxxxxxxx...");
    row += rowH;

    UIHelper::Label(col1, row + 2, "Email *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col1, row + 22, cw, 38}, regEmail, "email@example.com");
    UIHelper::Label(col2, row + 2, "Tên đăng nhập *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col2, row + 22, cw, 38}, regUser, "username...");
    row += rowH;

    UIHelper::Label(col1, row + 2, "Mật khẩu *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col1, row + 22, cw, 38}, regPass, "Tối thiểu 4 ký tự");
    UIHelper::Label(col2, row + 2, "Xác nhận mật khẩu *", 13, UI::TEXT_MUTED);
    UIHelper::DrawTextBox({col2, row + 22, cw, 38}, regConfirm, "Nhập lại...");
    row += rowH;

    UIHelper::Divider(cardX + 16, row + 2, cardW - 32);
    row += 14;

    if (!regError.empty())
        UIHelper::Message({cardX + 24, row, cardW - 48, 34}, regError.c_str(), UI::DANGER, 13);
    if (!regSuccess.empty())
        UIHelper::Message({cardX + 24, row, cardW - 48, 34}, regSuccess.c_str(), UI::ACCENT_DARK, 13);
    row += 44;

    bool doReg  = UIHelper::Button({cardX + 24, row, 200, 44}, "ĐĂNG KÝ");
    bool doBack = UIHelper::SecondaryButton({cardX + 248, row, 228, 44}, "QUAY LẠI ĐĂNG NHẬP");

    if (doReg)
    {
        regError   = "";
        regSuccess = "";
        Chuoi err;
        bool ok = app.qlTK.dangKyKhachHang(
            app.qlKH,
            regName.text,
            regPhone.text,
            regEmail.text,
            regUser.text,
            regPass.text,
            regConfirm.text,
            err);

        if (!ok)
        {
            regError = err.empty() ? "Đăng ký thất bại." : err.c_str();
        }
        else
        {
            app.saveAll();
            resetRegState();
            regSuccess = "Đăng ký thành công! Bạn có thể đăng nhập.";
        }
    }

    if (doBack)
    {
        resetRegState();
        app.goTo(Screen::LOGIN);
    }
}
