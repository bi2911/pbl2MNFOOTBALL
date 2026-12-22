#pragma once

class SanBong;

class IChinhSachGia
{
public:
    virtual ~IChinhSachGia() = default;

    virtual double tinhTien(const SanBong& san,
                            int phutBatDau,
                            int phutKetThuc) const = 0;
};
