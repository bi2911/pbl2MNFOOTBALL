#include "QuanLyKhachHang.h"
#include <iostream>

bool QuanLyKhachHang::themKhachHang(const KhachHang& khachHang)
{
    if (tonTai(khachHang.getId()))
        return false;

    if (!Validator::hoTenHopLe(khachHang.getHoTen()) ||
        !Validator::soDienThoaiHopLe(khachHang.getSoDienThoai()) ||
        !Validator::emailHopLe(khachHang.getEmail()))
    {
        return false;
    }

    if (timTheoSoDienThoai(khachHang.getSoDienThoai()) != nullptr)
        return false;

    if (timTheoEmail(khachHang.getEmail()) != nullptr)
        return false;

    danhSach.them(khachHang);
    return true;
}

bool QuanLyKhachHang::xoaKhachHang(int id)
{
    return xoaTheoId(id);
}

bool QuanLyKhachHang::suaKhachHang(int id,
                                   const Chuoi& hoTen,
                                   const Chuoi& soDienThoai,
                                   const Chuoi& email)
{
    KhachHang* kh = timTheoId(id);
    if (!kh) return false;

    if (!Validator::hoTenHopLe(hoTen) ||
        !Validator::soDienThoaiHopLe(soDienThoai) ||
        !Validator::emailHopLe(email))
    {
        return false;
    }

    KhachHang* trungSdt = timTheoSoDienThoai(soDienThoai);
    if (trungSdt && trungSdt->getId() != id)
        return false;

    KhachHang* trungEmail = timTheoEmail(email);
    if (trungEmail && trungEmail->getId() != id)
        return false;

    kh->setHoTen(hoTen);
    kh->setSoDienThoai(soDienThoai);
    kh->setEmail(email);
    return true;
}

KhachHang* QuanLyKhachHang::timTheoHoTen(const Chuoi& hoTen)
{
    for (KhachHang& kh : danhSach)
    {
        if (kh.getHoTen() == hoTen)
            return &kh;
    }
    return nullptr;
}

const KhachHang* QuanLyKhachHang::timTheoHoTen(const Chuoi& hoTen) const
{
    for (const KhachHang& kh : danhSach)
    {
        if (kh.getHoTen() == hoTen)
            return &kh;
    }
    return nullptr;
}

KhachHang* QuanLyKhachHang::timTheoSoDienThoai(const Chuoi& soDienThoai)
{
    for (KhachHang& kh : danhSach)
    {
        if (kh.getSoDienThoai() == soDienThoai)
            return &kh;
    }
    return nullptr;
}

const KhachHang* QuanLyKhachHang::timTheoSoDienThoai(const Chuoi& soDienThoai) const
{
    for (const KhachHang& kh : danhSach)
    {
        if (kh.getSoDienThoai() == soDienThoai)
            return &kh;
    }
    return nullptr;
}

KhachHang* QuanLyKhachHang::timTheoEmail(const Chuoi& email)
{
    for (KhachHang& kh : danhSach)
    {
        if (kh.getEmail() == email)
            return &kh;
    }
    return nullptr;
}

const KhachHang* QuanLyKhachHang::timTheoEmail(const Chuoi& email) const
{
    for (const KhachHang& kh : danhSach)
    {
        if (kh.getEmail() == email)
            return &kh;
    }
    return nullptr;
}

bool QuanLyKhachHang::congDiemTichLuy(int id, double soTien)
{
    KhachHang* kh = timTheoId(id);
    if (!kh) return false;
    kh->congDiemTheoTien(soTien);
    return true;
}

void QuanLyKhachHang::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH KHACH HANG ---\n";
    for (const KhachHang& kh : danhSach)
    {
        std::cout << kh << "\n";
    }
}
