#pragma once

class ChiTietDichVu
{
private:
    int maDichVu;
    int soLuong;

public:
    ChiTietDichVu();

    ChiTietDichVu(int maDichVu, int soLuong);

    int getMaDichVu() const;
    int getSoLuong() const;

    void setSoLuong(int soLuong);

    double tinhThanhTien(double donGia) const;

    bool operator==(const ChiTietDichVu& o) const
    {
        return maDichVu == o.maDichVu && soLuong == o.soLuong;
    }

    bool operator!=(const ChiTietDichVu& o) const
    {
        return !(*this == o);
    }
};

