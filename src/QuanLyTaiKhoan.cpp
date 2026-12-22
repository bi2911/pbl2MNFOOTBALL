#include "QuanLyTaiKhoan.h"
#include "Validator.h"
#include <iostream>

QuanLyTaiKhoan::QuanLyTaiKhoan(const QuanLyTaiKhoan& other)
{
    for (const TaiKhoan* tk : other.danhSachTaiKhoan)
    {
        if (tk)
            danhSachTaiKhoan.them(tk->saoChep());
    }
}

QuanLyTaiKhoan::QuanLyTaiKhoan(QuanLyTaiKhoan&& other) noexcept
    : danhSachTaiKhoan(std::move(other.danhSachTaiKhoan))
{
}

QuanLyTaiKhoan::~QuanLyTaiKhoan()
{
    for (TaiKhoan* tk : danhSachTaiKhoan)
    {
        delete tk;
    }
    danhSachTaiKhoan.xoaHet();
}

QuanLyTaiKhoan& QuanLyTaiKhoan::operator=(const QuanLyTaiKhoan& other)
{
    if (this != &other)
    {
        for (TaiKhoan* tk : danhSachTaiKhoan)
            delete tk;
        danhSachTaiKhoan.xoaHet();

        for (const TaiKhoan* tk : other.danhSachTaiKhoan)
        {
            if (tk)
                danhSachTaiKhoan.them(tk->saoChep());
        }
    }
    return *this;
}

QuanLyTaiKhoan& QuanLyTaiKhoan::operator=(QuanLyTaiKhoan&& other) noexcept
{
    if (this != &other)
    {
        for (TaiKhoan* tk : danhSachTaiKhoan)
            delete tk;
        danhSachTaiKhoan = std::move(other.danhSachTaiKhoan);
    }
    return *this;
}

int QuanLyTaiKhoan::sinhIdMoi() const
{
    int maxId = 0;
    for (const TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk && tk->getId() > maxId)
            maxId = tk->getId();
    }
    return maxId + 1;
}

Chuoi QuanLyTaiKhoan::kiemTraUsername(const Chuoi& username)
{
    if (username.rong())
        return "Username khong duoc de trong.";

    Chuoi trimmed = username.catKhoangTrang();
    if (trimmed.rong())
        return "Username khong hop le (chi chua khoang trang).";
    if (trimmed.doDai() < 3)
        return "Username phai co it nhat 3 ky tu.";
    return "";
}

Chuoi QuanLyTaiKhoan::kiemTraPassword(const Chuoi& password)
{
    if (password.rong())
        return "Mat khau khong duoc de trong.";
    if (password.doDai() < 4)
        return "Mat khau phai co it nhat 4 ky tu.";
    return "";
}

Chuoi QuanLyTaiKhoan::kiemTraHoTen(const Chuoi& hoTen)
{
    if (hoTen.rong())
        return "Ho ten khong duoc de trong.";
    if (!Validator::hoTenHopLe(hoTen))
        return "Ho ten khong hop le.";
    return "";
}

Chuoi QuanLyTaiKhoan::kiemTraSoDienThoai(const Chuoi& sdt)
{
    if (sdt.rong())
        return "So dien thoai khong duoc de trong.";
    if (!Validator::soDienThoaiHopLe(sdt))
        return "So dien thoai khong hop le (9-15 chu so).";
    return "";
}

Chuoi QuanLyTaiKhoan::kiemTraEmail(const Chuoi& email)
{
    if (email.rong())
        return "Email khong duoc de trong.";
    if (!Validator::emailHopLe(email))
        return "Email khong hop le.";
    return "";
}

void QuanLyTaiKhoan::themTaiKhoan(TaiKhoan* taiKhoan)
{
    if (taiKhoan)
        danhSachTaiKhoan.them(taiKhoan);
}

bool QuanLyTaiKhoan::xoaTaiKhoan(int id)
{
    for (int i = 0; i < danhSachTaiKhoan.kichThuoc(); ++i)
    {
        if (danhSachTaiKhoan[i] && danhSachTaiKhoan[i]->getId() == id)
        {
            delete danhSachTaiKhoan[i];
            danhSachTaiKhoan.xoaTai(i);
            return true;
        }
    }
    return false;
}

TaiKhoan* QuanLyTaiKhoan::timTheoId(int id)
{
    for (TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk && tk->getId() == id)
            return tk;
    }
    return nullptr;
}

const TaiKhoan* QuanLyTaiKhoan::timTheoId(int id) const
{
    for (const TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk && tk->getId() == id)
            return tk;
    }
    return nullptr;
}

TaiKhoan* QuanLyTaiKhoan::timTheoUsername(const Chuoi& username)
{
    for (TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk && tk->getUsername() == username)
            return tk;
    }
    return nullptr;
}

const TaiKhoan* QuanLyTaiKhoan::timTheoUsername(const Chuoi& username) const
{
    for (const TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk && tk->getUsername() == username)
            return tk;
    }
    return nullptr;
}

bool QuanLyTaiKhoan::usernameTonTai(const Chuoi& username) const
{
    return timTheoUsername(username) != nullptr;
}

TaiKhoan* QuanLyTaiKhoan::dangNhap(const Chuoi& username, const Chuoi& password)
{
    TaiKhoan* tk = timTheoUsername(username);
    if (!tk) return nullptr;

    if (!tk->kiemTraMatKhau(password))
        return nullptr;

    return tk;
}

bool QuanLyTaiKhoan::doiMatKhau(int id,
                                const Chuoi& matKhauCu,
                                const Chuoi& matKhauMoi,
                                const Chuoi& xacNhanMatKhauMoi,
                                bool requireOld)
{
    TaiKhoan* tk = timTheoId(id);
    if (!tk) return false;

    if (requireOld && !tk->kiemTraMatKhau(matKhauCu))
        return false;

    if (matKhauMoi != xacNhanMatKhauMoi)
        return false;

    if (!kiemTraPassword(matKhauMoi).rong())
        return false;

    tk->setPassword(matKhauMoi);
    return true;
}

bool QuanLyTaiKhoan::doiMatKhau(int id, const Chuoi& matKhauMoi)
{
    TaiKhoan* tk = timTheoId(id);
    if (!tk) return false;

    if (!kiemTraPassword(matKhauMoi).rong())
        return false;

    tk->setPassword(matKhauMoi);
    return true;
}

bool QuanLyTaiKhoan::khoaTaiKhoan(int id)
{
    TaiKhoan* tk = timTheoId(id);
    if (!tk) return false;
    tk->setTrangThai(false);
    return true;
}

bool QuanLyTaiKhoan::moKhoaTaiKhoan(int id)
{
    TaiKhoan* tk = timTheoId(id);
    if (!tk) return false;
    tk->setTrangThai(true);
    return true;
}

bool QuanLyTaiKhoan::dangKyKhachHang(QuanLyKhachHang& qlKH,
                                     const Chuoi& hoTen,
                                     const Chuoi& sdt,
                                     const Chuoi& email,
                                     const Chuoi& username,
                                     const Chuoi& password,
                                     const Chuoi& xacNhan,
                                     Chuoi& errMsg)
{
    errMsg = kiemTraHoTen(hoTen);
    if (!errMsg.rong()) return false;

    errMsg = kiemTraSoDienThoai(sdt);
    if (!errMsg.rong()) return false;

    errMsg = kiemTraEmail(email);
    if (!errMsg.rong()) return false;

    errMsg = kiemTraUsername(username);
    if (!errMsg.rong()) return false;

    errMsg = kiemTraPassword(password);
    if (!errMsg.rong()) return false;

    if (password != xacNhan)
    {
        errMsg = "Xac nhan mat khau khong khop.";
        return false;
    }

    if (usernameTonTai(username))
    {
        errMsg = "Username da duoc su dung.";
        return false;
    }

    if (qlKH.timTheoSoDienThoai(sdt) != nullptr)
    {
        errMsg = "So dien thoai da duoc su dung.";
        return false;
    }

    if (qlKH.timTheoEmail(email) != nullptr)
    {
        errMsg = "Email da duoc su dung.";
        return false;
    }

    int khId = qlKH.sinhIdMoi();
    KhachHang kh(khId, hoTen, sdt, email, 0);
    if (!qlKH.themKhachHang(kh))
    {
        errMsg = "Khong the tao khach hang.";
        return false;
    }

    int tkId = sinhIdMoi();
    TaiKhoan* tk = new TaiKhoanKhachHang(tkId, username, password, khId, true);
    danhSachTaiKhoan.them(tk);

    errMsg = "";
    return true;
}

bool QuanLyTaiKhoan::taoTaiKhoanNhanVien(const Chuoi& username,
                                         const Chuoi& password,
                                         Chuoi& errMsg)
{
    errMsg = kiemTraUsername(username);
    if (!errMsg.rong()) return false;

    errMsg = kiemTraPassword(password);
    if (!errMsg.rong()) return false;

    if (usernameTonTai(username))
    {
        errMsg = "Username da duoc su dung.";
        return false;
    }

    int tkId = sinhIdMoi();
    TaiKhoan* tk = new TaiKhoanNhanVien(tkId, username, password, -1, true);
    danhSachTaiKhoan.them(tk);

    errMsg = "";
    return true;
}

void QuanLyTaiKhoan::khoiTaoAdmin(const Chuoi& username, const Chuoi& password)
{
    if (usernameTonTai(username))
        return;

    int tkId = sinhIdMoi();
    TaiKhoan* admin = new TaiKhoanAdmin(tkId, username, password, -1, true);
    danhSachTaiKhoan.them(admin);
}

void QuanLyTaiKhoan::hienThiDanhSach() const
{
    std::cout << "--- DANH SACH TAI KHOAN ---\n";
    for (const TaiKhoan* tk : danhSachTaiKhoan)
    {
        if (tk) std::cout << *tk << "\n";
    }
}

const QuanLyTaiKhoan::DanhSachTaiKhoan& QuanLyTaiKhoan::getDanhSach() const noexcept
{
    return danhSachTaiKhoan;
}

QuanLyTaiKhoan::DanhSachTaiKhoan& QuanLyTaiKhoan::getDanhSach() noexcept
{
    return danhSachTaiKhoan;
}
