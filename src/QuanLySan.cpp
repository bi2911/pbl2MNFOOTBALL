#include "QuanLySan.h"
#include <iostream>

QuanLySan::QuanLySan(const QuanLySan& other)
{
    for (const SanBong* san : other.danhSachSan)
    {
        if (san)
            danhSachSan.them(san->saoChep());
    }
}

QuanLySan::QuanLySan(QuanLySan&& other) noexcept
    : danhSachSan(std::move(other.danhSachSan))
{
}

QuanLySan::~QuanLySan()
{
    for (SanBong* san : danhSachSan)
    {
        delete san;
    }
    danhSachSan.xoaHet();
}

QuanLySan& QuanLySan::operator=(const QuanLySan& other)
{
    if (this != &other)
    {
        for (SanBong* san : danhSachSan)
            delete san;
        danhSachSan.xoaHet();

        for (const SanBong* san : other.danhSachSan)
        {
            if (san)
                danhSachSan.them(san->saoChep());
        }
    }
    return *this;
}

QuanLySan& QuanLySan::operator=(QuanLySan&& other) noexcept
{
    if (this != &other)
    {
        for (SanBong* san : danhSachSan)
            delete san;
        danhSachSan = std::move(other.danhSachSan);
    }
    return *this;
}

bool QuanLySan::themSan(SanBong* sanBong)
{
    if (!sanBong) return false;
    if (tonTai(sanBong->getId())) return false;
    if (sanBong->getTenSan().rong()) return false;
    if (timTheoTen(sanBong->getTenSan()) != nullptr) return false;

    danhSachSan.them(sanBong);
    return true;
}


int QuanLySan::sinhIdMoi() const
{
    int maxId = 0;
    for (const SanBong* san : danhSachSan)
    {
        if (san && san->getId() > maxId)
            maxId = san->getId();
    }
    return maxId + 1;
}

bool QuanLySan::xoaSan(int id)
{
    for (int i = 0; i < danhSachSan.kichThuoc(); ++i)
    {
        if (danhSachSan[i] && danhSachSan[i]->getId() == id)
        {
            delete danhSachSan[i];
            danhSachSan.xoaTai(i);
            return true;
        }
    }
    return false;
}

bool QuanLySan::suaSan(int id, const Chuoi& tenSan, const Chuoi& loaiSan)
{
    SanBong* cu = timTheoId(id);
    if (!cu) return false;
    if (tenSan.rong()) return false;
    if (loaiSan != "5" && loaiSan != "7" && loaiSan != "11" &&
        loaiSan != "San 5 nguoi" && loaiSan != "San 7 nguoi" && loaiSan != "San 11 nguoi")
        return false;

    SanBong* trungTen = timTheoTen(tenSan);
    if (trungTen && trungTen->getId() != id) return false;

    bool trangThaiHienTai = cu->getTrangThai();
    SanBong* moi = taoSanBongTho(id, tenSan, loaiSan, trangThaiHienTai);
    if (!moi) return false;

    for (int i = 0; i < danhSachSan.kichThuoc(); ++i)
    {
        if (danhSachSan[i] && danhSachSan[i]->getId() == id)
        {
            delete danhSachSan[i];
            danhSachSan[i] = moi;
            return true;
        }
    }
    delete moi;
    return false;
}

SanBong* QuanLySan::timTheoId(int id)
{
    for (SanBong* san : danhSachSan)
    {
        if (san && san->getId() == id)
            return san;
    }
    return nullptr;
}

const SanBong* QuanLySan::timTheoId(int id) const
{
    for (const SanBong* san : danhSachSan)
    {
        if (san && san->getId() == id)
            return san;
    }
    return nullptr;
}

SanBong* QuanLySan::timTheoTen(const Chuoi& tenSan)
{
    for (SanBong* san : danhSachSan)
    {
        if (san && san->getTenSan() == tenSan)
            return san;
    }
    return nullptr;
}

const SanBong* QuanLySan::timTheoTen(const Chuoi& tenSan) const
{
    for (const SanBong* san : danhSachSan)
    {
        if (san && san->getTenSan() == tenSan)
            return san;
    }
    return nullptr;
}

bool QuanLySan::tonTai(int id) const
{
    return timTheoId(id) != nullptr;
}

bool QuanLySan::capNhatTrangThai(int id, bool trangThai)
{
    SanBong* san = timTheoId(id);
    if (!san) return false;
    san->setTrangThai(trangThai);
    return true;
}

void QuanLySan::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH SAN BONG ---\n";
    for (const SanBong* san : danhSachSan)
    {
        if (san) std::cout << *san << "\n";
    }
}

const QuanLySan::DanhSachSan& QuanLySan::getDanhSach() const noexcept
{
    return danhSachSan;
}

QuanLySan::DanhSachSan& QuanLySan::getDanhSach() noexcept
{
    return danhSachSan;
}
