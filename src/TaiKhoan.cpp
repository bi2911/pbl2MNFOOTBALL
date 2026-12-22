#include "TaiKhoan.h"

TaiKhoan::TaiKhoan()
    : ThucThe(0), username(""), password(""), maKhachHang(-1), trangThai(true)
{
}

TaiKhoan::TaiKhoan(
    int id,
    const Chuoi& username,
    const Chuoi& password,
    int maKhachHang,
    bool trangThai
)
    : ThucThe(id), username(username), password(password),
      maKhachHang(maKhachHang), trangThai(trangThai)
{
}

const Chuoi& TaiKhoan::getUsername() const noexcept
{
    return username;
}

const Chuoi& TaiKhoan::getPassword() const noexcept
{
    return password;
}

int TaiKhoan::getMaKhachHang() const noexcept
{
    return maKhachHang;
}

bool TaiKhoan::getTrangThai() const noexcept
{
    return trangThai;
}

void TaiKhoan::setPassword(const Chuoi& matKhauMoi)
{
    password = matKhauMoi;
}

void TaiKhoan::setTrangThai(bool tt) noexcept
{
    trangThai = tt;
}

void TaiKhoan::setMaKhachHang(int mkh) noexcept
{
    maKhachHang = mkh;
}

bool TaiKhoan::kiemTraMatKhau(const Chuoi& matKhauNhap) const
{
    return matKhauNhap == password;
}

Chuoi TaiKhoan::sangCsv() const
{
    return Chuoi::tuSo(id) + "," + username + "," + password + "," +
           getRole() + "," + Chuoi::tuSo(maKhachHang) + "," + (trangThai ? "1" : "0");
}

void TaiKhoan::inRa(std::ostream& os) const
{
    os << "TaiKhoan(id=" << id << ", user=" << username
       << ", role=" << getRole() << ", active=" << (trangThai ? "1" : "0") << ")";
}

TaiKhoan* taoTaiKhoan(int id, const Chuoi& username, const Chuoi& password,
                      const Chuoi& role, int maKhachHang, bool trangThai)
{
    if (role == "ADMIN")
    {
        return new TaiKhoanAdmin(id, username, password, maKhachHang, trangThai);
    }
    else if (role == "STAFF")
    {
        return new TaiKhoanNhanVien(id, username, password, maKhachHang, trangThai);
    }
    else
    {
        return new TaiKhoanKhachHang(id, username, password, maKhachHang, trangThai);
    }
}
