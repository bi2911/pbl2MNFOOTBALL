#pragma once

#include "tienich/NgoaiLe.h"
#include "ctdl/DanhSach.h"
#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include <cctype>

class Chuoi
{
private:
    char* duLieu;
    int doDaiChuoi;
    int sucChua;

    void khoiTao(const char* s, int len)
    {
        doDaiChuoi = len;
        sucChua = len + 1;
        duLieu = new char[sucChua];
        if (len > 0 && s != nullptr)
        {
            std::memcpy(duLieu, s, len);
        }
        duLieu[doDaiChuoi] = '\0';
    }

    void damBaoSucChua(int sucChuaToiThieu)
    {
        if (sucChuaToiThieu <= sucChua)
            return;

        int sucChuaMoi = (sucChua == 0) ? 16 : (sucChua * 2);
        if (sucChuaMoi < sucChuaToiThieu)
            sucChuaMoi = sucChuaToiThieu;

        char* mangMoi = new char[sucChuaMoi];
        if (doDaiChuoi > 0 && duLieu != nullptr)
        {
            std::memcpy(mangMoi, duLieu, doDaiChuoi);
        }
        mangMoi[doDaiChuoi] = '\0';

        delete[] duLieu;
        duLieu = mangMoi;
        sucChua = sucChuaMoi;
    }

public:
    Chuoi()
        : duLieu(nullptr), doDaiChuoi(0), sucChua(0)
    {
        khoiTao("", 0);
    }

    Chuoi(const char* s)
        : duLieu(nullptr), doDaiChuoi(0), sucChua(0)
    {
        if (s == nullptr)
        {
            khoiTao("", 0);
        }
        else
        {
            int len = static_cast<int>(std::strlen(s));
            khoiTao(s, len);
        }
    }

    Chuoi(char c)
        : duLieu(nullptr), doDaiChuoi(0), sucChua(0)
    {
        char s[2] = {c, '\0'};
        khoiTao(s, 1);
    }

    Chuoi(const std::string& s)
        : duLieu(nullptr), doDaiChuoi(0), sucChua(0)
    {
        khoiTao(s.c_str(), static_cast<int>(s.length()));
    }

    operator std::string() const
    {
        return std::string(c_str());
    }

    // Copy Constructor (Rule of Three)
    Chuoi(const Chuoi& other)
        : duLieu(nullptr), doDaiChuoi(0), sucChua(0)
    {
        khoiTao(other.duLieu, other.doDaiChuoi);
    }

    // Move Constructor
    Chuoi(Chuoi&& other) noexcept
        : duLieu(other.duLieu), doDaiChuoi(other.doDaiChuoi), sucChua(other.sucChua)
    {
        other.duLieu = nullptr;
        other.doDaiChuoi = 0;
        other.sucChua = 0;
    }

    // Destructor (Rule of Three)
    ~Chuoi()
    {
        delete[] duLieu;
    }

    // Copy Assignment Operator (Rule of Three)
    Chuoi& operator=(const Chuoi& other)
    {
        if (this != &other)
        {
            char* mangMoi = new char[other.doDaiChuoi + 1];
            if (other.doDaiChuoi > 0 && other.duLieu != nullptr)
            {
                std::memcpy(mangMoi, other.duLieu, other.doDaiChuoi);
            }
            mangMoi[other.doDaiChuoi] = '\0';

            delete[] duLieu;
            duLieu = mangMoi;
            doDaiChuoi = other.doDaiChuoi;
            sucChua = other.doDaiChuoi + 1;
        }
        return *this;
    }

    // Move Assignment Operator
    Chuoi& operator=(Chuoi&& other) noexcept
    {
        if (this != &other)
        {
            delete[] duLieu;
            duLieu = other.duLieu;
            doDaiChuoi = other.doDaiChuoi;
            sucChua = other.sucChua;

            other.duLieu = nullptr;
            other.doDaiChuoi = 0;
            other.sucChua = 0;
        }
        return *this;
    }

    Chuoi& operator=(const char* s)
    {
        if (s == nullptr)
            s = "";
        int len = static_cast<int>(std::strlen(s));
        char* mangMoi = new char[len + 1];
        if (len > 0)
        {
            std::memcpy(mangMoi, s, len);
        }
        mangMoi[len] = '\0';

        delete[] duLieu;
        duLieu = mangMoi;
        doDaiChuoi = len;
        sucChua = len + 1;
        return *this;
    }

    int doDai() const noexcept { return doDaiChuoi; }
    int kichThuoc() const noexcept { return doDaiChuoi; }
    bool rong() const noexcept { return doDaiChuoi == 0; }
    const char* c_str() const noexcept { return (duLieu != nullptr) ? duLieu : ""; }

    // Bi danh tien ich tuong thich ma nguon
    static const int npos = -1;
    int length() const noexcept { return doDaiChuoi; }
    int size() const noexcept { return doDaiChuoi; }
    bool empty() const noexcept { return rong(); }
    void clear() noexcept
    {
        doDaiChuoi = 0;
        if (duLieu) duLieu[0] = '\0';
    }
    Chuoi substr(int batDau, int doDaiCon = -1) const
    {
        return chuoiCon(batDau, doDaiCon);
    }
    int find(const Chuoi& sub, int viTriBatDau = 0) const
    {
        return timKiem(sub, viTriBatDau);
    }
    int find(char c, int viTriBatDau = 0) const
    {
        return timKiem(c, viTriBatDau);
    }

    char& operator[](int viTri)
    {
        if (viTri < 0 || viTri >= doDaiChuoi)
            throw NgoaiLeChiSo(viTri, doDaiChuoi);
        return duLieu[viTri];
    }

    const char& operator[](int viTri) const
    {
        if (viTri < 0 || viTri >= doDaiChuoi)
            throw NgoaiLeChiSo(viTri, doDaiChuoi);
        return duLieu[viTri];
    }

    char& tai(int viTri)
    {
        return (*this)[viTri];
    }

    const char& tai(int viTri) const
    {
        return (*this)[viTri];
    }

    void them(char c)
    {
        damBaoSucChua(doDaiChuoi + 2);
        duLieu[doDaiChuoi] = c;
        doDaiChuoi++;
        duLieu[doDaiChuoi] = '\0';
    }

    void them(const char* s)
    {
        if (s == nullptr) return;
        int len = static_cast<int>(std::strlen(s));
        if (len == 0) return;
        damBaoSucChua(doDaiChuoi + len + 1);
        std::memcpy(duLieu + doDaiChuoi, s, len);
        doDaiChuoi += len;
        duLieu[doDaiChuoi] = '\0';
    }

    void them(const Chuoi& other)
    {
        them(other.c_str());
    }

    Chuoi& operator+=(const Chuoi& other)
    {
        them(other);
        return *this;
    }

    Chuoi& operator+=(const char* s)
    {
        them(s);
        return *this;
    }

    Chuoi& operator+=(char c)
    {
        them(c);
        return *this;
    }

    Chuoi operator+(const Chuoi& other) const
    {
        Chuoi kq(*this);
        kq += other;
        return kq;
    }

    Chuoi operator+(const char* s) const
    {
        Chuoi kq(*this);
        kq += s;
        return kq;
    }

    Chuoi operator+(char c) const
    {
        Chuoi kq(*this);
        kq += c;
        return kq;
    }

    friend Chuoi operator+(const char* s, const Chuoi& chuoi)
    {
        Chuoi kq(s);
        kq += chuoi;
        return kq;
    }

    friend std::string operator+(const std::string& lhs, const Chuoi& rhs)
    {
        return lhs + rhs.c_str();
    }

    friend std::string operator+(const Chuoi& lhs, const std::string& rhs)
    {
        return std::string(lhs.c_str()) + rhs;
    }

    bool operator==(const Chuoi& other) const
    {
        if (doDaiChuoi != other.doDaiChuoi)
            return false;
        return std::strcmp(c_str(), other.c_str()) == 0;
    }

    bool operator==(const char* s) const
    {
        if (s == nullptr)
            return doDaiChuoi == 0;
        return std::strcmp(c_str(), s) == 0;
    }

    friend bool operator==(const char* s, const Chuoi& c)
    {
        return c == s;
    }

    bool operator!=(const Chuoi& other) const
    {
        return !(*this == other);
    }

    bool operator!=(const char* s) const
    {
        return !(*this == s);
    }

    friend bool operator!=(const char* s, const Chuoi& c)
    {
        return !(c == s);
    }

    bool operator<(const Chuoi& other) const
    {
        return std::strcmp(c_str(), other.c_str()) < 0;
    }

    bool operator>(const Chuoi& other) const
    {
        return std::strcmp(c_str(), other.c_str()) > 0;
    }

    bool operator<=(const Chuoi& other) const
    {
        return std::strcmp(c_str(), other.c_str()) <= 0;
    }

    bool operator>=(const Chuoi& other) const
    {
        return std::strcmp(c_str(), other.c_str()) >= 0;
    }

    Chuoi chuoiCon(int batDau, int doDaiCon = -1) const
    {
        if (batDau < 0 || batDau > doDaiChuoi)
            throw NgoaiLeChiSo(batDau, doDaiChuoi);

        if (doDaiCon < 0 || batDau + doDaiCon > doDaiChuoi)
            doDaiCon = doDaiChuoi - batDau;

        Chuoi kq;
        kq.damBaoSucChua(doDaiCon + 1);
        if (doDaiCon > 0)
        {
            std::memcpy(kq.duLieu, duLieu + batDau, doDaiCon);
        }
        kq.doDaiChuoi = doDaiCon;
        kq.duLieu[doDaiCon] = '\0';
        return kq;
    }

    int timKiem(char c, int viTriBatDau = 0) const
    {
        if (viTriBatDau < 0 || viTriBatDau >= doDaiChuoi)
            return -1;
        for (int i = viTriBatDau; i < doDaiChuoi; ++i)
        {
            if (duLieu[i] == c)
                return i;
        }
        return -1;
    }

    int timKiem(const Chuoi& sub, int viTriBatDau = 0) const
    {
        if (sub.rong()) return viTriBatDau <= doDaiChuoi ? viTriBatDau : -1;
        if (viTriBatDau < 0 || viTriBatDau >= doDaiChuoi) return -1;
        const char* p = std::strstr(c_str() + viTriBatDau, sub.c_str());
        if (p == nullptr) return -1;
        return static_cast<int>(p - c_str());
    }

    bool chua(char c) const
    {
        return timKiem(c) != -1;
    }

    bool chua(const Chuoi& sub) const
    {
        return timKiem(sub) != -1;
    }

    bool batDauBang(const Chuoi& prefix) const
    {
        if (prefix.doDaiChuoi > doDaiChuoi)
            return false;
        return std::strncmp(c_str(), prefix.c_str(), prefix.doDaiChuoi) == 0;
    }

    bool ketThucBang(const Chuoi& suffix) const
    {
        if (suffix.doDaiChuoi > doDaiChuoi)
            return false;
        int offset = doDaiChuoi - suffix.doDaiChuoi;
        return std::strcmp(c_str() + offset, suffix.c_str()) == 0;
    }

    Chuoi chuThuong() const
    {
        Chuoi kq(*this);
        for (int i = 0; i < kq.doDaiChuoi; ++i)
        {
            kq.duLieu[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(kq.duLieu[i])));
        }
        return kq;
    }

    Chuoi chuHoa() const
    {
        Chuoi kq(*this);
        for (int i = 0; i < kq.doDaiChuoi; ++i)
        {
            kq.duLieu[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(kq.duLieu[i])));
        }
        return kq;
    }

    Chuoi catKhoangTrang() const
    {
        if (rong()) return Chuoi();
        int dau = 0;
        while (dau < doDaiChuoi && (duLieu[dau] == ' ' || duLieu[dau] == '\t' ||
                                    duLieu[dau] == '\r' || duLieu[dau] == '\n'))
        {
            dau++;
        }
        if (dau == doDaiChuoi)
            return Chuoi();

        int cuoi = doDaiChuoi - 1;
        while (cuoi >= dau && (duLieu[cuoi] == ' ' || duLieu[cuoi] == '\t' ||
                               duLieu[cuoi] == '\r' || duLieu[cuoi] == '\n'))
        {
            cuoi--;
        }
        return chuoiCon(dau, cuoi - dau + 1);
    }

    DanhSach<Chuoi> tach(char phanCach = ',') const
    {
        DanhSach<Chuoi> ketQua;
        int batDau = 0;
        for (int i = 0; i < doDaiChuoi; ++i)
        {
            if (duLieu[i] == phanCach)
            {
                ketQua.them(chuoiCon(batDau, i - batDau));
                batDau = i + 1;
            }
        }
        ketQua.them(chuoiCon(batDau, doDaiChuoi - batDau));
        return ketQua;
    }

    static Chuoi tuSo(long long n)
    {
        char buffer[32];
        std::snprintf(buffer, sizeof(buffer), "%lld", n);
        return Chuoi(buffer);
    }

    static Chuoi tuSoThuc(double d, int chuSoThapPhan = 2)
    {
        char fmt[16];
        std::snprintf(fmt, sizeof(fmt), "%%.%df", chuSoThapPhan);
        char buffer[64];
        std::snprintf(buffer, sizeof(buffer), fmt, d);
        return Chuoi(buffer);
    }

    bool laSo() const
    {
        Chuoi s = catKhoangTrang();
        if (s.rong()) return false;
        int i = 0;
        if (s[0] == '-' || s[0] == '+')
        {
            if (s.doDai() == 1) return false;
            i = 1;
        }
        for (; i < s.doDai(); ++i)
        {
            if (s[i] < '0' || s[i] > '9')
                return false;
        }
        return true;
    }

    bool laSoThuc() const
    {
        Chuoi s = catKhoangTrang();
        if (s.rong()) return false;
        int i = 0;
        if (s[0] == '-' || s[0] == '+')
        {
            if (s.doDai() == 1) return false;
            i = 1;
        }
        bool daCoCham = false;
        bool coChuSo = false;
        for (; i < s.doDai(); ++i)
        {
            if (s[i] == '.')
            {
                if (daCoCham) return false;
                daCoCham = true;
            }
            else if (s[i] >= '0' && s[i] <= '9')
            {
                coChuSo = true;
            }
            else
            {
                return false;
            }
        }
        return coChuSo;
    }

    long long sangSoNguyen() const
    {
        Chuoi s = catKhoangTrang();
        if (!s.laSo())
            throw NgoaiLeDuLieu("Chuoi khong phai so nguyen hop le!");
        long long res = 0;
        int dau = 1;
        int i = 0;
        if (s[0] == '-') { dau = -1; i = 1; }
        else if (s[0] == '+') { i = 1; }
        for (; i < s.doDai(); ++i)
        {
            res = res * 10 + (s[i] - '0');
        }
        return res * dau;
    }

    double sangSoThuc() const
    {
        Chuoi s = catKhoangTrang();
        if (!s.laSoThuc())
            throw NgoaiLeDuLieu("Chuoi khong phai so thuc hop le!");

        double res = 0.0;
        double dau = 1.0;
        int i = 0;
        if (s[0] == '-') { dau = -1.0; i = 1; }
        else if (s[0] == '+') { i = 1; }

        for (; i < s.doDai() && s[i] != '.'; ++i)
        {
            res = res * 10.0 + (s[i] - '0');
        }

        if (i < s.doDai() && s[i] == '.')
        {
            i++;
            double factor = 0.1;
            for (; i < s.doDai(); ++i)
            {
                res += (s[i] - '0') * factor;
                factor *= 0.1;
            }
        }
        return res * dau;
    }

    // Bam chuoi bang phuong phap da thuc co so 31 (Polynomial Rolling Hash)
    unsigned int bam() const noexcept
    {
        unsigned int h = 0;
        for (int i = 0; i < doDaiChuoi; ++i)
        {
            h = h * 31u + static_cast<unsigned char>(duLieu[i]);
        }
        return h;
    }

    static bool docDong(std::istream& is, Chuoi& dong, char phanCach = '\n')
    {
        dong = "";
        char c;
        bool docDuocKyTu = false;
        while (is.get(c))
        {
            docDuocKyTu = true;
            if (c == phanCach)
                break;
            if (c == '\r')
                continue;
            dong.them(c);
        }
        return docDuocKyTu;
    }

    friend std::ostream& operator<<(std::ostream& os, const Chuoi& s)
    {
        os << s.c_str();
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Chuoi& s)
    {
        s = "";
        char c;
        while (is.get(c) && (c == ' ' || c == '\t' || c == '\n' || c == '\r')) {}
        if (!is) return is;
        s.them(c);
        while (is.get(c) && (c != ' ' && c != '\t' && c != '\n' && c != '\r'))
        {
            s.them(c);
        }
        return is;
    }
};

inline Chuoi to_string(int n) { return Chuoi::tuSo(n); }
inline Chuoi to_string(long long n) { return Chuoi::tuSo(n); }
inline Chuoi to_string(double d) { return Chuoi::tuSoThuc(d); }
inline Chuoi to_string(size_t n) { return Chuoi::tuSo(static_cast<long long>(n)); }
inline int stoi(const Chuoi& s) { return static_cast<int>(s.sangSoNguyen()); }
inline double stod(const Chuoi& s) { return s.sangSoThuc(); }

