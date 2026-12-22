#pragma once

#include "tienich/GioPhut.h"
#include "tienich/NgoaiLe.h"

class KhungGio
{
private:
    GioPhut batDau;
    GioPhut ketThuc;

public:
    KhungGio() : batDau(0), ketThuc(0) {}

    KhungGio(const GioPhut& bd, const GioPhut& kt)
        : batDau(bd), ketThuc(kt)
    {
        if (kt == bd)
            throw NgoaiLeDuLieu("Gio ket thuc khong duoc trung gio bat dau!");
    }

    KhungGio(const Chuoi& bdStr, const Chuoi& ktStr)
        : batDau(GioPhut::tuChuoi(bdStr)), ketThuc(GioPhut::tuChuoi(ktStr))
    {
        if (ketThuc == batDau)
            throw NgoaiLeDuLieu("Gio ket thuc khong duoc trung gio bat dau!");
    }

    const GioPhut& getBatDau() const noexcept { return batDau; }
    const GioPhut& getKetThuc() const noexcept { return ketThuc; }

    // Tra ve true neu khung gio keo dai qua 00:00 sang ngay hom sau (vd: 22:00 - 01:30)
    bool laXuyenDem() const noexcept
    {
        return ketThuc < batDau;
    }

    int soPhut() const noexcept
    {
        if (ketThuc >= batDau)
            return ketThuc - batDau;
        return (1440 - batDau.getTongPhut()) + ketThuc.getTongPhut();
    }

    double soGio() const noexcept { return soPhut() / 60.0; }

    bool giaoNhau(const KhungGio& other) const noexcept
    {
        int a1 = batDau.getTongPhut();
        int a2 = laXuyenDem() ? (1440 + ketThuc.getTongPhut()) : ketThuc.getTongPhut();
        int b1 = other.batDau.getTongPhut();
        int b2 = other.laXuyenDem() ? (1440 + other.ketThuc.getTongPhut()) : other.ketThuc.getTongPhut();
        return (a1 < b2 && b1 < a2);
    }

    bool chua(const GioPhut& gp) const noexcept
    {
        if (!laXuyenDem())
            return !(gp < batDau) && gp < ketThuc;
        return !(gp < batDau) || gp < ketThuc;
    }

    bool operator==(const KhungGio& other) const noexcept
    {
        return batDau == other.batDau && ketThuc == other.ketThuc;
    }

    bool operator!=(const KhungGio& other) const noexcept
    {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const KhungGio& kg)
    {
        os << kg.batDau << " - " << kg.ketThuc;
        if (kg.laXuyenDem()) os << " (+1 ngay)";
        return os;
    }
};
