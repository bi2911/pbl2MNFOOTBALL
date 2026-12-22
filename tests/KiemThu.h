#pragma once

#include <iostream>
#include <exception>

namespace KiemThu
{
    inline int& tongSoTest()
    {
        static int n = 0;
        return n;
    }

    inline int& testThanhCong()
    {
        static int n = 0;
        return n;
    }

    inline int& testThatBai()
    {
        static int n = 0;
        return n;
    }

    inline void batDauNhom(const char* tenNhom)
    {
        std::cout << "\n========================================\n";
        std::cout << ">>> KIEM THU: " << tenNhom << "\n";
        std::cout << "========================================\n";
    }

    inline int tongKet()
    {
        std::cout << "\n----------------------------------------\n";
        std::cout << "KET QUA: ";
        if (testThatBai() == 0)
        {
            std::cout << "\033[32m[TAT CA " << testThanhCong() << " TEST DEU DAT!]\033[0m\n";
            return 0;
        }
        else
        {
            std::cout << "\033[31m[THAT BAI: " << testThatBai() << "/" << tongSoTest()
                      << " test khong dat!]\033[0m\n";
            return 1;
        }
    }
}

#define KIEM_TRA(dieuKien) \
    do { \
        KiemThu::tongSoTest()++; \
        if (dieuKien) { \
            KiemThu::testThanhCong()++; \
            std::cout << "  \033[32m[DAT]\033[0m " << #dieuKien << "\n"; \
        } else { \
            KiemThu::testThatBai()++; \
            std::cout << "  \033[31m[THAT BAI]\033[0m " << #dieuKien \
                      << " (tai " << __FILE__ << ":" << __LINE__ << ")\n"; \
        } \
    } while (0)

#define KIEM_TRA_DUNG(dieuKien) KIEM_TRA(dieuKien)
#define KIEM_TRA_SAI(dieuKien)  KIEM_TRA(!(dieuKien))

#define KIEM_TRA_BANG(a, b) \
    do { \
        KiemThu::tongSoTest()++; \
        auto valA = (a); \
        auto valB = (b); \
        if (valA == valB) { \
            KiemThu::testThanhCong()++; \
            std::cout << "  \033[32m[DAT]\033[0m " << #a << " == " << #b << "\n"; \
        } else { \
            KiemThu::testThatBai()++; \
            std::cout << "  \033[31m[THAT BAI]\033[0m " << #a << " == " << #b \
                      << " (nhan duoc: " << valA << " != " << valB << ")" \
                      << " tai " << __FILE__ << ":" << __LINE__ << "\n"; \
        } \
    } while (0)

#define KIEM_TRA_NEM_NGOAI_LE(bieuThuc, LoaiNgoaiLe) \
    do { \
        KiemThu::tongSoTest()++; \
        bool daNem = false; \
        try { \
            (bieuThuc); \
        } catch (const LoaiNgoaiLe&) { \
            daNem = true; \
        } catch (...) { \
            daNem = false; \
        } \
        if (daNem) { \
            KiemThu::testThanhCong()++; \
            std::cout << "  \033[32m[DAT]\033[0m Nem ngoai le " << #LoaiNgoaiLe \
                      << " cho: " << #bieuThuc << "\n"; \
        } else { \
            KiemThu::testThatBai()++; \
            std::cout << "  \033[31m[THAT BAI]\033[0m Khong nem " << #LoaiNgoaiLe \
                      << " cho: " << #bieuThuc \
                      << " tai " << __FILE__ << ":" << __LINE__ << "\n"; \
        } \
    } while (0)
