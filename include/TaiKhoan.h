#pragma once

#include "model/ThucThe.h"
#include "ctdl/Chuoi.h"

enum class Quyen
{
    XEM_SAN,
    DAT_SAN,
    XEM_HOA_DON,
    QUAN_LY_SAN,
    QUAN_LY_DAT_SAN,
    QUAN_LY_HOA_DON,
    QUAN_LY_DICH_VU,
    QUAN_LY_TAI_KHOAN,
    XEM_THONG_KE
};

class TaiKhoan : public ThucThe
{
protected:
    Chuoi username;
    Chuoi password;
    int maKhachHang;
    bool trangThai;

public:
    TaiKhoan();

    TaiKhoan(
        int id,
        const Chuoi& username,
        const Chuoi& password,
        int maKhachHang = -1,
        bool trangThai = true
    );

    virtual ~TaiKhoan() override = default;

    const Chuoi& getUsername() const noexcept;
    const Chuoi& getPassword() const noexcept;
    int getMaKhachHang() const noexcept;
    bool getTrangThai() const noexcept;

    void setPassword(const Chuoi& matKhauMoi);
    void setTrangThai(bool tt) noexcept;
    void setMaKhachHang(int mkh) noexcept;

    bool kiemTraMatKhau(const Chuoi& matKhauNhap) const;

    virtual Chuoi getRole() const = 0;
    virtual bool coQuyen(Quyen quyen) const = 0;
    virtual TaiKhoan* saoChep() const = 0;

    virtual Chuoi sangCsv() const override;
    virtual void inRa(std::ostream& os) const override;
};

class TaiKhoanAdmin : public TaiKhoan
{
public:
    TaiKhoanAdmin(int id, const Chuoi& u, const Chuoi& p, int mkh = -1, bool tt = true)
        : TaiKhoan(id, u, p, mkh, tt) {}

    virtual Chuoi getRole() const override { return "ADMIN"; }
    virtual bool coQuyen(Quyen) const override { return true; }
    virtual TaiKhoan* saoChep() const override { return new TaiKhoanAdmin(*this); }
};

class TaiKhoanNhanVien : public TaiKhoan
{
public:
    TaiKhoanNhanVien(int id, const Chuoi& u, const Chuoi& p, int mkh = -1, bool tt = true)
        : TaiKhoan(id, u, p, mkh, tt) {}

    virtual Chuoi getRole() const override { return "STAFF"; }
    virtual bool coQuyen(Quyen quyen) const override
    {
        return quyen != Quyen::QUAN_LY_TAI_KHOAN && quyen != Quyen::XEM_THONG_KE;
    }
    virtual TaiKhoan* saoChep() const override { return new TaiKhoanNhanVien(*this); }
};

class TaiKhoanKhachHang : public TaiKhoan
{
public:
    TaiKhoanKhachHang(int id, const Chuoi& u, const Chuoi& p, int mkh, bool tt = true)
        : TaiKhoan(id, u, p, mkh, tt) {}

    virtual Chuoi getRole() const override { return "CUSTOMER"; }
    virtual bool coQuyen(Quyen quyen) const override
    {
        return quyen == Quyen::XEM_SAN || quyen == Quyen::DAT_SAN || quyen == Quyen::XEM_HOA_DON;
    }
    virtual TaiKhoan* saoChep() const override { return new TaiKhoanKhachHang(*this); }
};

TaiKhoan* taoTaiKhoan(int id, const Chuoi& username, const Chuoi& password,
                      const Chuoi& role, int maKhachHang, bool trangThai = true);
