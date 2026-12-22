#pragma once

#include <exception>
#include <cstring>
#include <cstdio>

class NgoaiLe : public std::exception
{
protected:
    char thongDiep[256];

public:
    explicit NgoaiLe(const char* msg = "Loi he thong") noexcept
    {
        if (msg)
        {
            std::strncpy(thongDiep, msg, sizeof(thongDiep) - 1);
            thongDiep[sizeof(thongDiep) - 1] = '\0';
        }
        else
        {
            thongDiep[0] = '\0';
        }
    }

    virtual const char* what() const noexcept override
    {
        return thongDiep;
    }
};

class NgoaiLeChiSo : public NgoaiLe
{
public:
    explicit NgoaiLeChiSo(const char* msg = "Chi so ngoai pham vi hop le!") noexcept
        : NgoaiLe(msg) {}

    NgoaiLeChiSo(int chiSo, int kichThuoc) noexcept
    {
        std::snprintf(thongDiep, sizeof(thongDiep),
                      "Chi so %d ngoai pham vi (kich thuoc: %d)!", chiSo, kichThuoc);
    }
};

class NgoaiLeDuLieu : public NgoaiLe
{
public:
    explicit NgoaiLeDuLieu(const char* msg = "Du lieu khong hop le!") noexcept
        : NgoaiLe(msg) {}
};

class NgoaiLeKhongTimThay : public NgoaiLe
{
public:
    explicit NgoaiLeKhongTimThay(const char* msg = "Khong tim thay doi tuong yeu cau!") noexcept
        : NgoaiLe(msg) {}

    explicit NgoaiLeKhongTimThay(int id) noexcept
    {
        std::snprintf(thongDiep, sizeof(thongDiep), "Khong tim thay doi tuong co ID = %d!", id);
    }
};

class NgoaiLeTrungId : public NgoaiLe
{
public:
    explicit NgoaiLeTrungId(int id) noexcept
    {
        std::snprintf(thongDiep, sizeof(thongDiep), "Doi tuong co ID = %d da ton tai!", id);
    }
};

class NgoaiLeTrungLich : public NgoaiLe
{
public:
    explicit NgoaiLeTrungLich(const char* msg = "Khung gio bi trung voi lich da dat!") noexcept
        : NgoaiLe(msg) {}
};

class NgoaiLeXacThuc : public NgoaiLe
{
public:
    explicit NgoaiLeXacThuc(const char* msg = "Xac thuc tai khoan that bai!") noexcept
        : NgoaiLe(msg) {}
};

class NgoaiLeQuyen : public NgoaiLe
{
public:
    explicit NgoaiLeQuyen(const char* msg = "Khong co quyen thuc hien thao tac nay!") noexcept
        : NgoaiLe(msg) {}
};
