#include "DongBoDuLieu.h"

DongBoDuLieu::DongBoDuLieu(IKhoDuLieu& kho,
                           QuanLyKhachHang& qlKH,
                           QuanLyTaiKhoan&  qlTK,
                           QuanLySan&       qlSan,
                           QuanLyDatSan&    qlDS,
                           QuanLyDichVu&    qlDV,
                           QuanLyHoaDon&    qlHD)
    : kho(kho), qlKH(qlKH), qlTK(qlTK), qlSan(qlSan),
      qlDS(qlDS), qlDV(qlDV), qlHD(qlHD)
{
}

void DongBoDuLieu::tai()
{
    DuLieu d = kho.tai();

    for (const KhachHang& x : d.khachHang) qlKH.themKhachHang(x);
    for (TaiKhoan* x : d.taiKhoan)         qlTK.themTaiKhoan(x);
    for (SanBong* x : d.sanBong)           qlSan.themSan(x);
    for (const DatSan& x : d.datSan)       qlDS.themDatSanTho(x);
    for (const DichVu& x : d.dichVu)       qlDV.themDichVu(x);
    for (const HoaDon& x : d.hoaDon)       qlHD.themHoaDon(x);
}

bool DongBoDuLieu::luu()
{
    DuLieu d;
    d.khachHang = qlKH.getDanhSach();
    d.taiKhoan  = qlTK.getDanhSach();
    d.sanBong   = qlSan.getDanhSach();
    d.datSan    = qlDS.getDanhSach();
    d.dichVu    = qlDV.getDanhSach();
    d.hoaDon    = qlHD.getDanhSach();
    return kho.luu(d);
}
