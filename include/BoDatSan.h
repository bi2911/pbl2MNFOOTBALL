#pragma once

#include "ctdl/Chuoi.h"
#include "tienich/GioPhut.h"
#include "tienich/Ngay.h"
#include "tienich/KhungGio.h"

class BoDatSan
{
public:
    BoDatSan() = delete;

    static bool giohopLe(const Chuoi& gio);
    static int phanTichGio(const Chuoi& gio);
    static bool ngayHopLe(const Chuoi& ngay);
    static bool khoangGioHopLe(const Chuoi& gioBatDau, const Chuoi& gioKetThuc);
};
