#pragma once

#include "ctdl/Chuoi.h"
#include "TaiKhoan.h"
#include "DatSan.h"
#include "HoaDon.h"

class SessionManager
{
private:
    bool  loggedIn;
    int   accountId;
    Chuoi username;
    Chuoi role;
    int   maKhachHang;

public:
    SessionManager();

    bool login(const TaiKhoan& tk);
    void logout();

    bool         isLoggedIn()     const noexcept;
    int          getAccountId()   const noexcept;
    const Chuoi& getUsername()    const noexcept;
    const Chuoi& getRole()        const noexcept;
    int          getMaKhachHang() const noexcept;

    bool isAdmin()    const noexcept;
    bool isStaff()    const noexcept;
    bool isCustomer() const noexcept;

    bool canAccessDatSan(const DatSan& ds) const;
    bool canAccessHoaDon(const HoaDon& hd, const DatSan& ds) const;

    int getMaKhachHangForBooking() const noexcept;
};
