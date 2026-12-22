#include "KiemThu.h"
#include "model/ThucThe.h"
#include "model/Nguoi.h"
#include "KhachHang.h"
#include "TaiKhoan.h"
#include "SanBong.h"
#include "CacLoaiSan.h"
#include "DatSan.h"
#include "DichVu.h"
#include "HoaDon.h"
#include "QuanLySan.h"
#include "QuanLyKhachHang.h"
#include "QuanLyTaiKhoan.h"
#include "QuanLyDichVu.h"
#include "QuanLyDatSan.h"
#include "QuanLyHoaDon.h"
#include "GiaTheoTungGio.h"
#include "GiaGiamThanhVien.h"
#include "CsvKhoDuLieu.h"
#include <fstream>
#include <cstdio>

void kiemThuKhachHangVaHangThanhVien()
{
    KiemThu::batDauNhom("KhachHang va HangThanhVien (Polymorphism)");

    KhachHang kh(1, "Tran Huu Thinh", "0879618457", "thinh@gmail.com", 0);
    KIEM_TRA_BANG(kh.getTenHang(), "Dong");
    KIEM_TRA_BANG(kh.getTyLeGiamGia(), 0.0);

    // Cong diem len Hang Bac (>= 500 diem)
    kh.congDiem(600);
    KIEM_TRA_BANG(kh.getDiemTichLuy(), 600);
    KIEM_TRA_BANG(kh.getTenHang(), "Bac");
    KIEM_TRA_BANG(kh.getTyLeGiamGia(), 0.05);

    // Cong diem len Hang Vang (>= 1500 diem)
    kh.congDiem(1000);
    KIEM_TRA_BANG(kh.getDiemTichLuy(), 1600);
    KIEM_TRA_BANG(kh.getTenHang(), "Vang");
    KIEM_TRA_BANG(kh.getTyLeGiamGia(), 0.10);

    // Rule of Three: Copy Constructor
    KhachHang khCopy(kh);
    KIEM_TRA_BANG(khCopy.getTenHang(), "Vang");
    khCopy.setDiemTichLuy(100);
    KIEM_TRA_BANG(khCopy.getTenHang(), "Dong");
    KIEM_TRA_BANG(kh.getTenHang(), "Vang"); // kh goc khong doi
}

void kiemThuTaiKhoanVaPhanQuyen()
{
    KiemThu::batDauNhom("TaiKhoan va Phan Quyen (Polymorphism)");

    TaiKhoan* admin = new TaiKhoanAdmin(1, "admin", "admin123", -1, true);
    TaiKhoan* staff = new TaiKhoanNhanVien(2, "staff", "staff123", -1, true);
    TaiKhoan* cust  = new TaiKhoanKhachHang(3, "thinh", "1234", 1, true);

    KIEM_TRA_BANG(admin->getRole(), "ADMIN");
    KIEM_TRA_BANG(staff->getRole(), "STAFF");
    KIEM_TRA_BANG(cust->getRole(), "CUSTOMER");

    // Kiem tra phan quyen
    KIEM_TRA_DUNG(admin->coQuyen(Quyen::QUAN_LY_TAI_KHOAN));
    KIEM_TRA_SAI(staff->coQuyen(Quyen::QUAN_LY_TAI_KHOAN));
    KIEM_TRA_DUNG(staff->coQuyen(Quyen::QUAN_LY_SAN));
    KIEM_TRA_SAI(cust->coQuyen(Quyen::QUAN_LY_SAN));
    KIEM_TRA_DUNG(cust->coQuyen(Quyen::DAT_SAN));

    // Kiem tra mat khau
    KIEM_TRA_DUNG(admin->kiemTraMatKhau("admin123"));
    KIEM_TRA_SAI(admin->kiemTraMatKhau("sai_pass"));

    // Virtual clone saoChep()
    TaiKhoan* adminClone = admin->saoChep();
    KIEM_TRA_BANG(adminClone->getRole(), "ADMIN");
    KIEM_TRA_DUNG(adminClone->kiemTraMatKhau("admin123"));

    delete admin;
    delete staff;
    delete cust;
    delete adminClone;
}

void kiemThuSanBongVaSaoChep()
{
    KiemThu::batDauNhom("SanBong va Virtual Clone (Prototype Pattern)");

    SanBong* s5 = new San5Nguoi(1, "San 5a");
    SanBong* s7 = new San7Nguoi(2, "San 7a");
    SanBong* s11 = new San11Nguoi(3, "San 11a");

    KIEM_TRA_BANG(s5->getSoNguoi(), 5);
    KIEM_TRA_BANG(s5->getHeSoGia(), 1.0);
    KIEM_TRA_BANG(s7->getSoNguoi(), 7);
    KIEM_TRA_BANG(s7->getHeSoGia(), 1.5);
    KIEM_TRA_BANG(s11->getSoNguoi(), 11);
    KIEM_TRA_BANG(s11->getHeSoGia(), 2.5);

    SanBong* clone7 = s7->saoChep();
    KIEM_TRA_BANG(clone7->getSoNguoi(), 7);
    KIEM_TRA_BANG(clone7->getHeSoGia(), 1.5);

    delete s5;
    delete s7;
    delete s11;
    delete clone7;
}

void kiemThuDatSanVaLichSan()
{
    KiemThu::batDauNhom("QuanLyDatSan va LichSan (Trung gio & Tinh tien)");

    QuanLySan qlSan;
    qlSan.themSan(new San5Nguoi(1, "San 1"));
    qlSan.themSan(new San7Nguoi(2, "San 2"));

    QuanLyKhachHang qlKH;
    qlKH.themKhachHang(KhachHang(1, "Nguyen Van A", "0912345678", "a@gmail.com", 0));

    GiaTheoTungGio gia;
    QuanLyDatSan qlDS(qlSan, qlKH, gia);

    // Dat san hop le 18:00 - 20:00 (San 1)
    int ds1 = qlDS.taoDatSan(1, 1, "2026-11-10", "18:00", "20:00");
    KIEM_TRA_DUNG(ds1 > 0);

    // Dat trung gio 19:00 - 21:00 (San 1, cung ngay) -> PHAI BI CHAN!
    int dsTrung = qlDS.taoDatSan(1, 1, "2026-11-10", "19:00", "21:00");
    KIEM_TRA_BANG(dsTrung, -1);

    // Dat gio lien ke 20:00 - 22:00 (San 1, cung ngay) -> HOP LE!
    int dsLienKe = qlDS.taoDatSan(1, 1, "2026-11-10", "20:00", "22:00");
    KIEM_TRA_DUNG(dsLienKe > 0);

    // Dat san khac (San 2) cung gio 18:00 - 20:00 -> HOP LE!
    int dsSanKhac = qlDS.taoDatSan(2, 1, "2026-11-10", "18:00", "20:00");
    KIEM_TRA_DUNG(dsSanKhac > 0);
}

void kiemThuHoaDonVaXuatFile()
{
    KiemThu::batDauNhom("HoaDon va Xuat File (Feature 9)");

    QuanLySan qlSan;
    qlSan.themSan(new San5Nguoi(1, "San 1"));
    QuanLyKhachHang qlKH;
    qlKH.themKhachHang(KhachHang(1, "Nguyen Van B", "0987654321", "b@gmail.com", 0));
    GiaTheoTungGio gia;
    QuanLyDatSan qlDS(qlSan, qlKH, gia);
    QuanLyDichVu qlDV;
    qlDV.themDichVu(DichVu(1, "Nuoc suoi", 10000.0));
    qlDV.themDichVu(DichVu(2, "Bong da", 50000.0));

    QuanLyHoaDon qlHD(qlDV, qlDS);

    int maDatSan = qlDS.taoDatSan(1, 1, "2026-11-15", "17:00", "19:00");
    int maHoaDon = qlHD.taoHoaDonChoDatSan(maDatSan);
    KIEM_TRA_DUNG(maHoaDon > 0);

    // Them dich vu
    qlHD.themDichVuVaoHoaDon(maHoaDon, 1, 3); // 3 chai nuoc = 30.000d
    qlHD.themDichVuVaoHoaDon(maHoaDon, 2, 1); // 1 qua bong = 50.000d

    HoaDon* hd = qlHD.timTheoId(maHoaDon);
    KIEM_TRA_DUNG(hd != nullptr);
    KIEM_TRA_BANG(hd->getTienDichVu(), 80000.0);

    // Thanh toan
    KIEM_TRA_DUNG(qlHD.thanhToan(maHoaDon, "2026-11-15"));
    KIEM_TRA_BANG(hd->getTrangThai(), "PAID");

    // Xuat hoa don ra file txt (Tinh nang 9)
    Chuoi duongDanTest = "test_hoadon_out.txt";
    KIEM_TRA_DUNG(qlHD.xuatHoaDonRaFile(maHoaDon, duongDanTest));

    // Kiem tra file ton tai va doc duoc noi dung
    std::ifstream f(duongDanTest.c_str());
    KIEM_TRA_DUNG(f.is_open());
    Chuoi dong1;
    Chuoi::docDong(f, dong1);
    KIEM_TRA_DUNG(dong1.chua("==="));
    f.close();
    std::remove(duongDanTest.c_str());
}

void kiemThuDecoratorChinhSachGia()
{
    KiemThu::batDauNhom("Chinh Sach Gia va Decorator Pattern");

    GiaTheoTungGio giaGoc;
    San5Nguoi san5(1, "San 5");

    // Tinh tien tu 17:00 den 19:00 (17:00-18:00 gia 130k, 18:00-19:00 gia 150k => Tong 280k)
    double tienGoc = giaGoc.tinhTien(san5, 17 * 60, 19 * 60);
    KIEM_TRA_BANG(tienGoc, 280000.0);

    // Decorator giam gia hang Bac (5%)
    GiaGiamThanhVien giaBac(&giaGoc, 0.05);
    double tienBac = giaBac.tinhTien(san5, 17 * 60, 19 * 60);
    KIEM_TRA_BANG(tienBac, 280000.0 * 0.95);

    // Decorator giam gia hang Vang (10%)
    GiaGiamThanhVien giaVang(&giaGoc, 0.10);
    double tienVang = giaVang.tinhTien(san5, 17 * 60, 19 * 60);
    KIEM_TRA_BANG(tienVang, 280000.0 * 0.90);
}


void kiemThuNghiepVuBoSung()
{
    KiemThu::batDauNhom("Nghiep vu bo sung (San khoa, BST boQuaMaDatSan, Xuyen dem, BLL thanhToan)");

    QuanLySan qlSan;
    qlSan.themSan(new San5Nguoi(1, "San 1"));
    QuanLyKhachHang qlKH;
    qlKH.themKhachHang(KhachHang(1, "Tran Van C", "0911111111", "c@gmail.com", 0));
    qlKH.themKhachHang(KhachHang(2, "Le Van Vang", "0922222222", "v@gmail.com", 1600));
    GiaTheoTungGio gia;
    QuanLyDatSan qlDS(qlSan, qlKH, gia);
    QuanLyDichVu qlDV;
    qlDV.themDichVu(DichVu(1, "Nuoc suoi", 10000.0));
    QuanLyHoaDon qlHD(qlDV, qlDS, &qlKH);

    // 1. Decorator GiaGiamThanhVien duoc goi that trong taoDatSan & tinhTienTheoGioChoKhach (hang Vang -10%)
    int dsVang = qlDS.taoDatSan(1, 2, "2026-11-18", "17:00", "19:00");
    KIEM_TRA_DUNG(dsVang > 0);
    KIEM_TRA_BANG(qlDS.timTheoId(dsVang)->getTongTien(), 280000.0 * 0.90);
    KIEM_TRA_BANG(qlDS.tinhTienTheoGioChoKhach(1, 2, "17:00", "19:00"), 280000.0 * 0.90);

    // 2. Dat san dang khoa phai tra -1
    qlSan.capNhatTrangThai(1, false);
    KIEM_TRA_BANG(qlDS.taoDatSan(1, 1, "2026-11-19", "18:00", "20:00"), -1);
    qlSan.capNhatTrangThai(1, true);

    // 3. Dat xuyen dem 22:00 - 01:30 va kiem tra trung ngay hom sau
    int dsDem = qlDS.taoDatSan(1, 1, "2026-11-20", "22:00", "01:30");
    KIEM_TRA_DUNG(dsDem > 0);
    KIEM_TRA_BANG(qlDS.taoDatSan(1, 1, "2026-11-21", "00:30", "02:00"), -1);
    KIEM_TRA_DUNG(qlDS.taoDatSan(1, 1, "2026-11-21", "01:30", "03:00") > 0);

    // 4. Sua don boQuaMaDatSan khong bo sot don lien ke
    int ds5 = qlDS.taoDatSan(1, 1, "2026-11-22", "18:00", "19:00");
    int ds6 = qlDS.taoDatSan(1, 1, "2026-11-22", "19:00", "20:00");
    KIEM_TRA_DUNG(ds5 > 0 && ds6 > 0);
    KIEM_TRA_SAI(qlDS.suaDatSan(ds5, "2026-11-22", "18:00", "19:30"));
    KIEM_TRA_DUNG(qlDS.suaDatSan(ds5, "2026-11-22", "17:30", "19:00"));

    // 5. Huy don -> khong huy lai, khong sua, khong tao hoa don cho don CANCELLED
    KIEM_TRA_DUNG(qlDS.huyDatSan(ds6));
    KIEM_TRA_SAI(qlDS.huyDatSan(ds6));
    KIEM_TRA_SAI(qlDS.suaDatSan(ds6, "2026-11-23", "18:00", "19:00"));
    KIEM_TRA_BANG(qlHD.taoHoaDonChoDatSan(ds6), -1);

    // 6. thanhToan chuan hoa ngay, tu COMPLETED + cong diem, tinhDoanhThuTheoNgay nhan ca DD/MM/YYYY
    int dsTT = qlDS.taoDatSan(1, 1, "2026-11-25", "18:00", "20:00"); // 300.000d
    int hdTT = qlHD.taoHoaDonChoDatSan(dsTT);
    qlHD.themDichVuVaoHoaDon(hdTT, 1, 2); // +20.000d = 320.000d
    KIEM_TRA_DUNG(qlHD.thanhToan(hdTT, "25/11/2026"));
    KIEM_TRA_BANG(qlHD.timTheoId(hdTT)->getNgayThanhToan(), "2026-11-25");
    KIEM_TRA_BANG(qlDS.timTheoId(dsTT)->getTrangThai(), "COMPLETED");
    KIEM_TRA_BANG(qlKH.timTheoId(1)->getDiemTichLuy(), 32);
    KIEM_TRA_BANG(qlHD.tinhDoanhThuTheoNgay("25/11/2026"), 320000.0);
    KIEM_TRA_BANG(qlHD.tinhDoanhThuTheoNgay("2026-11-25"), 320000.0);
    KIEM_TRA_SAI(qlDS.suaDatSan(dsTT, "2026-11-26", "18:00", "20:00"));
}

int main()
{
    std::cout << "CHAY BO TEST NGHIEP VU VA OOP (MILESTONE 3 & 4)\n";
    kiemThuKhachHangVaHangThanhVien();
    kiemThuTaiKhoanVaPhanQuyen();
    kiemThuSanBongVaSaoChep();
    kiemThuDecoratorChinhSachGia();
    kiemThuDatSanVaLichSan();
    kiemThuHoaDonVaXuatFile();
    kiemThuNghiepVuBoSung();

    return KiemThu::tongKet();
}
