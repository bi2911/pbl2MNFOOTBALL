#include "SanBong.h"

SanBong::SanBong(int id, const Chuoi& tenSan, bool trangThai)
    : ThucThe(id), tenSan(tenSan), trangThai(trangThai)
{
}

const Chuoi& SanBong::getTenSan() const noexcept
{
    return tenSan;
}

bool SanBong::getTrangThai() const noexcept
{
    return trangThai;
}

void SanBong::setTenSan(const Chuoi& tenSan)
{
    this->tenSan = tenSan;
}

void SanBong::setTrangThai(bool trangThai) noexcept
{
    this->trangThai = trangThai;
}

Chuoi SanBong::getLoaiSan() const
{
    return Chuoi::tuSo(getSoNguoi());
}

Chuoi SanBong::sangCsv() const
{
    return Chuoi::tuSo(id) + "," + tenSan + "," + getLoaiSan() + "," + (trangThai ? "1" : "0");
}

void SanBong::inRa(std::ostream& os) const
{
    os << "SanBong(id=" << id << ", ten=" << tenSan
       << ", soNguoi=" << getSoNguoi() << ", heSo=" << getHeSoGia() << ")";
}
