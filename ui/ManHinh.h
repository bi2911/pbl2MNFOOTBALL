#pragma once

struct AppState;

/**
 * @brief Lop co so truu tuong dai dien cho mot ManHinh trong ung dung (UI Screen).
 * Cung cap giao dien da hinh: phuong thuc thuan ao ve(AppState&).
 */
class ManHinh
{
public:
    virtual ~ManHinh() = default;
    virtual void ve(AppState& app) = 0;
};

/**
 * @brief Adapter Pattern: Cho phep chuyen doi cac ham ve UI co san dang
 * void (*)(AppState&) thanh doi tuong ManHinh da hinh.
 */
class ManHinhHam : public ManHinh
{
public:
    using HamVe = void (*)(AppState&);

private:
    HamVe hamVe;

public:
    explicit ManHinhHam(HamVe fn) : hamVe(fn) {}

    void ve(AppState& app) override
    {
        if (hamVe)
            hamVe(app);
    }
};

