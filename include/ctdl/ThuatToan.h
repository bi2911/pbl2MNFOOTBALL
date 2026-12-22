#pragma once

#include "ctdl/DanhSach.h"

namespace ThuatToan
{
    template <typename T>
    void hoanDoi(T& a, T& b)
    {
        T tam = std::move(a);
        a = std::move(b);
        b = std::move(tam);
    }

    template <typename T>
    const T& nhoNhat(const T& a, const T& b)
    {
        return (b < a) ? b : a;
    }

    template <typename T>
    const T& lonNhat(const T& a, const T& b)
    {
        return (a < b) ? b : a;
    }

    // QuickSort phan doan Lomuto
    template <typename T, typename SoSanh>
    int phanDoan(T* arr, int thap, int cao, SoSanh soSanh)
    {
        T chot = arr[cao];
        int i = thap - 1;
        for (int j = thap; j < cao; ++j)
        {
            if (soSanh(arr[j], chot))
            {
                i++;
                hoanDoi(arr[i], arr[j]);
            }
        }
        hoanDoi(arr[i + 1], arr[cao]);
        return i + 1;
    }

    template <typename T, typename SoSanh>
    void quicksortDeQuy(T* arr, int thap, int cao, SoSanh soSanh)
    {
        if (thap < cao)
        {
            int pi = phanDoan(arr, thap, cao, soSanh);
            quicksortDeQuy(arr, thap, pi - 1, soSanh);
            quicksortDeQuy(arr, pi + 1, cao, soSanh);
        }
    }

    template <typename T, typename SoSanh>
    void sapXep(T* arr, int n, SoSanh soSanh)
    {
        if (arr != nullptr && n > 1)
        {
            quicksortDeQuy(arr, 0, n - 1, soSanh);
        }
    }

    template <typename T>
    void sapXep(T* arr, int n)
    {
        sapXep(arr, n, [](const T& a, const T& b) { return a < b; });
    }

    template <typename T, typename SoSanh>
    void sapXep(DanhSach<T>& ds, SoSanh soSanh)
    {
        if (ds.kichThuoc() > 1)
        {
            sapXep(ds.layMang(), ds.kichThuoc(), soSanh);
        }
    }

    template <typename T>
    void sapXep(DanhSach<T>& ds)
    {
        sapXep(ds, [](const T& a, const T& b) { return a < b; });
    }

    template <typename T>
    int timKiemNhiPhan(const DanhSach<T>& ds, const T& giaTri)
    {
        int trai = 0;
        int phai = ds.kichThuoc() - 1;
        while (trai <= phai)
        {
            int giua = trai + (phai - trai) / 2;
            if (ds[giua] == giaTri)
                return giua;
            if (ds[giua] < giaTri)
                trai = giua + 1;
            else
                phai = giua - 1;
        }
        return -1;
    }

    template <typename T, typename Predicate>
    int timNeu(const DanhSach<T>& ds, Predicate dieuKien)
    {
        for (int i = 0; i < ds.kichThuoc(); ++i)
        {
            if (dieuKien(ds[i]))
                return i;
        }
        return -1;
    }

    template <typename T, typename Predicate>
    int demNeu(const DanhSach<T>& ds, Predicate dieuKien)
    {
        int dem = 0;
        for (int i = 0; i < ds.kichThuoc(); ++i)
        {
            if (dieuKien(ds[i]))
                dem++;
        }
        return dem;
    }

    template <typename T, typename Predicate>
    DanhSach<T> locNeu(const DanhSach<T>& ds, Predicate dieuKien)
    {
        DanhSach<T> ketQua;
        for (int i = 0; i < ds.kichThuoc(); ++i)
        {
            if (dieuKien(ds[i]))
                ketQua.them(ds[i]);
        }
        return ketQua;
    }
}

