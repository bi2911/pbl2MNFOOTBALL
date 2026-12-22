#pragma once

#include "ManHinh.h"
#include "Screen.h"
#include "ctdl/BangBam.h"
#include "ctdl/DanhSach.h"

/**
 * @brief Quan ly va dieu phoi hien thi cac man hinh (Screen Navigator / Router).
 * Su dung BangBam<int, ManHinh*> tu code de tra cuu man hinh O(1)
 * va quan ly bo nho con tro tho theo Rule of Three.
 */
class QuanLyManHinh
{
private:
    BangBam<int, ManHinh*> bangManHinh;
    DanhSach<ManHinh*> danhSachSoHuu;

public:
    QuanLyManHinh() = default;
    ~QuanLyManHinh();

    // Khong cho copy do so huu con tro tho doc quyen
    QuanLyManHinh(const QuanLyManHinh&) = delete;
    QuanLyManHinh& operator=(const QuanLyManHinh&) = delete;

    // Dang ky mot ManHinh do nguoi dung tao (so huu boi QuanLyManHinh)
    void dangKy(Screen loai, ManHinh* mh);

    // Dang ky thong qua ham ve (tu dong boc bang ManHinhHam)
    void dangKyHam(Screen loai, ManHinhHam::HamVe fn);

    // Ve man hinh tuong ung
    void ve(Screen loai, AppState& app);

    // Khoi tao va dang ky tat ca cac man hinh mac dinh cua ung dung
    void dangKyMacDinh();
};

