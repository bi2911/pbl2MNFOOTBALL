#include "SessionManager.h"

SessionManager::SessionManager()
    : loggedIn(false), accountId(-1), username(""), role(""), maKhachHang(-1)
{
}

bool SessionManager::login(const TaiKhoan& tk)
{
    if (!tk.getTrangThai())
        return false;

    loggedIn    = true;
    accountId   = tk.getId();
    username    = tk.getUsername();
    role        = tk.getRole();
    maKhachHang = tk.getMaKhachHang();
    return true;
}

void SessionManager::logout()
{
    loggedIn    = false;
    accountId   = -1;
    username    = "";
    role        = "";
    maKhachHang = -1;
}

bool SessionManager::isLoggedIn() const noexcept
{
    return loggedIn;
}

int SessionManager::getAccountId() const noexcept
{
    return accountId;
}

const Chuoi& SessionManager::getUsername() const noexcept
{
    return username;
}

const Chuoi& SessionManager::getRole() const noexcept
{
    return role;
}

int SessionManager::getMaKhachHang() const noexcept
{
    return maKhachHang;
}

bool SessionManager::isAdmin() const noexcept
{
    return loggedIn && role == "ADMIN";
}

bool SessionManager::isStaff() const noexcept
{
    return loggedIn && role == "STAFF";
}

bool SessionManager::isCustomer() const noexcept
{
    return loggedIn && role == "CUSTOMER";
}

bool SessionManager::canAccessDatSan(const DatSan& ds) const
{
    if (!loggedIn)
        return false;
    if (isAdmin() || isStaff())
        return true;
    return ds.getMaKhachHang() == maKhachHang;
}

bool SessionManager::canAccessHoaDon(const HoaDon&, const DatSan& ds) const
{
    if (!loggedIn)
        return false;
    if (isAdmin() || isStaff())
        return true;
    return ds.getMaKhachHang() == maKhachHang;
}

int SessionManager::getMaKhachHangForBooking() const noexcept
{
    return maKhachHang;
}
