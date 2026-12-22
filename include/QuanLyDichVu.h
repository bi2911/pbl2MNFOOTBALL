#pragma once

#include "quanly/QuanLy.h"
#include "DichVu.h"

class QuanLyDichVu : public QuanLy<DichVu>
{
public:
    QuanLyDichVu() = default;

    bool themDichVu(const DichVu& dichVu);
    bool xoaDichVu(int id);
    bool suaDichVu(int id, const Chuoi& tenDichVu, double donGia);

    DichVu* timTheoTen(const Chuoi& tenDichVu);
    const DichVu* timTheoTen(const Chuoi& tenDichVu) const;

    void hienThiDanhSach() const;
};
