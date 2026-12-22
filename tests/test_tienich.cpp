#include "KiemThu.h"
#include "ctdl/CayNhiPhan.h"
#include "ctdl/BangBam.h"
#include "ctdl/Chuoi.h"
#include "ctdl/Cap.h"
#include "tienich/Ngay.h"
#include "tienich/GioPhut.h"
#include "tienich/KhungGio.h"
#include "tienich/Tien.h"
#include "tienich/NgoaiLe.h"

void kiemThuCayNhiPhan()
{
    KiemThu::batDauNhom("CayNhiPhan<K, V> (BST)");

    CayNhiPhan<int, Chuoi> bst;
    KIEM_TRA_DUNG(bst.rong());

    bst.chen(50, "Nam Muoi");
    bst.chen(30, "Ba Muoi");
    bst.chen(70, "Bay Muoi");
    bst.chen(20, "Hai Muoi");
    bst.chen(40, "Bon Muoi");
    bst.chen(60, "Sau Muoi");
    bst.chen(80, "Tam Muoi");

    KIEM_TRA_BANG(bst.kichThuoc(), 7);
    KIEM_TRA_DUNG(bst.chua(50));
    KIEM_TRA_DUNG(bst.chua(40));
    KIEM_TRA_SAI(bst.chua(999));

    KIEM_TRA_BANG(*bst.tim(30), "Ba Muoi");

    // Xoa nut la (20)
    KIEM_TRA_DUNG(bst.xoa(20));
    KIEM_TRA_BANG(bst.kichThuoc(), 6);
    KIEM_TRA_SAI(bst.chua(20));

    // Xoa nut 2 con (50 - goc)
    KIEM_TRA_DUNG(bst.xoa(50));
    KIEM_TRA_BANG(bst.kichThuoc(), 5);
    KIEM_TRA_SAI(bst.chua(50));
    KIEM_TRA_DUNG(bst.chua(60));
    KIEM_TRA_DUNG(bst.chua(70));

    // Duyet trung thu tu (In-order)
    DanhSach<int> thuTuKhoa;
    bst.duyetTrungThuTu([&](int k, const Chuoi&) {
        thuTuKhoa.them(k);
    });
    KIEM_TRA_BANG(thuTuKhoa.kichThuoc(), 5);
    for (int i = 0; i < thuTuKhoa.kichThuoc() - 1; ++i)
    {
        KIEM_TRA_DUNG(thuTuKhoa[i] < thuTuKhoa[i + 1]);
    }

    // lower_bound va floor
    int kKq = 0;
    Chuoi vKq;
    KIEM_TRA_DUNG(bst.nhoNhatLonHonBang(35, kKq, vKq));
    KIEM_TRA_BANG(kKq, 40);

    KIEM_TRA_DUNG(bst.lonNhatNhoHonBang(65, kKq, vKq));
    KIEM_TRA_BANG(kKq, 60);
}

void kiemThuBangBam()
{
    KiemThu::batDauNhom("BangBam<K, V>");

    BangBam<Chuoi, int> bang(4);
    KIEM_TRA_DUNG(bang.rong());

    bang.chen("admin", 1);
    bang.chen("staff", 2);
    bang.chen("thinh", 3);
    bang.chen("an", 4);
    bang.chen("khach", 5);

    KIEM_TRA_BANG(bang.kichThuoc(), 5);
    KIEM_TRA_DUNG(bang.chua("admin"));
    KIEM_TRA_DUNG(bang.chua("staff"));
    KIEM_TRA_BANG(*bang.tim("thinh"), 3);

    // Operator[]
    KIEM_TRA_BANG(bang["admin"], 1);
    bang["vip"] = 999;
    KIEM_TRA_BANG(bang["vip"], 999);
    KIEM_TRA_BANG(bang.kichThuoc(), 6);

    // Xoa
    KIEM_TRA_DUNG(bang.xoa("staff"));
    KIEM_TRA_BANG(bang.kichThuoc(), 5);
    KIEM_TRA_SAI(bang.chua("staff"));

    // Bang bam voi khoa Cap<int, Chuoi>
    BangBam<Cap<int, Chuoi>, int> lichSan(8);
    lichSan.chen(taoCap(1, Chuoi("2026-10-30")), 100);
    KIEM_TRA_BANG(*lichSan.tim(taoCap(1, Chuoi("2026-10-30"))), 100);
}

void kiemThuNgay()
{
    KiemThu::batDauNhom("Ngay");

    KIEM_TRA_DUNG(Ngay::laNamNhuan(2024));
    KIEM_TRA_SAI(Ngay::laNamNhuan(2026));

    Ngay n1(28, 2, 2024);
    Ngay n2(29, 2, 2024);
    KIEM_TRA_BANG(n2 - n1, 1);

    Ngay n3 = n2 + 1;
    KIEM_TRA_BANG(n3.getNgay(), 1);
    KIEM_TRA_BANG(n3.getThang(), 3);
    KIEM_TRA_BANG(n3.getNam(), 2024);

    Ngay n4 = Ngay::tuChuoi("2026-10-30");
    KIEM_TRA_BANG(n4.sangChuoi(), "2026-10-30");
    KIEM_TRA_BANG(n4.getNgay(), 30);
    KIEM_TRA_BANG(n4.getThang(), 10);
    KIEM_TRA_BANG(n4.getNam(), 2026);

    KIEM_TRA_NEM_NGOAI_LE(Ngay(31, 4, 2026), NgoaiLeDuLieu); // thang 4 chi co 30 ngay
}

void kiemThuGioPhutVaKhungGio()
{
    KiemThu::batDauNhom("GioPhut va KhungGio");

    GioPhut g1(17, 30);
    GioPhut g2(19, 0);
    KIEM_TRA_BANG(g1.getTongPhut(), 1050);
    KIEM_TRA_BANG(g2 - g1, 90);
    KIEM_TRA_BANG(g1.sangChuoi(), "17:30");

    KhungGio kg1(g1, g2); // 17:30 - 19:00
    KIEM_TRA_BANG(kg1.soPhut(), 90);
    KIEM_TRA_BANG(kg1.soGio(), 1.5);

    KhungGio kg2(GioPhut(18, 0), GioPhut(20, 0)); // 18:00 - 20:00 (giao nhau)
    KIEM_TRA_DUNG(kg1.giaoNhau(kg2));
    KIEM_TRA_DUNG(kg2.giaoNhau(kg1));

    KhungGio kg3(GioPhut(19, 0), GioPhut(21, 0)); // 19:00 - 21:00 (lien ke, khong giao nhau)
    KIEM_TRA_SAI(kg1.giaoNhau(kg3));
}

void kiemThuTien()
{
    KiemThu::batDauNhom("Tien");

    Tien t1 = 300000.0;
    Tien t2 = 70000.0;
    Tien t3 = t1 + t2;
    KIEM_TRA_BANG(t3.sangDinhDangVnd(), "370.000 đ");
    KIEM_TRA_BANG(t3.sangChuoi(), "370000");

    Tien t4 = 1250000.0;
    KIEM_TRA_BANG(t4.sangDinhDangVnd(), "1.250.000 đ");

    Tien t5 = t1 - t2;
    KIEM_TRA_BANG(t5.getGiaTri(), 230000.0);

    Tien t6 = t1 * 1.5;
    KIEM_TRA_BANG(t6.getGiaTri(), 450000.0);

    KIEM_TRA_DUNG(t1 < t4);
    KIEM_TRA_SAI(t4 < t1);
}

int main()
{
    std::cout << "CHAY BO TEST TIEN ICH (MILESTONE 2)\n";
    kiemThuCayNhiPhan();
    kiemThuBangBam();
    kiemThuNgay();
    kiemThuGioPhutVaKhungGio();
    kiemThuTien();

    return KiemThu::tongKet();
}

