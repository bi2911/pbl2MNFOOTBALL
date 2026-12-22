#pragma once

#include "quanly/QuanLy.h"
#include "HoaDon.h"
#include "DichVu.h"
#include "DatSan.h"

class QuanLyDichVu;
class QuanLyDatSan;
class QuanLyKhachHang;

class QuanLyHoaDon : public QuanLy<HoaDon>
{
private:
    QuanLyDichVu& quanLyDichVu;
    QuanLyDatSan& quanLyDatSan;
    QuanLyKhachHang* quanLyKhachHang;

    void capNhatTong(HoaDon& hd);

public:
    QuanLyHoaDon(QuanLyDichVu& quanLyDichVu,
                 QuanLyDatSan& quanLyDatSan,
                 QuanLyKhachHang* quanLyKhachHang = nullptr);

    bool taoHoaDon(int maHoaDon, int maDatSan);
    int taoHoaDonChoDatSan(int maDatSan);

    bool dichVuDangDuocSuDung(int maDichVu) const;
    void themHoaDon(const HoaDon& hoaDon);
    bool xoaHoaDon(int id);

    bool themDichVuVaoHoaDon(int maHoaDon, int maDichVu, int soLuong);
    bool xoaDichVuKhoiHoaDon(int maHoaDon, int maDichVu);
    bool capNhatSoLuongDichVu(int maHoaDon, int maDichVu, int soLuong);

    bool thanhToan(int maHoaDon, const Chuoi& ngayThanhToan);

    HoaDon* timTheoMaDatSan(int maDatSan);
    const HoaDon* timTheoMaDatSan(int maDatSan) const;

    DanhSach<HoaDon*>       layHoaDonChuaThanhToan();
    DanhSach<const HoaDon*> layHoaDonChuaThanhToan() const;

    DanhSach<HoaDon*>       layHoaDonDaThanhToan();
    DanhSach<const HoaDon*> layHoaDonDaThanhToan() const;

    void hienThiDanhSach() const;

    double tinhDoanhThuTheoNgay(const Chuoi& ngay) const;
    double tinhDoanhThuTheoThang(int thang, int nam) const;
    double tinhTongDoanhThu() const;

    // Tinh nang 9: Xuat hoa don ra file
    bool xuatHoaDonRaFile(int maHoaDon, const Chuoi& duongDan) const;
};
