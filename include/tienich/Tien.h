#pragma once

#include "ctdl/Chuoi.h"
#include <iostream>
#include <cstdio>
#include <cmath>

class Tien
{
private:
    double soTien;

public:
    Tien() : soTien(0.0) {}

    Tien(double t) : soTien(t) {}

    Tien(long long t) : soTien(static_cast<double>(t)) {}

    double getGiaTri() const noexcept { return soTien; }

    long long sangSoNguyen() const noexcept
    {
        return static_cast<long long>(std::round(soTien));
    }

    Chuoi sangChuoi() const
    {
        return Chuoi::tuSo(sangSoNguyen());
    }

    Chuoi sangDinhDangVnd() const
    {
        long long n = std::abs(sangSoNguyen());
        char buffer[64];
        char ketQua[64];

        std::snprintf(buffer, sizeof(buffer), "%lld", n);
        int len = static_cast<int>(std::strlen(buffer));

        int pos = 0;
        if (soTien < 0) ketQua[pos++] = '-';

        int chuSoDauTien = len % 3;
        if (chuSoDauTien == 0) chuSoDauTien = 3;

        for (int i = 0; i < chuSoDauTien; ++i)
            ketQua[pos++] = buffer[i];

        for (int i = chuSoDauTien; i < len; i += 3)
        {
            ketQua[pos++] = '.';
            ketQua[pos++] = buffer[i];
            ketQua[pos++] = buffer[i + 1];
            ketQua[pos++] = buffer[i + 2];
        }

        ketQua[pos] = '\0';
        return Chuoi(ketQua) + " đ";
    }

    Tien operator+(const Tien& other) const noexcept
    {
        return Tien(soTien + other.soTien);
    }

    Tien operator-(const Tien& other) const noexcept
    {
        return Tien(soTien - other.soTien);
    }

    Tien operator*(double heSo) const noexcept
    {
        return Tien(soTien * heSo);
    }

    friend Tien operator*(double heSo, const Tien& t) noexcept
    {
        return Tien(t.soTien * heSo);
    }

    Tien operator/(double heSo) const noexcept
    {
        return Tien(heSo != 0.0 ? (soTien / heSo) : 0.0);
    }

    Tien& operator+=(const Tien& other) noexcept
    {
        soTien += other.soTien;
        return *this;
    }

    Tien& operator-=(const Tien& other) noexcept
    {
        soTien -= other.soTien;
        return *this;
    }

    bool operator==(const Tien& other) const noexcept
    {
        return std::abs(soTien - other.soTien) < 0.001;
    }

    bool operator!=(const Tien& other) const noexcept
    {
        return !(*this == other);
    }

    bool operator<(const Tien& other) const noexcept
    {
        return soTien < other.soTien;
    }

    bool operator>(const Tien& other) const noexcept
    {
        return soTien > other.soTien;
    }

    bool operator<=(const Tien& other) const noexcept
    {
        return soTien <= other.soTien;
    }

    bool operator>=(const Tien& other) const noexcept
    {
        return soTien >= other.soTien;
    }

    friend std::ostream& operator<<(std::ostream& os, const Tien& t)
    {
        os << t.sangDinhDangVnd().c_str();
        return os;
    }
};

