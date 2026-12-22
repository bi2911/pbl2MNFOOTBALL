#pragma once

#include "model/ThucThe.h"
#include "ctdl/Chuoi.h"
#include "tienich/Ngay.h"
#include "tienich/GioPhut.h"
#include "tienich/KhungGio.h"
#include "tienich/Tien.h"

class DatSan : public ThucThe
{
private:
    int maSan;
    int maKhachHang;
    Chuoi ngay;
    Chuoi gioBatDau;
    Chuoi gioKetThuc;
    double tongTien;
    Chuoi trangThai;

public:
    DatSan();

    DatSan(
        int id,
        int maSan,
        int maKhachHang,
        const Chuoi& ngay,
        const Chuoi& gioBatDau,
        const Chuoi& gioKetThuc,
        double tongTien = 0.0,
        const Chuoi& trangThai = "BOOKED"
    );

    int getMaSan() const noexcept;
    int getMaKhachHang() const noexcept;
    const Chuoi& getNgay() const noexcept;
    const Chuoi& getGioBatDau() const noexcept;
    const Chuoi& getGioKetThuc() const noexcept;
    double getTongTien() const noexcept;
    Tien getGiaTien() const noexcept;
    const Chuoi& getTrangThai() const noexcept;

    void setMaSan(int maSan) noexcept;
    void setMaKhachHang(int maKhachHang) noexcept;
    void setNgay(const Chuoi& ngay);
    void setGioBatDau(const Chuoi& gioBatDau);
    void setGioKetThuc(const Chuoi& gioKetThuc);
    void setTongTien(double tongTien) noexcept;
    void setTrangThai(const Chuoi& trangThai);

    KhungGio getKhungGio() const;

    virtual Chuoi sangCsv() const override;
    virtual void inRa(std::ostream& os) const override;
};
