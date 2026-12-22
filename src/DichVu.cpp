#include "DichVu.h"

DichVu::DichVu()
    : ThucThe(0), tenDichVu(""), donGia(0.0)
{
}

DichVu::DichVu(int id, const Chuoi& tenDichVu, double donGia)
    : ThucThe(id), tenDichVu(tenDichVu), donGia(donGia)
{
}

const Chuoi& DichVu::getTenDichVu() const noexcept
{
    return tenDichVu;
}

double DichVu::getDonGia() const noexcept
{
    return donGia;
}

Tien DichVu::getGiaTien() const noexcept
{
    return Tien(donGia);
}

void DichVu::setTenDichVu(const Chuoi& tenDichVu)
{
    this->tenDichVu = tenDichVu;
}

void DichVu::setDonGia(double donGia)
{
    this->donGia = donGia;
}

bool DichVu::operator==(const DichVu& other) const noexcept
{
    return id == other.id && donGia == other.donGia && tenDichVu == other.tenDichVu;
}

bool DichVu::operator!=(const DichVu& other) const noexcept
{
    return !(*this == other);
}

Chuoi DichVu::sangCsv() const
{
    return Chuoi::tuSo(id) + "," + tenDichVu + "," + Chuoi::tuSo(static_cast<long long>(donGia));
}

void DichVu::inRa(std::ostream& os) const
{
    os << "DichVu(id=" << id << ", ten=" << tenDichVu << ", donGia=" << Tien(donGia) << ")";
}
