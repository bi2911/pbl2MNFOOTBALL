#pragma once

#include "model/Nguoi.h"
#include "model/HangThanhVien.h"

class KhachHang : public Nguoi
{
private:
    int diemTichLuy;
    HangThanhVien* hang;

    void capNhatHang()
    {
        delete hang;
        hang = taoHangTheoDiem(diemTichLuy);
    }

public:
    KhachHang();

    KhachHang(
        int id,
        const Chuoi& hoTen,
        const Chuoi& soDienThoai,
        const Chuoi& email,
        int diem = 0
    );

    // Rule of Three (quan ly con tro hang)
    KhachHang(const KhachHang& other);
    KhachHang(KhachHang&& other) noexcept;
    virtual ~KhachHang() override;
    KhachHang& operator=(const KhachHang& other);
    KhachHang& operator=(KhachHang&& other) noexcept;

    int getDiemTichLuy() const noexcept;
    void setDiemTichLuy(int diem);
    void congDiem(int diem);
    void congDiemTheoTien(double soTien);

    const HangThanhVien& getHang() const noexcept;
    double getTyLeGiamGia() const noexcept;
    Chuoi getTenHang() const;

    virtual Chuoi sangCsv() const override;
    virtual void inRa(std::ostream& os) const override;
};
