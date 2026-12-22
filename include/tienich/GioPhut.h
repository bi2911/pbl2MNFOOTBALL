#pragma once

#include "ctdl/Chuoi.h"
#include "tienich/NgoaiLe.h"
#include <iostream>
#include <cstdio>

class GioPhut
{
private:
    int tongPhut; // so phut tinh tu 00:00 (0 -> 1440)

public:
    static bool hopLe(int g, int p) noexcept
    {
        if (g < 0 || g > 24) return false;
        if (p < 0 || p >= 60) return false;
        if (g == 24 && p != 0) return false;
        return true;
    }

    GioPhut() : tongPhut(0) {}

    GioPhut(int g, int p)
    {
        if (!hopLe(g, p))
            throw NgoaiLeDuLieu("Gio phut khong hop le!");
        tongPhut = g * 60 + p;
    }

    explicit GioPhut(int tongSoPhut)
        : tongPhut(tongSoPhut)
    {
        if (tongPhut < 0 || tongPhut > 1440)
            throw NgoaiLeDuLieu("Tong so phut khong hop le!");
    }

    int getGio() const noexcept { return tongPhut / 60; }
    int getPhut() const noexcept { return tongPhut % 60; }
    int getTongPhut() const noexcept { return tongPhut; }

    Chuoi sangChuoi() const
    {
        char buffer[16];
        std::snprintf(buffer, sizeof(buffer), "%02d:%02d", getGio(), getPhut());
        return Chuoi(buffer);
    }

    static GioPhut tuChuoi(const Chuoi& chuoi)
    {
        Chuoi s = chuoi.catKhoangTrang();
        auto cot = s.tach(':');
        if (cot.kichThuoc() != 2)
            throw NgoaiLeDuLieu("Dinh dang gio phut khong hop le (can HH:MM)!");

        int g = static_cast<int>(cot[0].sangSoNguyen());
        int p = static_cast<int>(cot[1].sangSoNguyen());
        return GioPhut(g, p);
    }

    bool operator==(const GioPhut& other) const noexcept
    {
        return tongPhut == other.tongPhut;
    }

    bool operator!=(const GioPhut& other) const noexcept
    {
        return !(*this == other);
    }

    bool operator<(const GioPhut& other) const noexcept
    {
        return tongPhut < other.tongPhut;
    }

    bool operator>(const GioPhut& other) const noexcept
    {
        return tongPhut > other.tongPhut;
    }

    bool operator<=(const GioPhut& other) const noexcept
    {
        return tongPhut <= other.tongPhut;
    }

    bool operator>=(const GioPhut& other) const noexcept
    {
        return tongPhut >= other.tongPhut;
    }

    int operator-(const GioPhut& other) const noexcept
    {
        return tongPhut - other.tongPhut;
    }

    GioPhut operator+(int phutCong) const
    {
        int p = tongPhut + phutCong;
        if (p < 0 || p > 1440)
            throw NgoaiLeDuLieu("Gio phut sau khi cong vuot pham vi trong ngay!");
        return GioPhut(p);
    }

    friend std::ostream& operator<<(std::ostream& os, const GioPhut& gp)
    {
        os << gp.sangChuoi().c_str();
        return os;
    }
};

