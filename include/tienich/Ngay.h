#pragma once

#include "ctdl/Chuoi.h"
#include "tienich/NgoaiLe.h"
#include <iostream>
#include <ctime>

class Ngay
{
private:
    int ngay;
    int thang;
    int nam;

public:
    static bool laNamNhuan(int y) noexcept
    {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    static int soNgayTrongThang(int m, int y) noexcept
    {
        if (m < 1 || m > 12) return 0;
        switch (m)
        {
            case 2: return laNamNhuan(y) ? 29 : 28;
            case 4: case 6: case 9: case 11: return 30;
            default: return 31;
        }
    }

    static bool hopLe(int d, int m, int y) noexcept
    {
        if (y < 1900 || y > 2100) return false;
        if (m < 1 || m > 12) return false;
        if (d < 1 || d > soNgayTrongThang(m, y)) return false;
        return true;
    }

    Ngay() : ngay(1), thang(1), nam(2000) {}

    Ngay(int d, int m, int y)
        : ngay(d), thang(m), nam(y)
    {
        if (!hopLe(d, m, y))
            throw NgoaiLeDuLieu("Ngay thang nam khong hop le!");
    }

    int getNgay() const noexcept { return ngay; }
    int getThang() const noexcept { return thang; }
    int getNam() const noexcept { return nam; }

    static Ngay homNay()
    {
        std::time_t t = std::time(nullptr);
        std::tm* now = std::localtime(&t);
        if (!now) return Ngay(1, 1, 2026);
        return Ngay(now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
    }

    int sangSoNgayTuyetDoi() const noexcept
    {
        int y = nam;
        int m = thang;
        int d = ngay;
        if (m <= 2)
        {
            y -= 1;
            m += 12;
        }
        int a = y / 100;
        int b = 2 - a + a / 4;
        return static_cast<int>(365.25 * (y + 4716)) +
               static_cast<int>(30.6001 * (m + 1)) + d + b - 1524;
    }

    static Ngay tuSoNgayTuyetDoi(int jd)
    {
        int a = jd + 32044;
        int b = (4 * a + 3) / 146097;
        int c = a - (146097 * b) / 4;
        int d = (4 * c + 3) / 1461;
        int e = c - (1461 * d) / 4;
        int m = (5 * e + 2) / 153;
        int day = e - (153 * m + 2) / 5 + 1;
        int month = m + 3 - 12 * (m / 10);
        int year = 100 * b + d - 4800 + (m / 10);
        return Ngay(day, month, year);
    }

    // 0 = Chu nhat, 1 = Thu 2, ..., 6 = Thu 7
    int thuTrongTuan() const noexcept
    {
        // Cong thuc Tomohiko Sakamoto
        static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
        int y = nam;
        if (thang < 3) y -= 1;
        return (y + y / 4 - y / 100 + y / 400 + t[thang - 1] + ngay) % 7;
    }

    bool laCuoiTuan() const noexcept
    {
        int t = thuTrongTuan();
        return (t == 0 || t == 6);
    }

    Chuoi sangChuoi(bool dinhDangIso = true) const
    {
        char buffer[32];
        if (dinhDangIso)
        {
            std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", nam, thang, ngay);
        }
        else
        {
            std::snprintf(buffer, sizeof(buffer), "%02d/%02d/%04d", ngay, thang, nam);
        }
        return Chuoi(buffer);
    }

    static Ngay tuChuoi(const Chuoi& chuoi)
    {
        Chuoi s = chuoi.catKhoangTrang();
        if (s.rong())
            throw NgoaiLeDuLieu("Chuoi ngay thang rong!");

        // Ho tro ca YYYY-MM-DD va DD/MM/YYYY
        if (s.chua('-'))
        {
            auto cot = s.tach('-');
            if (cot.kichThuoc() != 3)
                throw NgoaiLeDuLieu("Dinh dang ngay khong hop le (can YYYY-MM-DD)!");
            int y = static_cast<int>(cot[0].sangSoNguyen());
            int m = static_cast<int>(cot[1].sangSoNguyen());
            int d = static_cast<int>(cot[2].sangSoNguyen());
            return Ngay(d, m, y);
        }
        else if (s.chua('/'))
        {
            auto cot = s.tach('/');
            if (cot.kichThuoc() != 3)
                throw NgoaiLeDuLieu("Dinh dang ngay khong hop le (can DD/MM/YYYY)!");
            int d = static_cast<int>(cot[0].sangSoNguyen());
            int m = static_cast<int>(cot[1].sangSoNguyen());
            int y = static_cast<int>(cot[2].sangSoNguyen());
            return Ngay(d, m, y);
        }
        throw NgoaiLeDuLieu("Khong nhan dang duoc dinh dang ngay thang!");
    }

    bool operator==(const Ngay& other) const noexcept
    {
        return nam == other.nam && thang == other.thang && ngay == other.ngay;
    }

    bool operator!=(const Ngay& other) const noexcept
    {
        return !(*this == other);
    }

    bool operator<(const Ngay& other) const noexcept
    {
        if (nam != other.nam) return nam < other.nam;
        if (thang != other.thang) return thang < other.thang;
        return ngay < other.ngay;
    }

    bool operator>(const Ngay& other) const noexcept
    {
        return other < *this;
    }

    bool operator<=(const Ngay& other) const noexcept
    {
        return !(other < *this);
    }

    bool operator>=(const Ngay& other) const noexcept
    {
        return !(*this < other);
    }

    int operator-(const Ngay& other) const noexcept
    {
        return sangSoNgayTuyetDoi() - other.sangSoNgayTuyetDoi();
    }

    Ngay operator+(int soNgay) const
    {
        return tuSoNgayTuyetDoi(sangSoNgayTuyetDoi() + soNgay);
    }

    Ngay& operator++()
    {
        *this = *this + 1;
        return *this;
    }

    Ngay operator++(int)
    {
        Ngay tmp = *this;
        ++(*this);
        return tmp;
    }

    friend std::ostream& operator<<(std::ostream& os, const Ngay& n)
    {
        os << n.sangChuoi().c_str();
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Ngay& n)
    {
        Chuoi s;
        is >> s;
        if (is)
        {
            try { n = Ngay::tuChuoi(s); }
            catch (...) { is.setstate(std::ios::failbit); }
        }
        return is;
    }
};

