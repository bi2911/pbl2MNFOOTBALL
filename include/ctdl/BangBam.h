#pragma once

#include "ctdl/DanhSach.h"
#include "ctdl/HamBam.h"

/**
 * @brief Bang bam (Hash Table) cai dat theo phuong phap Noi ket truc tiep (Separate Chaining).
 * Moi thung (bucket) la mot danh sach lien ket don gom cac nut (khoa, giaTri, sau).
 * Kich thuoc bang luon la so nguyen to de phan bo deu; tu dong mo rong khi he so tai > 0.75.
 * Do phuc tap trung binh cho chen / tim / xoa la O(1).
 */
template <typename K, typename V>
class BangBam
{
private:
    struct Nut
    {
        K khoa;
        V giaTri;
        Nut* sau;

        Nut(const K& k, const V& v, Nut* tiep = nullptr)
            : khoa(k), giaTri(v), sau(tiep) {}
    };

    Nut** bang;
    int soThung;
    int soLuong;
    HamBam<K> hamBam;

    static bool laSoNguyenTo(int n)
    {
        if (n < 2) return false;
        if (n % 2 == 0) return n == 2;
        for (int i = 3; i * i <= n; i += 2)
        {
            if (n % i == 0) return false;
        }
        return true;
    }

    static int soNguyenToTiepTheo(int n)
    {
        if (n <= 2) return 2;
        if (n % 2 == 0) ++n;
        while (!laSoNguyenTo(n)) n += 2;
        return n;
    }

    int viTriThung(const K& khoa) const
    {
        return static_cast<int>(hamBam(khoa) % static_cast<unsigned int>(soThung));
    }

    void moRong(int soThungMoi)
    {
        soThungMoi = soNguyenToTiepTheo(soThungMoi);
        Nut** bangMoi = new Nut*[soThungMoi]();

        for (int i = 0; i < soThung; ++i)
        {
            Nut* p = bang[i];
            while (p != nullptr)
            {
                Nut* keTiep = p->sau;
                int idxMoi = static_cast<int>(hamBam(p->khoa) % static_cast<unsigned int>(soThungMoi));
                p->sau = bangMoi[idxMoi];
                bangMoi[idxMoi] = p;
                p = keTiep;
            }
        }

        delete[] bang;
        bang = bangMoi;
        soThung = soThungMoi;
    }

    void saoChepTu(const BangBam& other)
    {
        soThung = other.soThung;
        soLuong = other.soLuong;
        bang = (soThung > 0) ? new Nut*[soThung]() : nullptr;

        for (int i = 0; i < soThung; ++i)
        {
            Nut* p = other.bang[i];
            Nut* duoi = nullptr;
            while (p != nullptr)
            {
                Nut* nutMoi = new Nut(p->khoa, p->giaTri);
                if (duoi == nullptr) bang[i] = nutMoi;
                else duoi->sau = nutMoi;
                duoi = nutMoi;
                p = p->sau;
            }
        }
    }

    void hoanDoiNoiBo(BangBam& other) noexcept
    {
        Nut** tmpBang = bang; bang = other.bang; other.bang = tmpBang;
        int tmpThung = soThung; soThung = other.soThung; other.soThung = tmpThung;
        int tmpSL = soLuong; soLuong = other.soLuong; other.soLuong = tmpSL;
    }

public:
    explicit BangBam(int sucChuaBanDau = 31)
        : bang(nullptr),
          soThung(soNguyenToTiepTheo(sucChuaBanDau < 7 ? 7 : sucChuaBanDau)),
          soLuong(0)
    {
        bang = new Nut*[soThung]();
    }

    BangBam(const BangBam& other)
        : bang(nullptr), soThung(0), soLuong(0)
    {
        saoChepTu(other);
    }

    BangBam(BangBam&& other) noexcept
        : bang(other.bang), soThung(other.soThung), soLuong(other.soLuong)
    {
        other.bang = nullptr;
        other.soThung = 0;
        other.soLuong = 0;
    }

    ~BangBam()
    {
        xoaHet();
        delete[] bang;
    }

    // Copy-and-swap: an toan ngoai le khi sao chep sau
    BangBam& operator=(const BangBam& other)
    {
        if (this != &other)
        {
            BangBam tam(other);
            hoanDoiNoiBo(tam);
        }
        return *this;
    }

    BangBam& operator=(BangBam&& other) noexcept
    {
        if (this != &other)
        {
            xoaHet();
            delete[] bang;
            bang = other.bang;
            soThung = other.soThung;
            soLuong = other.soLuong;
            other.bang = nullptr;
            other.soThung = 0;
            other.soLuong = 0;
        }
        return *this;
    }

    int kichThuoc() const noexcept { return soLuong; }
    bool rong() const noexcept { return soLuong == 0; }

    void xoaHet()
    {
        if (!bang) return;
        for (int i = 0; i < soThung; ++i)
        {
            Nut* p = bang[i];
            while (p != nullptr)
            {
                Nut* tam = p;
                p = p->sau;
                delete tam;
            }
            bang[i] = nullptr;
        }
        soLuong = 0;
    }

    bool chen(const K& k, const V& v)
    {
        if (!bang || soThung == 0)
        {
            soThung = 7;
            bang = new Nut*[soThung]();
        }

        int idx = viTriThung(k);
        for (Nut* p = bang[idx]; p != nullptr; p = p->sau)
        {
            if (p->khoa == k)
            {
                p->giaTri = v;
                return false;
            }
        }

        if ((soLuong + 1) * 4 > soThung * 3)
        {
            moRong(soThung * 2);
            idx = viTriThung(k);
        }

        bang[idx] = new Nut(k, v, bang[idx]);
        soLuong++;
        return true;
    }

    bool xoa(const K& k)
    {
        if (!bang || soThung == 0) return false;
        int idx = viTriThung(k);
        Nut* truoc = nullptr;
        Nut* p = bang[idx];

        while (p != nullptr)
        {
            if (p->khoa == k)
            {
                if (truoc == nullptr) bang[idx] = p->sau;
                else truoc->sau = p->sau;
                delete p;
                soLuong--;
                return true;
            }
            truoc = p;
            p = p->sau;
        }
        return false;
    }

    V* tim(const K& k)
    {
        if (!bang || soThung == 0) return nullptr;
        int idx = viTriThung(k);
        for (Nut* p = bang[idx]; p != nullptr; p = p->sau)
        {
            if (p->khoa == k) return &(p->giaTri);
        }
        return nullptr;
    }

    const V* tim(const K& k) const
    {
        if (!bang || soThung == 0) return nullptr;
        int idx = viTriThung(k);
        for (const Nut* p = bang[idx]; p != nullptr; p = p->sau)
        {
            if (p->khoa == k) return &(p->giaTri);
        }
        return nullptr;
    }

    bool chua(const K& k) const { return tim(k) != nullptr; }

    V& operator[](const K& k)
    {
        V* p = tim(k);
        if (p) return *p;
        chen(k, V());
        return *tim(k);
    }

    template <typename Func>
    void duyet(Func fn) const
    {
        if (!bang) return;
        for (int i = 0; i < soThung; ++i)
        {
            for (const Nut* p = bang[i]; p != nullptr; p = p->sau)
            {
                fn(p->khoa, p->giaTri);
            }
        }
    }

    DanhSach<K> layDanhSachKhoa() const
    {
        DanhSach<K> ds;
        duyet([&](const K& k, const V&) { ds.them(k); });
        return ds;
    }

    DanhSach<V> layDanhSachGiaTri() const
    {
        DanhSach<V> ds;
        duyet([&](const K&, const V& v) { ds.them(v); });
        return ds;
    }
};
