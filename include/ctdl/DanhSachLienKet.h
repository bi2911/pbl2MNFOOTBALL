#pragma once

#include "tienich/NgoaiLe.h"
#include <iostream>
#include <utility>

template <typename T>
class DanhSachLienKet
{
private:
    struct Nut
    {
        T giaTri;
        Nut* truoc;
        Nut* sau;

        Nut(const T& val, Nut* p = nullptr, Nut* n = nullptr)
            : giaTri(val), truoc(p), sau(n) {}

        Nut(T&& val, Nut* p = nullptr, Nut* n = nullptr)
            : giaTri(std::move(val)), truoc(p), sau(n) {}
    };

    Nut* dau;
    Nut* cuoi;
    int soLuong;

public:
    class Iterator
    {
        friend class DanhSachLienKet;
    private:
        Nut* hienTai;
    public:
        Iterator(Nut* p = nullptr) : hienTai(p) {}

        T& operator*() { return hienTai->giaTri; }
        T* operator->() { return &(hienTai->giaTri); }

        Iterator& operator++()
        {
            if (hienTai) hienTai = hienTai->sau;
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        Iterator& operator--()
        {
            if (hienTai) hienTai = hienTai->truoc;
            return *this;
        }

        bool operator==(const Iterator& other) const { return hienTai == other.hienTai; }
        bool operator!=(const Iterator& other) const { return hienTai != other.hienTai; }
    };

    class ConstIterator
    {
        friend class DanhSachLienKet;
    private:
        const Nut* hienTai;
    public:
        ConstIterator(const Nut* p = nullptr) : hienTai(p) {}

        const T& operator*() const { return hienTai->giaTri; }
        const T* operator->() const { return &(hienTai->giaTri); }

        ConstIterator& operator++()
        {
            if (hienTai) hienTai = hienTai->sau;
            return *this;
        }

        ConstIterator operator++(int)
        {
            ConstIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const ConstIterator& other) const { return hienTai == other.hienTai; }
        bool operator!=(const ConstIterator& other) const { return hienTai != other.hienTai; }
    };

    Iterator begin() noexcept { return Iterator(dau); }
    Iterator end() noexcept { return Iterator(nullptr); }
    ConstIterator begin() const noexcept { return ConstIterator(dau); }
    ConstIterator end() const noexcept { return ConstIterator(nullptr); }

    DanhSachLienKet()
        : dau(nullptr), cuoi(nullptr), soLuong(0)
    {
    }

    DanhSachLienKet(const DanhSachLienKet& other)
        : dau(nullptr), cuoi(nullptr), soLuong(0)
    {
        for (const T& val : other)
        {
            themCuoi(val);
        }
    }

    DanhSachLienKet(DanhSachLienKet&& other) noexcept
        : dau(other.dau), cuoi(other.cuoi), soLuong(other.soLuong)
    {
        other.dau = nullptr;
        other.cuoi = nullptr;
        other.soLuong = 0;
    }

    ~DanhSachLienKet()
    {
        xoaHet();
    }

    DanhSachLienKet& operator=(const DanhSachLienKet& other)
    {
        if (this != &other)
        {
            xoaHet();
            for (const T& val : other)
            {
                themCuoi(val);
            }
        }
        return *this;
    }

    DanhSachLienKet& operator=(DanhSachLienKet&& other) noexcept
    {
        if (this != &other)
        {
            xoaHet();
            dau = other.dau;
            cuoi = other.cuoi;
            soLuong = other.soLuong;

            other.dau = nullptr;
            other.cuoi = nullptr;
            other.soLuong = 0;
        }
        return *this;
    }

    int kichThuoc() const noexcept { return soLuong; }
    bool rong() const noexcept { return soLuong == 0; }

    // Bi danh tien ich
    bool empty() const noexcept { return rong(); }
    int size() const noexcept { return soLuong; }
    void clear() noexcept { xoaHet(); }

    void themCuoi(const T& val)
    {
        Nut* p = new Nut(val, cuoi, nullptr);
        if (cuoi != nullptr)
        {
            cuoi->sau = p;
            cuoi = p;
        }
        else
        {
            dau = cuoi = p;
        }
        soLuong++;
    }

    void themCuoi(T&& val)
    {
        Nut* p = new Nut(std::move(val), cuoi, nullptr);
        if (cuoi != nullptr)
        {
            cuoi->sau = p;
            cuoi = p;
        }
        else
        {
            dau = cuoi = p;
        }
        soLuong++;
    }

    void themDau(const T& val)
    {
        Nut* p = new Nut(val, nullptr, dau);
        if (dau != nullptr)
        {
            dau->truoc = p;
            dau = p;
        }
        else
        {
            dau = cuoi = p;
        }
        soLuong++;
    }

    void xoaDau()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong, khong the xoa dau!");

        Nut* p = dau;
        dau = dau->sau;
        if (dau != nullptr)
            dau->truoc = nullptr;
        else
            cuoi = nullptr;

        delete p;
        soLuong--;
    }

    void xoaCuoi()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong, khong the xoa cuoi!");

        Nut* p = cuoi;
        cuoi = cuoi->truoc;
        if (cuoi != nullptr)
            cuoi->sau = nullptr;
        else
            dau = nullptr;

        delete p;
        soLuong--;
    }

    T& phanTuDau()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong!");
        return dau->giaTri;
    }

    const T& phanTuDau() const
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong!");
        return dau->giaTri;
    }

    T& phanTuCuoi()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong!");
        return cuoi->giaTri;
    }

    const T& phanTuCuoi() const
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach lien ket rong!");
        return cuoi->giaTri;
    }

    void xoaHet() noexcept
    {
        Nut* p = dau;
        while (p != nullptr)
        {
            Nut* next = p->sau;
            delete p;
            p = next;
        }
        dau = nullptr;
        cuoi = nullptr;
        soLuong = 0;
    }

    Iterator xoaTai(Iterator it)
    {
        Nut* p = it.hienTai;
        if (p == nullptr)
            return end();

        Nut* next = p->sau;
        Nut* prev = p->truoc;

        if (prev != nullptr)
            prev->sau = next;
        else
            dau = next;

        if (next != nullptr)
            next->truoc = prev;
        else
            cuoi = prev;

        delete p;
        soLuong--;
        return Iterator(next);
    }

    bool xoaGiaTriDauTien(const T& val)
    {
        for (Nut* p = dau; p != nullptr; p = p->sau)
        {
            if (p->giaTri == val)
            {
                xoaTai(Iterator(p));
                return true;
            }
        }
        return false;
    }

    template <typename Predicate>
    int xoaNeu(Predicate dieuKien)
    {
        int daXoa = 0;
        Nut* p = dau;
        while (p != nullptr)
        {
            Nut* next = p->sau;
            if (dieuKien(p->giaTri))
            {
                xoaTai(Iterator(p));
                daXoa++;
            }
            p = next;
        }
        return daXoa;
    }

    Iterator timKiem(const T& val)
    {
        for (Nut* p = dau; p != nullptr; p = p->sau)
        {
            if (p->giaTri == val)
                return Iterator(p);
        }
        return end();
    }

    bool chua(const T& val) const
    {
        for (const Nut* p = dau; p != nullptr; p = p->sau)
        {
            if (p->giaTri == val)
                return true;
        }
        return false;
    }
};
