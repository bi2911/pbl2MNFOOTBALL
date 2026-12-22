#include "CsvKhoDuLieu.h"
#include "CacLoaiSan.h"
#include <fstream>

CsvKhoDuLieu::CsvKhoDuLieu(const Chuoi& thuMuc)
    : thuMuc(thuMuc)
{
}

Chuoi CsvKhoDuLieu::duongDan(const char* tenFile) const
{
    Chuoi p1 = thuMuc + "/" + tenFile;
    if (std::ifstream(p1.c_str()).is_open()) return p1;

    Chuoi p2 = "../" + thuMuc + "/" + tenFile;
    if (std::ifstream(p2.c_str()).is_open()) return p2;

    Chuoi p3 = "../../" + thuMuc + "/" + tenFile;
    if (std::ifstream(p3.c_str()).is_open()) return p3;

    return p1;
}

DuLieu CsvKhoDuLieu::tai() const
{
    DuLieu d;

    // 1. Tai KhachHang
    {
        std::ifstream f(duongDan("khachhang.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong); // Bo qua tieu de
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 4)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    Chuoi hoTen = cot[1];
                    Chuoi sdt = cot[2];
                    Chuoi email = cot[3];
                    int diem = 0;
                    if (cot.kichThuoc() >= 5)
                    {
                        try { diem = static_cast<int>(cot[4].sangSoNguyen()); } catch (...) {}
                    }
                    d.khachHang.them(KhachHang(id, hoTen, sdt, email, diem));
                }
            }
        }
    }

    // 2. Tai SanBong
    {
        std::ifstream f(duongDan("sanbong.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 4)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    Chuoi ten = cot[1];
                    Chuoi loai = cot[2];
                    bool tt = (cot[3] == "1");
                    SanBong* san = taoSanBongTho(id, ten, loai, tt);
                    if (san) d.sanBong.them(san);
                }
            }
        }
    }

    // 3. Tai TaiKhoan
    {
        std::ifstream f(duongDan("taikhoan.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 6)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    Chuoi u = cot[1];
                    Chuoi p = cot[2];
                    Chuoi role = cot[3];
                    int mkh = static_cast<int>(cot[4].sangSoNguyen());
                    bool tt = (cot[5] == "1");
                    TaiKhoan* tk = taoTaiKhoan(id, u, p, role, mkh, tt);
                    if (tk) d.taiKhoan.them(tk);
                }
            }
        }
    }

    // 4. Tai DatSan
    {
        std::ifstream f(duongDan("datsan.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 8)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    int maSan = static_cast<int>(cot[1].sangSoNguyen());
                    int maKh = static_cast<int>(cot[2].sangSoNguyen());
                    Chuoi ngay = cot[3];
                    Chuoi bd = cot[4];
                    Chuoi kt = cot[5];
                    double tong = cot[6].sangSoThuc();
                    Chuoi tt = cot[7];
                    d.datSan.them(DatSan(id, maSan, maKh, ngay, bd, kt, tong, tt));
                }
            }
        }
    }

    // 5. Tai DichVu
    {
        std::ifstream f(duongDan("dichvu.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 3)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    Chuoi ten = cot[1];
                    double gia = cot[2].sangSoThuc();
                    d.dichVu.them(DichVu(id, ten, gia));
                }
            }
        }
    }

    // 6. Tai HoaDon
    {
        std::ifstream f(duongDan("hoadon.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 7)
                {
                    int id = static_cast<int>(cot[0].sangSoNguyen());
                    int maDs = static_cast<int>(cot[1].sangSoNguyen());
                    double tienSan = cot[2].sangSoThuc();
                    double tienDv = cot[3].sangSoThuc();
                    Chuoi ngayTT = cot[5];
                    Chuoi tt = cot[6];

                    HoaDon hd(id, maDs, tienSan);
                    hd.setTienDichVu(tienDv);
                    hd.setNgayThanhToan(ngayTT);
                    hd.setTrangThai(tt);
                    hd.tinhTongTien();
                    d.hoaDon.them(hd);
                }
            }
        }
    }

    // 7. Tai ChiTietDichVu
    {
        std::ifstream f(duongDan("chitietdichvu.csv").c_str());
        if (f.is_open())
        {
            Chuoi dong;
            Chuoi::docDong(f, dong);
            while (Chuoi::docDong(f, dong))
            {
                Chuoi s = dong.catKhoangTrang();
                if (s.rong()) continue;
                auto cot = s.tach(',');
                if (cot.kichThuoc() >= 3)
                {
                    int maHd = static_cast<int>(cot[0].sangSoNguyen());
                    int maDv = static_cast<int>(cot[1].sangSoNguyen());
                    int sl = static_cast<int>(cot[2].sangSoNguyen());

                    for (HoaDon& hd : d.hoaDon)
                    {
                        if (hd.getId() == maHd)
                        {
                            hd += ChiTietDichVu(maDv, sl);
                            break;
                        }
                    }
                }
            }
        }
    }

    return d;
}

bool CsvKhoDuLieu::luu(const DuLieu& duLieu)
{
    // 1. Luu KhachHang
    {
        std::ofstream f(duongDan("khachhang.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,hoTen,soDienThoai,email,diemTichLuy\n";
        for (const KhachHang& kh : duLieu.khachHang)
            f << kh.sangCsv() << "\n";
    }

    // 2. Luu SanBong
    {
        std::ofstream f(duongDan("sanbong.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,tenSan,loaiSan,trangThai\n";
        for (const SanBong* san : duLieu.sanBong)
        {
            if (san) f << san->sangCsv() << "\n";
        }
    }

    // 3. Luu TaiKhoan
    {
        std::ofstream f(duongDan("taikhoan.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,username,password,role,maKhachHang,trangThai\n";
        for (const TaiKhoan* tk : duLieu.taiKhoan)
        {
            if (tk) f << tk->sangCsv() << "\n";
        }
    }

    // 4. Luu DatSan
    {
        std::ofstream f(duongDan("datsan.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,maSan,maKhachHang,ngay,gioBatDau,gioKetThuc,tongTien,trangThai\n";
        for (const DatSan& ds : duLieu.datSan)
            f << ds.sangCsv() << "\n";
    }

    // 5. Luu DichVu
    {
        std::ofstream f(duongDan("dichvu.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,tenDichVu,donGia\n";
        for (const DichVu& dv : duLieu.dichVu)
            f << dv.sangCsv() << "\n";
    }

    // 6. Luu HoaDon
    {
        std::ofstream f(duongDan("hoadon.csv").c_str());
        if (!f.is_open()) return false;
        f << "id,maDatSan,tienSan,tienDichVu,tongTien,ngayThanhToan,trangThai\n";
        for (const HoaDon& hd : duLieu.hoaDon)
        {
            f << hd.getId() << "," << hd.getMaDatSan() << ","
              << static_cast<long long>(hd.getTienSan()) << ","
              << static_cast<long long>(hd.getTienDichVu()) << ","
              << static_cast<long long>(hd.getTongTien()) << ","
              << hd.getNgayThanhToan() << "," << hd.getTrangThai() << "\n";
        }
    }

    // 7. Luu ChiTietDichVu
    {
        std::ofstream f(duongDan("chitietdichvu.csv").c_str());
        if (!f.is_open()) return false;
        f << "maHoaDon,maDichVu,soLuong\n";
        for (const HoaDon& hd : duLieu.hoaDon)
        {
            for (const ChiTietDichVu& ct : hd.getChiTietDichVu())
            {
                f << hd.getId() << "," << ct.getMaDichVu() << "," << ct.getSoLuong() << "\n";
            }
        }
    }

    return true;
}
