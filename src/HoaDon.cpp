#include "HoaDon.h"

HoaDon::HoaDon()
    : id(0), maDatSan(0), tienSan(0.0), tienDichVu(0.0),
      tongTien(0.0), ngayThanhToan(""), trangThai("UNPAID")
{
}

HoaDon::HoaDon(int id, int maDatSan, double tienSan)
    : id(id), maDatSan(maDatSan), tienSan(tienSan), tienDichVu(0.0),
      tongTien(tienSan), ngayThanhToan(""), trangThai("UNPAID")
{
}

int HoaDon::getId() const
{
    return id;
}

int HoaDon::getMaDatSan() const
{
    return maDatSan;
}

double HoaDon::getTienSan() const
{
    return tienSan;
}

double HoaDon::getTienDichVu() const
{
    return tienDichVu;
}

double HoaDon::getTongTien() const
{
    return tongTien;
}

const Chuoi& HoaDon::getNgayThanhToan() const
{
    return ngayThanhToan;
}

const Chuoi& HoaDon::getTrangThai() const
{
    return trangThai;
}

const DanhSachLienKet<ChiTietDichVu>& HoaDon::getChiTietDichVu() const
{
    return chiTietDichVu;
}

DanhSachLienKet<ChiTietDichVu>& HoaDon::getChiTietDichVu()
{
    return chiTietDichVu;
}

void HoaDon::setTienSan(double tienSan)
{
    this->tienSan = tienSan;
}

void HoaDon::setTienDichVu(double tienDichVu)
{
    this->tienDichVu = tienDichVu;
}

void HoaDon::setNgayThanhToan(const Chuoi& ngayThanhToan)
{
    this->ngayThanhToan = ngayThanhToan;
}

void HoaDon::setTrangThai(const Chuoi& trangThai)
{
    this->trangThai = trangThai;
}

void HoaDon::themDichVu(const ChiTietDichVu& chiTiet)
{
    chiTietDichVu.themCuoi(chiTiet);
}

void HoaDon::xoaDichVu(int maDichVu)
{
    chiTietDichVu.xoaNeu([maDichVu](const ChiTietDichVu& ct) {
        return ct.getMaDichVu() == maDichVu;
    });
}

bool HoaDon::capNhatSoLuongDichVu(int maDichVu, int soLuong)
{
    for (auto& ct : chiTietDichVu)
    {
        if (ct.getMaDichVu() == maDichVu)
        {
            ct.setSoLuong(soLuong);
            return true;
        }
    }
    return false;
}

HoaDon& HoaDon::operator+=(const ChiTietDichVu& chiTiet)
{
    themDichVu(chiTiet);
    return *this;
}

HoaDon& HoaDon::operator-=(int maDichVu)
{
    xoaDichVu(maDichVu);
    return *this;
}

double HoaDon::tinhTienDichVu(const DanhSach<DichVu>& danhSachDichVu) const
{
    double total = 0.0;
    for (const ChiTietDichVu& ct : chiTietDichVu)
    {
        for (const DichVu& dv : danhSachDichVu)
        {
            if (dv.getId() == ct.getMaDichVu())
            {
                total += ct.tinhThanhTien(dv.getDonGia());
                break;
            }
        }
    }
    return total;
}


void HoaDon::tinhTongTien()
{
    tongTien = tienSan + tienDichVu;
}
