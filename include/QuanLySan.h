#pragma once

#include "SanBong.h"
#include "CacLoaiSan.h"
#include "ctdl/DanhSach.h"

class QuanLySan
{
public:
    using DanhSachSan = DanhSach<SanBong*>;

private:
    DanhSachSan danhSachSan;

public:
    QuanLySan() = default;

    // Rule of Three (quan ly mang con tro da hinh voi saoChep())
    QuanLySan(const QuanLySan& other);
    QuanLySan(QuanLySan&& other) noexcept;
    ~QuanLySan();
    QuanLySan& operator=(const QuanLySan& other);
    QuanLySan& operator=(QuanLySan&& other) noexcept;

    bool themSan(SanBong* sanBong);

    int sinhIdMoi() const;

    bool xoaSan(int id);

    bool suaSan(int id,
                const Chuoi& tenSan,
                const Chuoi& loaiSan);

    SanBong* timTheoId(int id);
    const SanBong* timTheoId(int id) const;

    SanBong* timTheoTen(const Chuoi& tenSan);
    const SanBong* timTheoTen(const Chuoi& tenSan) const;

    bool tonTai(int id) const;

    bool capNhatTrangThai(int id, bool trangThai);

    void hienThiDanhSach() const;

    const DanhSachSan& getDanhSach() const noexcept;
    DanhSachSan& getDanhSach() noexcept;
};
