#pragma once

#include "ctdl/Chuoi.h"

class Validator
{
public:
    Validator() = delete;

    static bool laTrang(const Chuoi& s);
    static bool hoTenHopLe(const Chuoi& hoTen);
    static bool soDienThoaiHopLe(const Chuoi& sdt);
    static bool emailHopLe(const Chuoi& email);
};
