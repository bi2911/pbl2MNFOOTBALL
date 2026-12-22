#pragma once

#include "ctdl/Cap.h"
#include "ctdl/Chuoi.h"
#include "ctdl/CayNhiPhan.h"
#include "ctdl/BangBam.h"

class LichSan
{
public:
    struct KhungGio
    {
        int ketThuc;
        int maDatSan;

        KhungGio() : ketThuc(0), maDatSan(-1) {}
        KhungGio(int kt, int md) : ketThuc(kt), maDatSan(md) {}

        bool operator==(const KhungGio& o) const
        {
            return ketThuc == o.ketThuc && maDatSan == o.maDatSan;
        }
    };

private:
    using KhoaSanNgay = Cap<int, Chuoi>;
    using LichMotNgay = CayNhiPhan<int, KhungGio>;

    BangBam<KhoaSanNgay, LichMotNgay> lich;

    bool biTrungTrongNgay(int maSan, const Chuoi& ngayChuan,
                          int batDau, int ketThuc,
                          int boQuaMaDatSan) const;

    void xoaMotNgay(int maSan, const Chuoi& ngayChuan,
                    int batDau, int maDatSan);

public:
    void them(int maSan, const Chuoi& ngay,
              int batDau, int ketThuc, int maDatSan);

    void xoa(int maSan, const Chuoi& ngay,
             int batDau, int ketThuc, int maDatSan);

    bool biTrung(int maSan, const Chuoi& ngay,
                 int batDau, int ketThuc,
                 int boQuaMaDatSan = -1) const;
};
