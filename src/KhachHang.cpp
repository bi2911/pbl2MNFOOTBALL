#include "KhachHang.h"

KhachHang::KhachHang()
    : Nguoi(0, "", "", ""), diemTichLuy(0), hang(new HangDong())
{
}

KhachHang::KhachHang(
    int id,
    const Chuoi& hoTen,
    const Chuoi& soDienThoai,
    const Chuoi& email,
    int diem
)
    : Nguoi(id, hoTen, soDienThoai, email), diemTichLuy(diem), hang(taoHangTheoDiem(diem))
{
}

KhachHang::KhachHang(const KhachHang& other)
    : Nguoi(other.id, other.hoTen, other.soDienThoai, other.email),
      diemTichLuy(other.diemTichLuy),
      hang(other.hang ? other.hang->saoChep() : new HangDong())
{
}

KhachHang::KhachHang(KhachHang&& other) noexcept
    : Nguoi(other.id, std::move(other.hoTen), std::move(other.soDienThoai), std::move(other.email)),
      diemTichLuy(other.diemTichLuy),
      hang(other.hang)
{
    other.hang = nullptr;
    other.diemTichLuy = 0;
}

KhachHang::~KhachHang()
{
    delete hang;
}

KhachHang& KhachHang::operator=(const KhachHang& other)
{
    if (this != &other)
    {
        id = other.id;
        hoTen = other.hoTen;
        soDienThoai = other.soDienThoai;
        email = other.email;
        diemTichLuy = other.diemTichLuy;

        delete hang;
        hang = other.hang ? other.hang->saoChep() : new HangDong();
    }
    return *this;
}

KhachHang& KhachHang::operator=(KhachHang&& other) noexcept
{
    if (this != &other)
    {
        id = other.id;
        hoTen = std::move(other.hoTen);
        soDienThoai = std::move(other.soDienThoai);
        email = std::move(other.email);
        diemTichLuy = other.diemTichLuy;

        delete hang;
        hang = other.hang;

        other.hang = nullptr;
        other.diemTichLuy = 0;
    }
    return *this;
}

int KhachHang::getDiemTichLuy() const noexcept
{
    return diemTichLuy;
}

void KhachHang::setDiemTichLuy(int diem)
{
    diemTichLuy = (diem < 0) ? 0 : diem;
    capNhatHang();
}

void KhachHang::congDiem(int diem)
{
    if (diem > 0)
    {
        diemTichLuy += diem;
        capNhatHang();
    }
}

void KhachHang::congDiemTheoTien(double soTien)
{
    if (soTien > 0.0)
    {
        // 10.000d = 1 diem
        int diemMoi = static_cast<int>(soTien / 10000.0);
        congDiem(diemMoi);
    }
}

const HangThanhVien& KhachHang::getHang() const noexcept
{
    return *hang;
}

double KhachHang::getTyLeGiamGia() const noexcept
{
    return hang ? hang->getTyLeGiam() : 0.0;
}

Chuoi KhachHang::getTenHang() const
{
    return hang ? hang->getTenHang() : Chuoi("Dong");
}

Chuoi KhachHang::sangCsv() const
{
    return Chuoi::tuSo(id) + "," + hoTen + "," + soDienThoai + "," + email + "," + Chuoi::tuSo(diemTichLuy);
}

void KhachHang::inRa(std::ostream& os) const
{
    os << "KhachHang(id=" << id << ", hoTen=" << hoTen
       << ", sdt=" << soDienThoai << ", hang=" << getTenHang()
       << ", diem=" << diemTichLuy << ")";
}
