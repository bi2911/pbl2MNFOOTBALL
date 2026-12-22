#include "GiaTheoTungGio.h"
#include "SanBong.h"
#include "ctdl/ThuatToan.h"

GiaTheoTungGio::GiaTheoTungGio()
{
    for (int gio = 0; gio < SO_GIO; ++gio)
    {
        if (gio < 6)        giaTungGio[gio] = 80000;
        else if (gio < 16)  giaTungGio[gio] = 100000;
        else if (gio < 18)  giaTungGio[gio] = 130000;
        else if (gio < 22)  giaTungGio[gio] = 150000;
        else                giaTungGio[gio] = 100000;
    }
}

bool GiaTheoTungGio::datGia(int gio, double gia)
{
    if (gio < 0 || gio >= SO_GIO || gia < 0)
        return false;
    giaTungGio[gio] = gia;
    return true;
}

double GiaTheoTungGio::layGia(int gio) const
{
    if (gio < 0 || gio >= SO_GIO)
        return 0.0;
    return giaTungGio[gio];
}

double GiaTheoTungGio::tinhTien(const SanBong& san,
                                int phutBatDau,
                                int phutKetThuc) const
{
    auto tinhDoan = [&](int bd, int kt) -> double {
        double tongDoan = 0.0;
        for (int gio = 0; gio < SO_GIO; ++gio)
        {
            int dauGio  = gio * 60;
            int cuoiGio = dauGio + 60;

            int tu  = ThuatToan::lonNhat(bd, dauGio);
            int den = ThuatToan::nhoNhat(kt, cuoiGio);

            if (den > tu)
                tongDoan += (den - tu) / 60.0 * giaTungGio[gio];
        }
        return tongDoan;
    };

    double tong = 0.0;
    if (phutKetThuc > phutBatDau)
    {
        tong = tinhDoan(phutBatDau, phutKetThuc);
    }
    else if (phutKetThuc < phutBatDau)
    {
        // Xuyen dem: tinh [phutBatDau, 24:00) va [00:00, phutKetThuc)
        tong = tinhDoan(phutBatDau, 1440) + tinhDoan(0, phutKetThuc);
    }

    return tong * san.getHeSoGia();
}
