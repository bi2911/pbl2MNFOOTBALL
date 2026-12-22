#include "raylib.h"
#include "ui/AppState.h"
#include "ui/UIHelper.h"
#include "ui/QuanLyManHinh.h"

int main()
{
    AppState app;
    app.loadAll();

    if (app.qlSan.getDanhSach().empty())
    {
        app.qlSan.themSan(new San5Nguoi(1, "San 1 (5 nguoi)"));
        app.qlSan.themSan(new San7Nguoi(2, "San 2 (7 nguoi)"));
        app.qlSan.themSan(new San11Nguoi(3, "San 3 (11 nguoi)"));
        app.qlDV.themDichVu(DichVu(1, "Nuoc uong",  10000.0));
        app.qlDV.themDichVu(DichVu(2, "Bong da",    50000.0));
        app.qlDV.themDichVu(DichVu(3, "Ao thi dau", 30000.0));

        Chuoi err;
        app.qlTK.taoTaiKhoanNhanVien("staff", "staff123", err);
        app.saveAll();
    }

    // Khoi tao router quan ly cac man hinh da hinh (Polymorphic Screen Dispatcher)
    QuanLyManHinh boDieuHuong;
    boDieuHuong.dangKyMacDinh();

    const int W = 1280;
    const int H = 720;
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(W, H, "Football 24/7 - Quản lý sân bóng");
    SetWindowMinSize(1024, 600);

    int monitor = GetCurrentMonitor();
    int monW = GetMonitorWidth(monitor);
    int monH = GetMonitorHeight(monitor);
    if (monW > 0 && monH > 0)
    {
        int initW = static_cast<int>(monW * 0.85f);
        int initH = static_cast<int>(monH * 0.85f);
        if (initW < 1024) initW = (monW < 1024) ? monW : 1024;
        if (initH < 600)  initH = (monH < 600)  ? monH : 600;
        SetWindowSize(initW, initH);
        SetWindowPosition((monW - initW) / 2, (monH - initH) / 2);
    }
    MaximizeWindow();

    SetTargetFPS(60);

    UIHelper::LoadUIFont("assets/fonts/BeVietnamPro-Regular.ttf", 96);

    while (!WindowShouldClose() && app.currentScreen != Screen::EXIT)
    {
        if (IsKeyPressed(KEY_F11))
        {
            ToggleBorderlessWindowed();
        }

        BeginDrawing();
        ClearBackground(UI::BG);
        UIHelper::BeginScaledUI();
        boDieuHuong.ve(app.currentScreen, app);
        UIHelper::EndScaledUI();
        EndDrawing();
    }

    app.saveAll();
    UIHelper::UnloadUIFont();
    CloseWindow();
    return 0;
}
