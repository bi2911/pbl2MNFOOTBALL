#pragma once

#include "ctdl/DanhSach.h"
#include "ctdl/Chuoi.h"
#include "TaiKhoan.h"
#include "KhachHang.h"
#include "QuanLyKhachHang.h"

class QuanLyTaiKhoan
{
public:
    using DanhSachTaiKhoan = DanhSach<TaiKhoan*>;

private:
    DanhSachTaiKhoan danhSachTaiKhoan;

    static Chuoi kiemTraUsername(const Chuoi& username);
    static Chuoi kiemTraPassword(const Chuoi& password);
    static Chuoi kiemTraHoTen(const Chuoi& hoTen);
    static Chuoi kiemTraSoDienThoai(const Chuoi& sdt);
    static Chuoi kiemTraEmail(const Chuoi& email);

public:
    QuanLyTaiKhoan() = default;

    // Rule of Three (quan ly mang con tro da hinh voi saoChep())
    QuanLyTaiKhoan(const QuanLyTaiKhoan& other);
    QuanLyTaiKhoan(QuanLyTaiKhoan&& other) noexcept;
    ~QuanLyTaiKhoan();
    QuanLyTaiKhoan& operator=(const QuanLyTaiKhoan& other);
    QuanLyTaiKhoan& operator=(QuanLyTaiKhoan&& other) noexcept;

    int sinhIdMoi() const;

    void themTaiKhoan(TaiKhoan* taiKhoan);
    bool xoaTaiKhoan(int id);

    TaiKhoan*       timTheoId(int id);
    const TaiKhoan* timTheoId(int id) const;

    TaiKhoan*       timTheoUsername(const Chuoi& username);
    const TaiKhoan* timTheoUsername(const Chuoi& username) const;

    bool usernameTonTai(const Chuoi& username) const;

    TaiKhoan* dangNhap(const Chuoi& username, const Chuoi& password);

    bool doiMatKhau(int id,
                    const Chuoi& matKhauCu,
                    const Chuoi& matKhauMoi,
                    const Chuoi& xacNhanMatKhauMoi,
                    bool requireOld = true);

    bool doiMatKhau(int id, const Chuoi& matKhauMoi);

    bool khoaTaiKhoan(int id);
    bool moKhoaTaiKhoan(int id);

    bool dangKyKhachHang(QuanLyKhachHang& qlKH,
                         const Chuoi& hoTen,
                         const Chuoi& sdt,
                         const Chuoi& email,
                         const Chuoi& username,
                         const Chuoi& password,
                         const Chuoi& xacNhan,
                         Chuoi& errMsg);

    bool taoTaiKhoanNhanVien(const Chuoi& username,
                             const Chuoi& password,
                             Chuoi& errMsg);

    void khoiTaoAdmin(const Chuoi& username = "admin",
                      const Chuoi& password = "admin123");

    void hienThiDanhSach() const;
    const DanhSachTaiKhoan& getDanhSach() const noexcept;
    DanhSachTaiKhoan& getDanhSach() noexcept;
};
