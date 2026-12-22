#include "QuanLyDatSan.h"
#include "BoDatSan.h"
#include "GiaGiamThanhVien.h"
#include <iostream>

QuanLyDatSan::QuanLyDatSan(QuanLySan& quanLySan,
                           QuanLyKhachHang& quanLyKhachHang,
                           const IChinhSachGia& chinhSachGia)
    : quanLySan(quanLySan),
      quanLyKhachHang(quanLyKhachHang),
      chinhSachGia(chinhSachGia)
{
}

void QuanLyDatSan::ghiVaoLich(const DatSan& ds)
{
    if (ds.getTrangThai() == "CANCELLED")
        return;

    lichSan.them(ds.getMaSan(), ds.getNgay(),
                 BoDatSan::phanTichGio(ds.getGioBatDau()),
                 BoDatSan::phanTichGio(ds.getGioKetThuc()),
                 ds.getId());
}

void QuanLyDatSan::xoaKhoiLich(const DatSan& ds)
{
    lichSan.xoa(ds.getMaSan(), ds.getNgay(),
                BoDatSan::phanTichGio(ds.getGioBatDau()),
                BoDatSan::phanTichGio(ds.getGioKetThuc()),
                ds.getId());
}

bool QuanLyDatSan::coTrungLich(int maSan,
                               const Chuoi& ngay,
                               const Chuoi& gioBatDau,
                               const Chuoi& gioKetThuc,
                               int ngoaiTruId) const
{
    return lichSan.biTrung(maSan, ngay,
                           BoDatSan::phanTichGio(gioBatDau),
                           BoDatSan::phanTichGio(gioKetThuc),
                           ngoaiTruId);
}

double QuanLyDatSan::tinhTienCoGiam(const SanBong& san,
                                    int maKhachHang,
                                    const Chuoi& gioBatDau,
                                    const Chuoi& gioKetThuc) const
{
    int pStart = BoDatSan::phanTichGio(gioBatDau);
    int pEnd   = BoDatSan::phanTichGio(gioKetThuc);
    if (pStart < 0 || pEnd < 0 || pEnd == pStart) return 0.0;

    const KhachHang* kh = quanLyKhachHang.timTheoId(maKhachHang);
    double tyLeGiam = kh ? kh->getTyLeGiamGia() : 0.0;

    // Decorator Pattern: boc Strategy tinh gia goc bang chiet khau hang thanh vien
    GiaGiamThanhVien giaSauGiam(&chinhSachGia, tyLeGiam);
    return giaSauGiam.tinhTien(san, pStart, pEnd);
}

bool QuanLyDatSan::themDatSan(const DatSan& datSan)
{
    if (!BoDatSan::ngayHopLe(datSan.getNgay()))
        return false;

    if (!BoDatSan::khoangGioHopLe(datSan.getGioBatDau(), datSan.getGioKetThuc()))
        return false;

    const SanBong* san = quanLySan.timTheoId(datSan.getMaSan());
    if (!san)
        return false;

    if (quanLyKhachHang.timTheoId(datSan.getMaKhachHang()) == nullptr)
        return false;

    if (datSan.getTrangThai() != "CANCELLED")
    {
        if (!san->getTrangThai())
            return false;

        if (coTrungLich(datSan.getMaSan(), datSan.getNgay(),
                        datSan.getGioBatDau(), datSan.getGioKetThuc(), -1))
            return false;
    }

    danhSach.them(datSan);
    ghiVaoLich(datSan);
    return true;
}

void QuanLyDatSan::themDatSanTho(const DatSan& datSan)
{
    danhSach.them(datSan);
    ghiVaoLich(datSan);
}

int QuanLyDatSan::taoDatSan(int maSan, int maKhachHang,
                            const Chuoi& ngay,
                            const Chuoi& gioBatDau,
                            const Chuoi& gioKetThuc)
{
    if (!BoDatSan::ngayHopLe(ngay))
        return -1;

    if (!BoDatSan::khoangGioHopLe(gioBatDau, gioKetThuc))
        return -1;

    const SanBong* san = quanLySan.timTheoId(maSan);
    if (!san || !san->getTrangThai())
        return -1;

    if (quanLyKhachHang.timTheoId(maKhachHang) == nullptr)
        return -1;

    if (coTrungLich(maSan, ngay, gioBatDau, gioKetThuc, -1))
        return -1;

    int newId = sinhIdMoi();
    double tien = tinhTienCoGiam(*san, maKhachHang, gioBatDau, gioKetThuc);

    DatSan ds(newId, maSan, maKhachHang, ngay, gioBatDau, gioKetThuc, tien, "BOOKED");
    danhSach.them(ds);
    ghiVaoLich(ds);
    return newId;
}

bool QuanLyDatSan::huyDatSan(int id)
{
    DatSan* ds = timTheoId(id);
    if (!ds || ds->getTrangThai() != "BOOKED")
        return false;

    xoaKhoiLich(*ds);
    ds->setTrangThai("CANCELLED");
    return true;
}

bool QuanLyDatSan::suaDatSan(int id,
                             const Chuoi& ngay,
                             const Chuoi& gioBatDau,
                             const Chuoi& gioKetThuc)
{
    DatSan* ds = timTheoId(id);
    if (!ds) return false;
    if (ds->getTrangThai() == "CANCELLED" || ds->getTrangThai() == "COMPLETED")
        return false;

    const SanBong* san = quanLySan.timTheoId(ds->getMaSan());
    if (!san || !san->getTrangThai()) return false;

    if (!BoDatSan::ngayHopLe(ngay)) return false;
    if (!BoDatSan::khoangGioHopLe(gioBatDau, gioKetThuc)) return false;

    if (coTrungLich(ds->getMaSan(), ngay, gioBatDau, gioKetThuc, id))
        return false;

    xoaKhoiLich(*ds);

    ds->setNgay(ngay);
    ds->setGioBatDau(gioBatDau);
    ds->setGioKetThuc(gioKetThuc);
    ds->setTongTien(tinhTienCoGiam(*san, ds->getMaKhachHang(), gioBatDau, gioKetThuc));

    ghiVaoLich(*ds);
    return true;
}

DanhSach<DatSan*> QuanLyDatSan::layDatSanTheoSan(int maSan)
{
    return locConTro([maSan](const DatSan& ds) {
        return ds.getMaSan() == maSan;
    });
}

DanhSach<const DatSan*> QuanLyDatSan::layDatSanTheoSan(int maSan) const
{
    return locConTro([maSan](const DatSan& ds) {
        return ds.getMaSan() == maSan;
    });
}

DanhSach<DatSan*> QuanLyDatSan::layDatSanTheoKhachHang(int maKhachHang)
{
    return locConTro([maKhachHang](const DatSan& ds) {
        return ds.getMaKhachHang() == maKhachHang;
    });
}

DanhSach<const DatSan*> QuanLyDatSan::layDatSanTheoKhachHang(int maKhachHang) const
{
    return locConTro([maKhachHang](const DatSan& ds) {
        return ds.getMaKhachHang() == maKhachHang;
    });
}

bool QuanLyDatSan::kiemTraTrungLich(int maSan,
                                    const Chuoi& ngay,
                                    const Chuoi& gioBatDau,
                                    const Chuoi& gioKetThuc,
                                    int ngoaiTruId) const
{
    return coTrungLich(maSan, ngay, gioBatDau, gioKetThuc, ngoaiTruId);
}

bool QuanLyDatSan::kiemTraSanTrong(int maSan,
                                   const Chuoi& ngay,
                                   const Chuoi& gioBatDau,
                                   const Chuoi& gioKetThuc,
                                   int ngoaiTruId) const
{
    return !coTrungLich(maSan, ngay, gioBatDau, gioKetThuc, ngoaiTruId);
}

double QuanLyDatSan::tinhTienTheoGio(int maSan,
                                     const Chuoi& gioBatDau,
                                     const Chuoi& gioKetThuc) const
{
    const SanBong* san = quanLySan.timTheoId(maSan);
    if (!san) return 0.0;

    int pStart = BoDatSan::phanTichGio(gioBatDau);
    int pEnd   = BoDatSan::phanTichGio(gioKetThuc);
    if (pStart < 0 || pEnd < 0 || pEnd == pStart) return 0.0;

    return chinhSachGia.tinhTien(*san, pStart, pEnd);
}

double QuanLyDatSan::tinhTienTheoGioChoKhach(int maSan,
                                             int maKhachHang,
                                             const Chuoi& gioBatDau,
                                             const Chuoi& gioKetThuc) const
{
    const SanBong* san = quanLySan.timTheoId(maSan);
    if (!san) return 0.0;
    return tinhTienCoGiam(*san, maKhachHang, gioBatDau, gioKetThuc);
}

double QuanLyDatSan::tinhTienDatSan(const DatSan& datSan) const
{
    return tinhTienTheoGio(datSan.getMaSan(), datSan.getGioBatDau(), datSan.getGioKetThuc());
}

bool QuanLyDatSan::apDungTienDatSan(int id)
{
    DatSan* ds = timTheoId(id);
    if (!ds) return false;

    const SanBong* san = quanLySan.timTheoId(ds->getMaSan());
    if (!san) return false;

    ds->setTongTien(tinhTienCoGiam(*san, ds->getMaKhachHang(),
                                   ds->getGioBatDau(), ds->getGioKetThuc()));
    return true;
}

void QuanLyDatSan::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH DAT SAN ---\n";
    for (const DatSan& ds : danhSach)
    {
        std::cout << ds << "\n";
    }
}
