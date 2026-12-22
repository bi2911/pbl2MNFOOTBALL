#pragma once

#include "ctdl/DanhSach.h"
#include "ctdl/BangBam.h"
#include "ctdl/ThuatToan.h"
#include "tienich/NgoaiLe.h"

template <typename T>
class QuanLy
{
protected:
    DanhSach<T> danhSach;

public:
    QuanLy() = default;
    virtual ~QuanLy() = default;

    int kichThuoc() const noexcept { return danhSach.kichThuoc(); }
    bool rong() const noexcept { return danhSach.rong(); }

    const DanhSach<T>& getDanhSach() const noexcept { return danhSach; }
    DanhSach<T>& getDanhSach() noexcept { return danhSach; }

    int sinhIdMoi() const
    {
        int maxId = 0;
        for (const T& item : danhSach)
        {
            if (item.getId() > maxId)
                maxId = item.getId();
        }
        return maxId + 1;
    }

    T* timTheoId(int id)
    {
        for (T& item : danhSach)
        {
            if (item.getId() == id)
                return &item;
        }
        return nullptr;
    }

    const T* timTheoId(int id) const
    {
        for (const T& item : danhSach)
        {
            if (item.getId() == id)
                return &item;
        }
        return nullptr;
    }

    bool tonTai(int id) const noexcept
    {
        return timTheoId(id) != nullptr;
    }

    bool xoaTheoId(int id)
    {
        for (int i = 0; i < danhSach.kichThuoc(); ++i)
        {
            if (danhSach[i].getId() == id)
            {
                danhSach.xoaTai(i);
                return true;
            }
        }
        return false;
    }

    template <typename Predicate>
    DanhSach<T*> locConTro(Predicate dieuKien)
    {
        DanhSach<T*> kq;
        for (T& item : danhSach)
        {
            if (dieuKien(item))
                kq.them(&item);
        }
        return kq;
    }

    template <typename Predicate>
    DanhSach<const T*> locConTro(Predicate dieuKien) const
    {
        DanhSach<const T*> kq;
        for (const T& item : danhSach)
        {
            if (dieuKien(item))
                kq.them(&item);
        }
        return kq;
    }

    template <typename Comparator>
    void sapXep(Comparator soSanh)
    {
        ThuatToan::sapXep(danhSach, soSanh);
    }
};

