#pragma once

#include "quanly/QuanLy.h"
#include "KhachHang.h"
#include "Validator.h"

class QuanLyKhachHang : public QuanLy<KhachHang>
{
public:
    QuanLyKhachHang() = default;

    bool themKhachHang(const KhachHang& khachHang);
    bool xoaKhachHang(int id);

    bool suaKhachHang(int id,
                      const Chuoi& hoTen,
                      const Chuoi& soDienThoai,
                      const Chuoi& email);

    KhachHang* timTheoHoTen(const Chuoi& hoTen);
    const KhachHang* timTheoHoTen(const Chuoi& hoTen) const;

    KhachHang* timTheoSoDienThoai(const Chuoi& soDienThoai);
    const KhachHang* timTheoSoDienThoai(const Chuoi& soDienThoai) const;

    KhachHang* timTheoEmail(const Chuoi& email);
    const KhachHang* timTheoEmail(const Chuoi& email) const;

    bool congDiemTichLuy(int id, double soTien);

    void hienThiDanhSach() const;
};
