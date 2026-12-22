#pragma once

#include "IChinhSachGia.h"

class GiaTheoTungGio : public IChinhSachGia
{
private:
    static const int SO_GIO = 24;
    double giaTungGio[SO_GIO];

public:
    GiaTheoTungGio();

    bool   datGia(int gio, double gia);
    double layGia(int gio) const;

    double tinhTien(const SanBong& san,
                    int phutBatDau,
                    int phutKetThuc) const override;
};
