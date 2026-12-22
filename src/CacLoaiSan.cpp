#include "CacLoaiSan.h"

SanBong* taoSanBongTho(int id, const Chuoi& tenSan, const Chuoi& loaiSan, bool tt)
{
    if (loaiSan == "7" || loaiSan == "San 7 nguoi")
        return new San7Nguoi(id, tenSan, tt);
    if (loaiSan == "11" || loaiSan == "San 11 nguoi")
        return new San11Nguoi(id, tenSan, tt);
    return new San5Nguoi(id, tenSan, tt);
}

