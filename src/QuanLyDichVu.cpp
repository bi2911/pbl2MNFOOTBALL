#include "QuanLyDichVu.h"
#include <iostream>

bool QuanLyDichVu::themDichVu(const DichVu& dichVu)
{
    if (tonTai(dichVu.getId()))
        return false;

    if (dichVu.getTenDichVu().rong() || dichVu.getDonGia() < 0)
        return false;

    if (timTheoTen(dichVu.getTenDichVu()) != nullptr)
        return false;

    danhSach.them(dichVu);
    return true;
}

bool QuanLyDichVu::xoaDichVu(int id)
{
    return xoaTheoId(id);
}

bool QuanLyDichVu::suaDichVu(int id, const Chuoi& tenDichVu, double donGia)
{
    DichVu* dv = timTheoId(id);
    if (!dv) return false;

    if (tenDichVu.rong() || donGia < 0)
        return false;

    DichVu* trung = timTheoTen(tenDichVu);
    if (trung && trung->getId() != id)
        return false;

    dv->setTenDichVu(tenDichVu);
    dv->setDonGia(donGia);
    return true;
}

DichVu* QuanLyDichVu::timTheoTen(const Chuoi& tenDichVu)
{
    for (DichVu& dv : danhSach)
    {
        if (dv.getTenDichVu() == tenDichVu)
            return &dv;
    }
    return nullptr;
}

const DichVu* QuanLyDichVu::timTheoTen(const Chuoi& tenDichVu) const
{
    for (const DichVu& dv : danhSach)
    {
        if (dv.getTenDichVu() == tenDichVu)
            return &dv;
    }
    return nullptr;
}

void QuanLyDichVu::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH DICH VU ---\n";
    for (const DichVu& dv : danhSach)
    {
        std::cout << dv << "\n";
    }
}
