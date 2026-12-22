#include "LichSan.h"
#include "tienich/Ngay.h"

namespace
{
    bool layNgayChuanVaHomSau(const Chuoi& ngayStr, Chuoi& ngayChuan, Chuoi& ngayHomSau)
    {
        try
        {
            Ngay d = Ngay::tuChuoi(ngayStr);
            ngayChuan = d.sangChuoi(true);
            ngayHomSau = (d + 1).sangChuoi(true);
            return true;
        }
        catch (...)
        {
            return false;
        }
    }
}

bool LichSan::biTrungTrongNgay(int maSan, const Chuoi& ngayChuan,
                               int batDau, int ketThuc,
                               int boQuaMaDatSan) const
{
    KhoaSanNgay khoa(maSan, ngayChuan);
    const LichMotNgay* lichNgay = lich.tim(khoa);
    if (!lichNgay || lichNgay->rong())
        return false;

    // Dieu kien bat bien: cac khoang tren cung (maSan, ngay) khong giao nhau.
    // 1. Kiem tra khoang gan nhat bat dau <= batDau
    int kTruoc = 0;
    KhungGio kgTruoc;
    if (lichNgay->lonNhatNhoHonBang(batDau, kTruoc, kgTruoc))
    {
        if (kgTruoc.maDatSan != boQuaMaDatSan && kgTruoc.ketThuc > batDau)
            return true;
    }

    // 2. Kiem tra cac khoang bat dau trong [batDau, ketThuc); nhay qua neu trung boQuaMaDatSan
    int moc = batDau;
    int kSau = 0;
    KhungGio kgSau;
    while (moc < ketThuc && lichNgay->nhoNhatLonHonBang(moc, kSau, kgSau))
    {
        if (kSau >= ketThuc)
            break;
        if (kgSau.maDatSan != boQuaMaDatSan && kgSau.ketThuc > batDau)
            return true;
        moc = kSau + 1;
    }

    return false;
}

void LichSan::xoaMotNgay(int maSan, const Chuoi& ngayChuan,
                         int batDau, int maDatSan)
{
    KhoaSanNgay khoa(maSan, ngayChuan);
    LichMotNgay* lichNgay = lich.tim(khoa);
    if (!lichNgay) return;

    KhungGio* kg = lichNgay->tim(batDau);
    if (kg && kg->maDatSan == maDatSan)
    {
        lichNgay->xoa(batDau);
    }
}

void LichSan::them(int maSan, const Chuoi& ngay,
                   int batDau, int ketThuc, int maDatSan)
{
    Chuoi ngayChuan, ngayHomSau;
    if (!layNgayChuanVaHomSau(ngay, ngayChuan, ngayHomSau))
        return;

    if (ketThuc >= batDau)
    {
        lich[KhoaSanNgay(maSan, ngayChuan)].chen(batDau, KhungGio(ketThuc, maDatSan));
    }
    else
    {
        // Xuyen dem: tach thanh [batDau, 24:00) ngay D va [00:00, ketThuc) ngay D+1
        if (batDau < 1440)
            lich[KhoaSanNgay(maSan, ngayChuan)].chen(batDau, KhungGio(1440, maDatSan));
        if (ketThuc > 0)
            lich[KhoaSanNgay(maSan, ngayHomSau)].chen(0, KhungGio(ketThuc, maDatSan));
    }
}

void LichSan::xoa(int maSan, const Chuoi& ngay,
                  int batDau, int ketThuc, int maDatSan)
{
    Chuoi ngayChuan, ngayHomSau;
    if (!layNgayChuanVaHomSau(ngay, ngayChuan, ngayHomSau))
        return;

    xoaMotNgay(maSan, ngayChuan, batDau, maDatSan);
    if (ketThuc < batDau && ketThuc > 0)
    {
        xoaMotNgay(maSan, ngayHomSau, 0, maDatSan);
    }
}

bool LichSan::biTrung(int maSan, const Chuoi& ngay,
                      int batDau, int ketThuc,
                      int boQuaMaDatSan) const
{
    if (batDau < 0 || ketThuc < 0 || batDau == ketThuc)
        return false;

    Chuoi ngayChuan, ngayHomSau;
    if (!layNgayChuanVaHomSau(ngay, ngayChuan, ngayHomSau))
        return false;

    if (ketThuc > batDau)
    {
        return biTrungTrongNgay(maSan, ngayChuan, batDau, ketThuc, boQuaMaDatSan);
    }

    // Xuyen dem: kiem tra trung ca phan cuoi ngay D va phan dau ngay D+1
    if (batDau < 1440 && biTrungTrongNgay(maSan, ngayChuan, batDau, 1440, boQuaMaDatSan))
        return true;

    if (ketThuc > 0 && biTrungTrongNgay(maSan, ngayHomSau, 0, ketThuc, boQuaMaDatSan))
        return true;

    return false;
}
