#pragma once

#include "SanBong.h"

class San5Nguoi : public SanBong
{
public:
    San5Nguoi(int id, const Chuoi& tenSan, bool tt = true) : SanBong(id, tenSan, tt) {}

    virtual int getSoNguoi() const override { return 5; }
    virtual double getHeSoGia() const override { return 1.0; }
    virtual SanBong* saoChep() const override { return new San5Nguoi(*this); }
};

class San7Nguoi : public SanBong
{
public:
    San7Nguoi(int id, const Chuoi& tenSan, bool tt = true) : SanBong(id, tenSan, tt) {}

    virtual int getSoNguoi() const override { return 7; }
    virtual double getHeSoGia() const override { return 1.5; }
    virtual SanBong* saoChep() const override { return new San7Nguoi(*this); }
};

class San11Nguoi : public SanBong
{
public:
    San11Nguoi(int id, const Chuoi& tenSan, bool tt = true) : SanBong(id, tenSan, tt) {}

    virtual int getSoNguoi() const override { return 11; }
    virtual double getHeSoGia() const override { return 2.5; }
    virtual SanBong* saoChep() const override { return new San11Nguoi(*this); }
};

SanBong* taoSanBongTho(int id, const Chuoi& tenSan, const Chuoi& loaiSan, bool tt = true);
