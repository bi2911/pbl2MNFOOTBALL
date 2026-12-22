#include "BoDatSan.h"

bool BoDatSan::giohopLe(const Chuoi& gio)
{
    try
    {
        GioPhut::tuChuoi(gio);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

int BoDatSan::phanTichGio(const Chuoi& gio)
{
    try
    {
        return GioPhut::tuChuoi(gio).getTongPhut();
    }
    catch (...)
    {
        return -1;
    }
}

bool BoDatSan::ngayHopLe(const Chuoi& ngay)
{
    try
    {
        Ngay::tuChuoi(ngay);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

bool BoDatSan::khoangGioHopLe(const Chuoi& gioBatDau, const Chuoi& gioKetThuc)
{
    try
    {
        KhungGio kg(gioBatDau, gioKetThuc);
        return true;
    }
    catch (...)
    {
        return false;
    }
}
