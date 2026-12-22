#pragma once

#include "IChinhSachGia.h"

/**
 * @brief Ap dung mau thiet ke Decorator (Decorator Pattern):
 * GiaGiamThanhVien boc mot IChinhSachGia (Strategy) va ap dung ty le giam gia
 * tuong ung voi hang thanh vien cua khach hang.
 */
class GiaGiamThanhVien : public IChinhSachGia
{
private:
    const IChinhSachGia* chinhSachGoc;
    double tyLeGiamGia; // Vi du: 0.0 (Dong), 0.05 (Bac), 0.10 (Vang)

public:
    GiaGiamThanhVien(const IChinhSachGia* goc, double tyLeGiam)
        : chinhSachGoc(goc), tyLeGiamGia(tyLeGiam) {}

    double tinhTien(const SanBong& san,
                    int phutBatDau,
                    int phutKetThuc) const override
    {
        if (!chinhSachGoc) return 0.0;
        double giaGoc = chinhSachGoc->tinhTien(san, phutBatDau, phutKetThuc);
        double tiLe = (tyLeGiamGia >= 0.0 && tyLeGiamGia <= 1.0) ? tyLeGiamGia : 0.0;
        return giaGoc * (1.0 - tiLe);
    }

    double getTyLeGiamGia() const { return tyLeGiamGia; }
};

