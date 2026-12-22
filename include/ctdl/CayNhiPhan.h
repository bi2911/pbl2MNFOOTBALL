#pragma once

#include "ctdl/Cap.h"
#include <iostream>

template <typename K, typename V>
class CayNhiPhan
{
private:
    struct NutCay
    {
        K khoa;
        V giaTri;
        NutCay* trai;
        NutCay* phai;

        NutCay(const K& k, const V& v)
            : khoa(k), giaTri(v), trai(nullptr), phai(nullptr) {}
    };

    NutCay* goc;
    int soLuong;

    NutCay* saoChepDeQuy(NutCay* nut)
    {
        if (nut == nullptr)
            return nullptr;
        NutCay* moi = new NutCay(nut->khoa, nut->giaTri);
        moi->trai = saoChepDeQuy(nut->trai);
        moi->phai = saoChepDeQuy(nut->phai);
        return moi;
    }

    void xoaDeQuy(NutCay* nut)
    {
        if (nut != nullptr)
        {
            xoaDeQuy(nut->trai);
            xoaDeQuy(nut->phai);
            delete nut;
        }
    }

    NutCay* timNut(NutCay* nut, const K& k) const
    {
        if (nut == nullptr) return nullptr;
        if (k == nut->khoa) return nut;
        if (k < nut->khoa)  return timNut(nut->trai, k);
        return timNut(nut->phai, k);
    }

    NutCay* timNhoNhat(NutCay* nut) const
    {
        while (nut && nut->trai)
            nut = nut->trai;
        return nut;
    }

    NutCay* xoaNut(NutCay* nut, const K& k, bool& daXoa)
    {
        if (nut == nullptr)
            return nullptr;

        if (k < nut->khoa)
        {
            nut->trai = xoaNut(nut->trai, k, daXoa);
        }
        else if (nut->khoa < k)
        {
            nut->phai = xoaNut(nut->phai, k, daXoa);
        }
        else
        {
            daXoa = true;
            // TH1 & TH2: 0 hoac 1 con
            if (nut->trai == nullptr)
            {
                NutCay* temp = nut->phai;
                delete nut;
                return temp;
            }
            else if (nut->phai == nullptr)
            {
                NutCay* temp = nut->trai;
                delete nut;
                return temp;
            }

            // TH3: 2 con -> lay nut nho nhat ben cay con phai
            NutCay* successor = timNhoNhat(nut->phai);
            nut->khoa = successor->khoa;
            nut->giaTri = successor->giaTri;
            nut->phai = xoaNut(nut->phai, successor->khoa, daXoa);
        }
        return nut;
    }

    template <typename Func>
    void duyetTrungThuTuDeQuy(NutCay* nut, Func& fn) const
    {
        if (nut != nullptr)
        {
            duyetTrungThuTuDeQuy(nut->trai, fn);
            fn(nut->khoa, nut->giaTri);
            duyetTrungThuTuDeQuy(nut->phai, fn);
        }
    }

public:
    CayNhiPhan()
        : goc(nullptr), soLuong(0)
    {
    }

    CayNhiPhan(const CayNhiPhan& other)
        : goc(nullptr), soLuong(other.soLuong)
    {
        goc = saoChepDeQuy(other.goc);
    }

    CayNhiPhan(CayNhiPhan&& other) noexcept
        : goc(other.goc), soLuong(other.soLuong)
    {
        other.goc = nullptr;
        other.soLuong = 0;
    }

    ~CayNhiPhan()
    {
        xoaHet();
    }

    CayNhiPhan& operator=(const CayNhiPhan& other)
    {
        if (this != &other)
        {
            xoaHet();
            goc = saoChepDeQuy(other.goc);
            soLuong = other.soLuong;
        }
        return *this;
    }

    CayNhiPhan& operator=(CayNhiPhan&& other) noexcept
    {
        if (this != &other)
        {
            xoaHet();
            goc = other.goc;
            soLuong = other.soLuong;

            other.goc = nullptr;
            other.soLuong = 0;
        }
        return *this;
    }

    int kichThuoc() const noexcept { return soLuong; }
    bool rong() const noexcept { return soLuong == 0; }

    void xoaHet() noexcept
    {
        xoaDeQuy(goc);
        goc = nullptr;
        soLuong = 0;
    }

    bool chen(const K& k, const V& v)
    {
        if (goc == nullptr)
        {
            goc = new NutCay(k, v);
            soLuong++;
            return true;
        }

        NutCay* hienTai = goc;
        NutCay* cha = nullptr;
        while (hienTai != nullptr)
        {
            cha = hienTai;
            if (k == hienTai->khoa)
            {
                hienTai->giaTri = v; // cap nhat gia tri
                return false;
            }
            else if (k < hienTai->khoa)
            {
                hienTai = hienTai->trai;
            }
            else
            {
                hienTai = hienTai->phai;
            }
        }

        if (k < cha->khoa)
            cha->trai = new NutCay(k, v);
        else
            cha->phai = new NutCay(k, v);

        soLuong++;
        return true;
    }

    bool xoa(const K& k)
    {
        bool daXoa = false;
        goc = xoaNut(goc, k, daXoa);
        if (daXoa)
            soLuong--;
        return daXoa;
    }

    V* tim(const K& k)
    {
        NutCay* nut = timNut(goc, k);
        return nut ? &(nut->giaTri) : nullptr;
    }

    const V* tim(const K& k) const
    {
        NutCay* nut = timNut(goc, k);
        return nut ? &(nut->giaTri) : nullptr;
    }

    bool chua(const K& k) const
    {
        return tim(k) != nullptr;
    }

    V& operator[](const K& k)
    {
        V* val = tim(k);
        if (val) return *val;
        chen(k, V());
        return *tim(k);
    }

    // Tim nut co khoa nho nhat ma >= k (lower_bound)
    bool nhoNhatLonHonBang(const K& k, K& khoaKq, V& giaTriKq) const
    {
        NutCay* hienTai = goc;
        NutCay* ungVien = nullptr;
        while (hienTai != nullptr)
        {
            if (!(hienTai->khoa < k)) // hienTai->khoa >= k
            {
                ungVien = hienTai;
                hienTai = hienTai->trai;
            }
            else
            {
                hienTai = hienTai->phai;
            }
        }

        if (ungVien != nullptr)
        {
            khoaKq = ungVien->khoa;
            giaTriKq = ungVien->giaTri;
            return true;
        }
        return false;
    }

    // Tim nut co khoa lon nhat ma <= k (floor)
    bool lonNhatNhoHonBang(const K& k, K& khoaKq, V& giaTriKq) const
    {
        NutCay* hienTai = goc;
        NutCay* ungVien = nullptr;
        while (hienTai != nullptr)
        {
            if (!(k < hienTai->khoa)) // hienTai->khoa <= k
            {
                ungVien = hienTai;
                hienTai = hienTai->phai;
            }
            else
            {
                hienTai = hienTai->trai;
            }
        }

        if (ungVien != nullptr)
        {
            khoaKq = ungVien->khoa;
            giaTriKq = ungVien->giaTri;
            return true;
        }
        return false;
    }

    template <typename Func>
    void duyetTrungThuTu(Func fn) const
    {
        duyetTrungThuTuDeQuy(goc, fn);
    }
};

