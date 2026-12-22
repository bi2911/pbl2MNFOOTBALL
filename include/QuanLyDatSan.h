#pragma once

#include "quanly/QuanLy.h"
#include "DatSan.h"
#include "QuanLySan.h"
#include "QuanLyKhachHang.h"
#include "IChinhSachGia.h"
#include "LichSan.h"

class QuanLyDatSan : public QuanLy<DatSan>
{
private:
    LichSan              lichSan;
    QuanLySan&           quanLySan;
    QuanLyKhachHang&     quanLyKhachHang;
    const IChinhSachGia& chinhSachGia;

    void ghiVaoLich(const DatSan& ds);
    void xoaKhoiLich(const DatSan& ds);

    bool coTrungLich(int maSan,
                     const Chuoi& ngay,
                     const Chuoi& gioBatDau,
                     const Chuoi& gioKetThuc,
                     int ngoaiTruId) const;

    double tinhTienCoGiam(const SanBong& san,
                          int maKhachHang,
                          const Chuoi& gioBatDau,
                          const Chuoi& gioKetThuc) const;

public:
    QuanLyDatSan(QuanLySan& quanLySan,
                 QuanLyKhachHang& quanLyKhachHang,
                 const IChinhSachGia& chinhSachGia);

    bool themDatSan(const DatSan& datSan);
    void themDatSanTho(const DatSan& datSan);

    int taoDatSan(int maSan, int maKhachHang,
                  const Chuoi& ngay,
                  const Chuoi& gioBatDau,
                  const Chuoi& gioKetThuc);

    bool huyDatSan(int id);

    bool suaDatSan(int id,
                   const Chuoi& ngay,
                   const Chuoi& gioBatDau,
                   const Chuoi& gioKetThuc);

    DanhSach<DatSan*>       layDatSanTheoSan(int maSan);
    DanhSach<const DatSan*> layDatSanTheoSan(int maSan) const;

    DanhSach<DatSan*>       layDatSanTheoKhachHang(int maKhachHang);
    DanhSach<const DatSan*> layDatSanTheoKhachHang(int maKhachHang) const;

    void hienThiDanhSach() const;

    bool kiemTraTrungLich(int maSan,
                          const Chuoi& ngay,
                          const Chuoi& gioBatDau,
                          const Chuoi& gioKetThuc,
                          int ngoaiTruId = -1) const;

    bool kiemTraSanTrong(int maSan,
                         const Chuoi& ngay,
                         const Chuoi& gioBatDau,
                         const Chuoi& gioKetThuc,
                         int ngoaiTruId = -1) const;

    double tinhTienTheoGio(int maSan,
                           const Chuoi& gioBatDau,
                           const Chuoi& gioKetThuc) const;

    double tinhTienTheoGioChoKhach(int maSan,
                                   int maKhachHang,
                                   const Chuoi& gioBatDau,
                                   const Chuoi& gioKetThuc) const;

    double tinhTienDatSan(const DatSan& datSan) const;

    bool apDungTienDatSan(int id);
};
