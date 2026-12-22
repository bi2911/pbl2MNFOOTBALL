#pragma once

#include "ctdl/Chuoi.h"
#include "ctdl/DanhSachLienKet.h"
#include "ctdl/DanhSach.h"
#include "ChiTietDichVu.h"
#include "DichVu.h"

class HoaDon
{
private:
    int id;
    int maDatSan;
    double tienSan;
    double tienDichVu;
    double tongTien;
    Chuoi ngayThanhToan;
    Chuoi trangThai;
    DanhSachLienKet<ChiTietDichVu> chiTietDichVu;

public:
    HoaDon();

    HoaDon(
        int id,
        int maDatSan,
        double tienSan
    );

    int getId() const;
    int getMaDatSan() const;
    double getTienSan() const;
    double getTienDichVu() const;
    double getTongTien() const;
    const Chuoi& getNgayThanhToan() const;
    const Chuoi& getTrangThai() const;
    const DanhSachLienKet<ChiTietDichVu>& getChiTietDichVu() const;
    DanhSachLienKet<ChiTietDichVu>& getChiTietDichVu();

    void setTienSan(double tienSan);
    void setTienDichVu(double tienDichVu);
    void setNgayThanhToan(const Chuoi& ngayThanhToan);
    void setTrangThai(const Chuoi& trangThai);

    void themDichVu(const ChiTietDichVu& chiTiet);
    void xoaDichVu(int maDichVu);
    bool capNhatSoLuongDichVu(int maDichVu, int soLuong);

    // Operator overloading
    HoaDon& operator+=(const ChiTietDichVu& chiTiet);
    HoaDon& operator-=(int maDichVu);

    double tinhTienDichVu(const DanhSach<DichVu>& danhSachDichVu) const;
    void tinhTongTien();
};

