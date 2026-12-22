#pragma once

#include "ctdl/Chuoi.h"

class HangThanhVien
{
public:
    virtual ~HangThanhVien() = default;

    virtual double getTyLeGiam() const = 0;
    virtual Chuoi getTenHang() const = 0;
    virtual HangThanhVien* saoChep() const = 0;
};

class HangDong : public HangThanhVien
{
public:
    virtual double getTyLeGiam() const override { return 0.0; }
    virtual Chuoi getTenHang() const override { return "Dong"; }
    virtual HangThanhVien* saoChep() const override { return new HangDong(*this); }
};

class HangBac : public HangThanhVien
{
public:
    virtual double getTyLeGiam() const override { return 0.05; }
    virtual Chuoi getTenHang() const override { return "Bac"; }
    virtual HangThanhVien* saoChep() const override { return new HangBac(*this); }
};

class HangVang : public HangThanhVien
{
public:
    virtual double getTyLeGiam() const override { return 0.10; }
    virtual Chuoi getTenHang() const override { return "Vang"; }
    virtual HangThanhVien* saoChep() const override { return new HangVang(*this); }
};

inline HangThanhVien* taoHangTheoDiem(int diem)
{
    if (diem >= 1500)
        return new HangVang();
    else if (diem >= 500)
        return new HangBac();
    else
        return new HangDong();
}

