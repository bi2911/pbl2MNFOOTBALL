#include "DatSan.h"

DatSan::DatSan()
    : ThucThe(0), maSan(0), maKhachHang(0), ngay(""),
      gioBatDau(""), gioKetThuc(""), tongTien(0.0), trangThai("BOOKED")
{
}

DatSan::DatSan(
    int id,
    int maSan,
    int maKhachHang,
    const Chuoi& ngay,
    const Chuoi& gioBatDau,
    const Chuoi& gioKetThuc,
    double tongTien,
    const Chuoi& trangThai
)
    : ThucThe(id), maSan(maSan), maKhachHang(maKhachHang), ngay(ngay),
      gioBatDau(gioBatDau), gioKetThuc(gioKetThuc),
      tongTien(tongTien), trangThai(trangThai)
{
}

int DatSan::getMaSan() const noexcept
{
    return maSan;
}

int DatSan::getMaKhachHang() const noexcept
{
    return maKhachHang;
}

const Chuoi& DatSan::getNgay() const noexcept
{
    return ngay;
}

const Chuoi& DatSan::getGioBatDau() const noexcept
{
    return gioBatDau;
}

const Chuoi& DatSan::getGioKetThuc() const noexcept
{
    return gioKetThuc;
}

double DatSan::getTongTien() const noexcept
{
    return tongTien;
}

Tien DatSan::getGiaTien() const noexcept
{
    return Tien(tongTien);
}

const Chuoi& DatSan::getTrangThai() const noexcept
{
    return trangThai;
}

void DatSan::setMaSan(int maSan) noexcept
{
    this->maSan = maSan;
}

void DatSan::setMaKhachHang(int maKhachHang) noexcept
{
    this->maKhachHang = maKhachHang;
}

void DatSan::setNgay(const Chuoi& ngay)
{
    this->ngay = ngay;
}

void DatSan::setGioBatDau(const Chuoi& gioBatDau)
{
    this->gioBatDau = gioBatDau;
}

void DatSan::setGioKetThuc(const Chuoi& gioKetThuc)
{
    this->gioKetThuc = gioKetThuc;
}

void DatSan::setTongTien(double tongTien) noexcept
{
    this->tongTien = tongTien;
}

void DatSan::setTrangThai(const Chuoi& trangThai)
{
    this->trangThai = trangThai;
}

KhungGio DatSan::getKhungGio() const
{
    return KhungGio(gioBatDau, gioKetThuc);
}

Chuoi DatSan::sangCsv() const
{
    return Chuoi::tuSo(id) + "," + Chuoi::tuSo(maSan) + "," +
           Chuoi::tuSo(maKhachHang) + "," + ngay + "," +
           gioBatDau + "," + gioKetThuc + "," +
           Chuoi::tuSo(static_cast<long long>(tongTien)) + "," + trangThai;
}

void DatSan::inRa(std::ostream& os) const
{
    os << "DatSan(id=" << id << ", san=" << maSan
       << ", kh=" << maKhachHang << ", ngay=" << ngay
       << " [" << gioBatDau << " - " << gioKetThuc << "], tien=" << Tien(tongTien)
       << ", tt=" << trangThai << ")";
}
