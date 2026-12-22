#pragma once

#include "ctdl/DanhSach.h"
#include "tienich/NgoaiLe.h"

template <typename T>
class NganXep
{
private:
    DanhSach<T> danhSach;

public:
    NganXep() = default;

    int kichThuoc() const noexcept
    {
        return danhSach.kichThuoc();
    }

    bool rong() const noexcept
    {
        return danhSach.rong();
    }

    void day(const T& val)
    {
        danhSach.them(val);
    }

    void day(T&& val)
    {
        danhSach.them(std::move(val));
    }

    void xoaDinh()
    {
        if (rong())
            throw NgoaiLeChiSo("Ngan xep dang rong, khong the xoa phan tu dinh!");
        danhSach.xoaCuoi();
    }

    T layRa()
    {
        if (rong())
            throw NgoaiLeChiSo("Ngan xep dang rong, khong the lay phan tu dinh!");
        T giaTri = danhSach.phanTuCuoi();
        danhSach.xoaCuoi();
        return giaTri;
    }

    T& dinh()
    {
        if (rong())
            throw NgoaiLeChiSo("Ngan xep dang rong, khong the truy cap dinh!");
        return danhSach.phanTuCuoi();
    }

    const T& dinh() const
    {
        if (rong())
            throw NgoaiLeChiSo("Ngan xep dang rong, khong the truy cap dinh!");
        return danhSach.phanTuCuoi();
    }

    void xoaHet() noexcept
    {
        danhSach.xoaHet();
    }

    // Bi danh tien ich
    bool empty() const noexcept { return rong(); }
    void clear() noexcept { xoaHet(); }
    void push_back(const T& val) { day(val); }
    void pop_back() { xoaDinh(); }
    T& back() { return dinh(); }
    const T& back() const { return dinh(); }
};

