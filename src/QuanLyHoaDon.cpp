#include "QuanLyHoaDon.h"
#include "QuanLyDichVu.h"
#include "QuanLyDatSan.h"
#include "QuanLyKhachHang.h"
#include "tienich/Tien.h"
#include "tienich/Ngay.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <filesystem>

QuanLyHoaDon::QuanLyHoaDon(QuanLyDichVu& quanLyDichVu,
                           QuanLyDatSan& quanLyDatSan,
                           QuanLyKhachHang* quanLyKhachHang)
    : quanLyDichVu(quanLyDichVu),
      quanLyDatSan(quanLyDatSan),
      quanLyKhachHang(quanLyKhachHang)
{
}

void QuanLyHoaDon::capNhatTong(HoaDon& hd)
{
    double tienDV = hd.tinhTienDichVu(quanLyDichVu.getDanhSach());
    hd.setTienDichVu(tienDV);

    const DatSan* ds = quanLyDatSan.timTheoId(hd.getMaDatSan());
    if (ds)
        hd.setTienSan(ds->getTongTien());

    hd.tinhTongTien();
}

bool QuanLyHoaDon::taoHoaDon(int maHoaDon, int maDatSan)
{
    if (tonTai(maHoaDon))
        return false;

    if (timTheoMaDatSan(maDatSan) != nullptr)
        return false;

    const DatSan* ds = quanLyDatSan.timTheoId(maDatSan);
    if (!ds || ds->getTrangThai() == "CANCELLED")
        return false;

    HoaDon hd(maHoaDon, maDatSan, ds->getTongTien());
    danhSach.them(hd);
    return true;
}

int QuanLyHoaDon::taoHoaDonChoDatSan(int maDatSan)
{
    HoaDon* tonTai = timTheoMaDatSan(maDatSan);
    if (tonTai)
        return tonTai->getId();

    const DatSan* ds = quanLyDatSan.timTheoId(maDatSan);
    if (!ds || ds->getTrangThai() == "CANCELLED")
        return -1;

    int newId = sinhIdMoi();
    HoaDon hd(newId, maDatSan, ds->getTongTien());
    danhSach.them(hd);
    return newId;
}

bool QuanLyHoaDon::dichVuDangDuocSuDung(int maDichVu) const
{
    for (const HoaDon& hd : danhSach)
    {
        for (const ChiTietDichVu& ct : hd.getChiTietDichVu())
        {
            if (ct.getMaDichVu() == maDichVu)
                return true;
        }
    }
    return false;
}

void QuanLyHoaDon::themHoaDon(const HoaDon& hoaDon)
{
    danhSach.them(hoaDon);
}

bool QuanLyHoaDon::xoaHoaDon(int id)
{
    return xoaTheoId(id);
}

bool QuanLyHoaDon::themDichVuVaoHoaDon(int maHoaDon, int maDichVu, int soLuong)
{
    HoaDon* hd = timTheoId(maHoaDon);
    if (!hd) return false;

    if (hd->getTrangThai() == "PAID")
        return false;

    if (soLuong <= 0)
        return false;

    if (quanLyDichVu.timTheoId(maDichVu) == nullptr)
        return false;

    bool found = false;
    for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
    {
        if (ct.getMaDichVu() == maDichVu)
        {
            found = true;
            break;
        }
    }

    if (found)
    {
        int currentQty = 0;
        for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
        {
            if (ct.getMaDichVu() == maDichVu)
            {
                currentQty = ct.getSoLuong();
                break;
            }
        }
        hd->capNhatSoLuongDichVu(maDichVu, currentQty + soLuong);
    }
    else
    {
        *hd += ChiTietDichVu(maDichVu, soLuong);
    }

    capNhatTong(*hd);
    return true;
}

bool QuanLyHoaDon::xoaDichVuKhoiHoaDon(int maHoaDon, int maDichVu)
{
    HoaDon* hd = timTheoId(maHoaDon);
    if (!hd) return false;

    if (hd->getTrangThai() == "PAID")
        return false;

    *hd -= maDichVu;
    capNhatTong(*hd);
    return true;
}

bool QuanLyHoaDon::capNhatSoLuongDichVu(int maHoaDon, int maDichVu, int soLuong)
{
    HoaDon* hd = timTheoId(maHoaDon);
    if (!hd) return false;

    if (hd->getTrangThai() == "PAID")
        return false;

    if (soLuong <= 0)
    {
        *hd -= maDichVu;
    }
    else
    {
        bool found = false;
        for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
        {
            if (ct.getMaDichVu() == maDichVu)
            {
                found = true;
                break;
            }
        }
        if (!found)
            return false;

        hd->capNhatSoLuongDichVu(maDichVu, soLuong);
    }

    capNhatTong(*hd);
    return true;
}

bool QuanLyHoaDon::thanhToan(int maHoaDon, const Chuoi& ngayThanhToan)
{
    HoaDon* hd = timTheoId(maHoaDon);
    if (!hd || hd->getTrangThai() == "PAID")
        return false;

    DatSan* ds = quanLyDatSan.timTheoId(hd->getMaDatSan());
    if (ds && ds->getTrangThai() == "CANCELLED")
        return false;

    Chuoi ngayChuan;
    try
    {
        ngayChuan = Ngay::tuChuoi(ngayThanhToan).sangChuoi(true);
    }
    catch (...)
    {
        return false;
    }

    capNhatTong(*hd);
    hd->setTrangThai("PAID");
    hd->setNgayThanhToan(ngayChuan);

    if (ds)
    {
        ds->setTrangThai("COMPLETED");
        if (quanLyKhachHang)
        {
            // Quy tac tich diem nam trong BLL: 10.000d tong hoa don = 1 diem
            quanLyKhachHang->congDiemTichLuy(ds->getMaKhachHang(), hd->getTongTien());
        }
    }
    return true;
}

HoaDon* QuanLyHoaDon::timTheoMaDatSan(int maDatSan)
{
    for (HoaDon& hd : danhSach)
    {
        if (hd.getMaDatSan() == maDatSan)
            return &hd;
    }
    return nullptr;
}

const HoaDon* QuanLyHoaDon::timTheoMaDatSan(int maDatSan) const
{
    for (const HoaDon& hd : danhSach)
    {
        if (hd.getMaDatSan() == maDatSan)
            return &hd;
    }
    return nullptr;
}

DanhSach<HoaDon*> QuanLyHoaDon::layHoaDonChuaThanhToan()
{
    return locConTro([](const HoaDon& hd) {
        return hd.getTrangThai() != "PAID";
    });
}

DanhSach<const HoaDon*> QuanLyHoaDon::layHoaDonChuaThanhToan() const
{
    return locConTro([](const HoaDon& hd) {
        return hd.getTrangThai() != "PAID";
    });
}

DanhSach<HoaDon*> QuanLyHoaDon::layHoaDonDaThanhToan()
{
    return locConTro([](const HoaDon& hd) {
        return hd.getTrangThai() == "PAID";
    });
}

DanhSach<const HoaDon*> QuanLyHoaDon::layHoaDonDaThanhToan() const
{
    return locConTro([](const HoaDon& hd) {
        return hd.getTrangThai() == "PAID";
    });
}

void QuanLyHoaDon::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH HOA DON ---\n";
    for (const HoaDon& hd : danhSach)
    {
        std::cout << "HoaDon(id=" << hd.getId() << ", datSan=" << hd.getMaDatSan()
                  << ", tienSan=" << Tien(hd.getTienSan())
                  << ", tienDV=" << Tien(hd.getTienDichVu())
                  << ", tong=" << Tien(hd.getTongTien())
                  << ", ngayTT=" << hd.getNgayThanhToan()
                  << ", tt=" << hd.getTrangThai() << ")\n";
    }
}

double QuanLyHoaDon::tinhDoanhThuTheoNgay(const Chuoi& ngay) const
{
    Ngay ngayCanLoc;
    try
    {
        ngayCanLoc = Ngay::tuChuoi(ngay);
    }
    catch (...)
    {
        return 0.0;
    }

    double tong = 0.0;
    for (const HoaDon& hd : danhSach)
    {
        if (hd.getTrangThai() == "PAID")
        {
            try
            {
                if (Ngay::tuChuoi(hd.getNgayThanhToan()) == ngayCanLoc)
                    tong += hd.getTongTien();
            }
            catch (...) {}
        }
    }
    return tong;
}

double QuanLyHoaDon::tinhDoanhThuTheoThang(int thang, int nam) const
{
    double tong = 0.0;
    for (const HoaDon& hd : danhSach)
    {
        if (hd.getTrangThai() == "PAID")
        {
            try
            {
                Ngay n = Ngay::tuChuoi(hd.getNgayThanhToan());
                if (n.getThang() == thang && n.getNam() == nam)
                {
                    tong += hd.getTongTien();
                }
            }
            catch (...) {}
        }
    }
    return tong;
}

double QuanLyHoaDon::tinhTongDoanhThu() const
{
    double tong = 0.0;
    for (const HoaDon& hd : danhSach)
    {
        if (hd.getTrangThai() == "PAID")
        {
            tong += hd.getTongTien();
        }
    }
    return tong;
}

bool QuanLyHoaDon::xuatHoaDonRaFile(int maHoaDon, const Chuoi& duongDan) const
{
    const HoaDon* hd = timTheoId(maHoaDon);
    if (!hd) return false;

    const DatSan* ds = quanLyDatSan.timTheoId(hd->getMaDatSan());

    std::filesystem::path p(duongDan.c_str());
    if (p.has_parent_path())
    {
        std::error_code ec;
        std::filesystem::create_directories(p.parent_path(), ec);
    }

    std::ofstream out(duongDan.c_str());
    if (!out.is_open()) return false;

    out << "====================================================\n";
    out << "           SAN BONG MINI FOOTBALL 24/7              \n";
    out << "                 HOA DON THANH TOAN                 \n";
    out << "====================================================\n";
    out << " Ma hoa don     : #" << hd->getId() << "\n";
    out << " Ma dat san     : #" << hd->getMaDatSan() << "\n";
    if (ds)
    {
        bool xuyenDem = false;
        try { xuyenDem = ds->getKhungGio().laXuyenDem(); } catch (...) {}
        out << " Ngay da        : " << ds->getNgay() << "\n";
        out << " Khung gio      : " << ds->getGioBatDau() << " - " << ds->getGioKetThuc()
            << (xuyenDem ? " (+1 ngay)" : "") << "\n";
        out << " Ma san         : #" << ds->getMaSan() << "\n";
        out << " Ma khach hang  : #" << ds->getMaKhachHang() << "\n";
    }
    out << " Ngay thanh toan: " << (hd->getNgayThanhToan().rong() ? "Chua TT" : hd->getNgayThanhToan().c_str()) << "\n";
    out << " Trang thai     : " << hd->getTrangThai() << "\n";
    out << "----------------------------------------------------\n";
    out << " CHI TIET DICH VU:\n";
    out << "----------------------------------------------------\n";

    for (const ChiTietDichVu& ct : hd->getChiTietDichVu())
    {
        const DichVu* dv = quanLyDichVu.timTheoId(ct.getMaDichVu());
        Chuoi tenDV = dv ? dv->getTenDichVu() : Chuoi("Dich vu #") + Chuoi::tuSo(ct.getMaDichVu());
        double donGia = dv ? dv->getDonGia() : 0.0;
        double thanhTien = ct.tinhThanhTien(donGia);

        out << " - " << tenDV << " x " << ct.getSoLuong()
            << " (" << Tien(donGia) << ") = " << Tien(thanhTien) << "\n";
    }

    if (hd->getChiTietDichVu().rong())
    {
        out << " (Khong su dung dich vu)\n";
    }

    out << "----------------------------------------------------\n";
    out << " Tien san       : " << Tien(hd->getTienSan()) << "\n";
    out << " Tien dich vu   : " << Tien(hd->getTienDichVu()) << "\n";
    out << " TONG CONG      : " << Tien(hd->getTongTien()) << "\n";
    out << "====================================================\n";
    out << "         CAM ON QUY KHACH VA HEN GAP LAI!           \n";
    out << "====================================================\n";

    out.close();
    return true;
}
