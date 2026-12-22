#pragma once

#include "tienich/NgoaiLe.h"
#include <iostream>

template <typename T>
class DanhSach
{
private:
    T* duLieu;
    int soLuong;
    int sucChua;

    void damBaoSucChua(int sucChuaToiThieu)
    {
        if (sucChuaToiThieu <= sucChua)
            return;

        int sucChuaMoi = (sucChua == 0) ? 4 : (sucChua * 2);
        if (sucChuaMoi < sucChuaToiThieu)
            sucChuaMoi = sucChuaToiThieu;

        T* mangMoi = new T[sucChuaMoi];
        for (int i = 0; i < soLuong; ++i)
        {
            mangMoi[i] = std::move(duLieu[i]);
        }

        delete[] duLieu;
        duLieu = mangMoi;
        sucChua = sucChuaMoi;
    }

public:
    // Iterator de ho tro range-based for loop: for (auto& x : danhSach)
    using Iterator = T*;
    using ConstIterator = const T*;

    Iterator begin() noexcept { return duLieu; }
    Iterator end() noexcept { return duLieu + soLuong; }
    ConstIterator begin() const noexcept { return duLieu; }
    ConstIterator end() const noexcept { return duLieu + soLuong; }

    // Constructor mac dinh
    DanhSach()
        : duLieu(nullptr), soLuong(0), sucChua(0)
    {
    }

    // Constructor voi suc chua ban dau
    explicit DanhSach(int sucChuaBanDau)
        : duLieu(nullptr), soLuong(0), sucChua(0)
    {
        if (sucChuaBanDau > 0)
        {
            sucChua = sucChuaBanDau;
            duLieu = new T[sucChua];
        }
    }

    // Constructor khoi tao N phan tu voi gia tri mac dinh
    DanhSach(int soPhanTu, const T& giaTri)
        : duLieu(nullptr), soLuong(0), sucChua(0)
    {
        if (soPhanTu > 0)
        {
            sucChua = soPhanTu;
            duLieu = new T[sucChua];
            soLuong = soPhanTu;
            for (int i = 0; i < soPhanTu; ++i)
                duLieu[i] = giaTri;
        }
    }

    // Copy Constructor (Sao chep sau - Rule of Three)
    DanhSach(const DanhSach& other)
        : duLieu(nullptr), soLuong(other.soLuong), sucChua(other.sucChua)
    {
        if (sucChua > 0)
        {
            duLieu = new T[sucChua];
            for (int i = 0; i < soLuong; ++i)
            {
                duLieu[i] = other.duLieu[i];
            }
        }
    }

    // Move Constructor
    DanhSach(DanhSach&& other) noexcept
        : duLieu(other.duLieu), soLuong(other.soLuong), sucChua(other.sucChua)
    {
        other.duLieu = nullptr;
        other.soLuong = 0;
        other.sucChua = 0;
    }

    // Destructor (Giai phong bo nho - Rule of Three)
    ~DanhSach()
    {
        delete[] duLieu;
    }

    // Copy Assignment Operator (Rule of Three)
    DanhSach& operator=(const DanhSach& other)
    {
        if (this != &other)
        {
            T* mangMoi = nullptr;
            if (other.sucChua > 0)
            {
                mangMoi = new T[other.sucChua];
                for (int i = 0; i < other.soLuong; ++i)
                {
                    mangMoi[i] = other.duLieu[i];
                }
            }

            delete[] duLieu;
            duLieu = mangMoi;
            soLuong = other.soLuong;
            sucChua = other.sucChua;
        }
        return *this;
    }

    // Move Assignment Operator
    DanhSach& operator=(DanhSach&& other) noexcept
    {
        if (this != &other)
        {
            delete[] duLieu;
            duLieu = other.duLieu;
            soLuong = other.soLuong;
            sucChua = other.sucChua;

            other.duLieu = nullptr;
            other.soLuong = 0;
            other.sucChua = 0;
        }
        return *this;
    }

    int kichThuoc() const noexcept { return soLuong; }
    int doDai() const noexcept { return soLuong; }
    bool rong() const noexcept { return soLuong == 0; }
    int laySucChua() const noexcept { return sucChua; }

    // Bi danh tien ich tuong thich ma nguon
    bool empty() const noexcept { return rong(); }
    int size() const noexcept { return soLuong; }
    void push_back(const T& val) { them(val); }
    void push_back(T&& val) { them(std::move(val)); }
    void pop_back() { xoaCuoi(); }
    void clear() noexcept { xoaHet(); }
    T& front() { return phanTuDau(); }
    const T& front() const { return phanTuDau(); }
    T& back() { return phanTuCuoi(); }
    const T& back() const { return phanTuCuoi(); }

    T& operator[](int viTri)
    {
        if (viTri < 0 || viTri >= soLuong)
            throw NgoaiLeChiSo(viTri, soLuong);
        return duLieu[viTri];
    }

    const T& operator[](int viTri) const
    {
        if (viTri < 0 || viTri >= soLuong)
            throw NgoaiLeChiSo(viTri, soLuong);
        return duLieu[viTri];
    }

    T& tai(int viTri)
    {
        return (*this)[viTri];
    }

    const T& tai(int viTri) const
    {
        return (*this)[viTri];
    }

    T& phanTuDau()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach dang rong, khong the lay phan tu dau!");
        return duLieu[0];
    }

    const T& phanTuDau() const
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach dang rong, khong the lay phan tu dau!");
        return duLieu[0];
    }

    T& phanTuCuoi()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach dang rong, khong the lay phan tu cuoi!");
        return duLieu[soLuong - 1];
    }

    const T& phanTuCuoi() const
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach dang rong, khong the lay phan tu cuoi!");
        return duLieu[soLuong - 1];
    }

    void them(const T& giaTri)
    {
        damBaoSucChua(soLuong + 1);
        duLieu[soLuong] = giaTri;
        soLuong++;
    }

    void them(T&& giaTri)
    {
        damBaoSucChua(soLuong + 1);
        duLieu[soLuong] = std::move(giaTri);
        soLuong++;
    }

    void chen(int viTri, const T& giaTri)
    {
        if (viTri < 0 || viTri > soLuong)
            throw NgoaiLeChiSo(viTri, soLuong);

        damBaoSucChua(soLuong + 1);
        for (int i = soLuong; i > viTri; --i)
        {
            duLieu[i] = std::move(duLieu[i - 1]);
        }
        duLieu[viTri] = giaTri;
        soLuong++;
    }

    void xoaCuoi()
    {
        if (rong())
            throw NgoaiLeChiSo("Danh sach dang rong, khong the xoa phan tu cuoi!");
        soLuong--;
    }

    void xoaTai(int viTri)
    {
        if (viTri < 0 || viTri >= soLuong)
            throw NgoaiLeChiSo(viTri, soLuong);

        for (int i = viTri; i < soLuong - 1; ++i)
        {
            duLieu[i] = std::move(duLieu[i + 1]);
        }
        soLuong--;
    }

    bool xoaGiaTriDauTien(const T& giaTri)
    {
        int idx = timKiem(giaTri);
        if (idx != -1)
        {
            xoaTai(idx);
            return true;
        }
        return false;
    }

    void xoaHet() noexcept
    {
        soLuong = 0;
    }

    void giaiPhong()
    {
        delete[] duLieu;
        duLieu = nullptr;
        soLuong = 0;
        sucChua = 0;
    }

    int timKiem(const T& giaTri) const
    {
        for (int i = 0; i < soLuong; ++i)
        {
            if (duLieu[i] == giaTri)
                return i;
        }
        return -1;
    }

    bool chua(const T& giaTri) const
    {
        return timKiem(giaTri) != -1;
    }

    T* layMang() noexcept { return duLieu; }
    const T* layMang() const noexcept { return duLieu; }

    bool operator==(const DanhSach<T>& other) const
    {
        if (soLuong != other.soLuong) return false;
        for (int i = 0; i < soLuong; ++i)
        {
            if (!(duLieu[i] == other.duLieu[i]))
                return false;
        }
        return true;
    }

    bool operator!=(const DanhSach<T>& other) const
    {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const DanhSach<T>& ds)
    {
        os << "[";
        for (int i = 0; i < ds.soLuong; ++i)
        {
            os << ds.duLieu[i];
            if (i < ds.soLuong - 1)
                os << ", ";
        }
        os << "]";
        return os;
    }
};
