#include "KiemThu.h"
#include "ctdl/Cap.h"
#include "ctdl/DanhSach.h"
#include "ctdl/Chuoi.h"
#include "ctdl/DanhSachLienKet.h"
#include "ctdl/NganXep.h"
#include "ctdl/ThuatToan.h"
#include "tienich/NgoaiLe.h"
#include <sstream>

void kiemThuCap()
{
    KiemThu::batDauNhom("Cap<A, B>");

    Cap<int, Chuoi> c1(1, "San 1");
    KIEM_TRA_BANG(c1.dau, 1);
    KIEM_TRA_BANG(c1.cuoi, Chuoi("San 1"));

    Cap<int, Chuoi> c2(1, "San 1");
    Cap<int, Chuoi> c3(2, "San 2");
    KIEM_TRA_DUNG(c1 == c2);
    KIEM_TRA_DUNG(c1 < c3);
    KIEM_TRA_SAI(c3 < c1);

    auto c4 = taoCap(10, 20);
    KIEM_TRA_BANG(c4.dau, 10);
    KIEM_TRA_BANG(c4.cuoi, 20);
}

void kiemThuDanhSach()
{
    KiemThu::batDauNhom("DanhSach<T>");

    DanhSach<int> ds;
    KIEM_TRA_DUNG(ds.rong());
    KIEM_TRA_BANG(ds.kichThuoc(), 0);

    for (int i = 1; i <= 10; ++i)
    {
        ds.them(i * 10);
    }
    KIEM_TRA_BANG(ds.kichThuoc(), 10);
    KIEM_TRA_BANG(ds[0], 10);
    KIEM_TRA_BANG(ds[9], 100);
    KIEM_TRA_BANG(ds.phanTuCuoi(), 100);

    // Chen vao vi tri 2
    ds.chen(2, 999);
    KIEM_TRA_BANG(ds[2], 999);
    KIEM_TRA_BANG(ds.kichThuoc(), 11);

    // Xoa tai vi tri 2
    ds.xoaTai(2);
    KIEM_TRA_BANG(ds[2], 30);
    KIEM_TRA_BANG(ds.kichThuoc(), 10);

    // Range-based for loop
    int tong = 0;
    for (int x : ds)
    {
        tong += x;
    }
    KIEM_TRA_BANG(tong, 550);

    // Kiem tra ngoai le chi so
    KIEM_TRA_NEM_NGOAI_LE(ds[-1], NgoaiLeChiSo);
    KIEM_TRA_NEM_NGOAI_LE(ds[100], NgoaiLeChiSo);

    // Rule of Three: Copy Constructor
    DanhSach<int> dsCopy(ds);
    KIEM_TRA_BANG(dsCopy.kichThuoc(), 10);
    KIEM_TRA_BANG(dsCopy[0], 10);
    dsCopy[0] = 777;
    KIEM_TRA_BANG(ds[0], 10); // ds goc khong bi anh huong

    // Assignment operator
    DanhSach<int> dsAssign;
    dsAssign = dsCopy;
    KIEM_TRA_BANG(dsAssign[0], 777);

    // Move constructor
    DanhSach<int> dsMove(std::move(dsAssign));
    KIEM_TRA_BANG(dsMove[0], 777);
    KIEM_TRA_BANG(dsAssign.kichThuoc(), 0);
}

void kiemThuChuoi()
{
    KiemThu::batDauNhom("Chuoi");

    Chuoi s1 = "Xin chao";
    KIEM_TRA_BANG(s1.doDai(), 8);
    KIEM_TRA_BANG(s1, "Xin chao");

    Chuoi s2 = " Football 24/7 ";
    Chuoi s3 = s1 + s2;
    KIEM_TRA_BANG(s3, "Xin chao Football 24/7 ");

    // Trim
    Chuoi trimmed = s2.catKhoangTrang();
    KIEM_TRA_BANG(trimmed, "Football 24/7");

    // Chu hoa, chu thuong
    KIEM_TRA_BANG(trimmed.chuThuong(), "football 24/7");
    KIEM_TRA_BANG(trimmed.chuHoa(), "FOOTBALL 24/7");

    // Tim kiem va chuoi con
    KIEM_TRA_DUNG(trimmed.chua("ball"));
    KIEM_TRA_BANG(trimmed.timKiem("24/7"), 9);
    KIEM_TRA_BANG(trimmed.chuoiCon(0, 4), "Foot");

    // Bat dau / ket thuc
    KIEM_TRA_DUNG(trimmed.batDauBang("Foot"));
    KIEM_TRA_DUNG(trimmed.ketThucBang("24/7"));

    // Chuyen doi so
    Chuoi soInt = Chuoi::tuSo(123456);
    KIEM_TRA_BANG(soInt, "123456");
    KIEM_TRA_BANG(soInt.sangSoNguyen(), 123456);

    Chuoi soThuc = Chuoi::tuSoThuc(150000.5, 1);
    KIEM_TRA_BANG(soThuc, "150000.5");
    KIEM_TRA_BANG(soThuc.sangSoThuc(), 150000.5);

    Chuoi chuoiLoi = "abc12";
    KIEM_TRA_NEM_NGOAI_LE(chuoiLoi.sangSoNguyen(), NgoaiLeDuLieu);

    // Tach CSV
    Chuoi dongCsv = "1,San 1 (5 nguoi),5,1";
    DanhSach<Chuoi> cot = dongCsv.tach(',');
    KIEM_TRA_BANG(cot.kichThuoc(), 4);
    KIEM_TRA_BANG(cot[0], "1");
    KIEM_TRA_BANG(cot[1], "San 1 (5 nguoi)");
    KIEM_TRA_BANG(cot[2], "5");
    KIEM_TRA_BANG(cot[3], "1");

    // docDong
    std::istringstream iss("Dong 1\nDong 2\r\nDong 3");
    Chuoi dong;
    KIEM_TRA_DUNG(Chuoi::docDong(iss, dong));
    KIEM_TRA_BANG(dong, "Dong 1");
    KIEM_TRA_DUNG(Chuoi::docDong(iss, dong));
    KIEM_TRA_BANG(dong, "Dong 2");
    KIEM_TRA_DUNG(Chuoi::docDong(iss, dong));
    KIEM_TRA_BANG(dong, "Dong 3");
    KIEM_TRA_SAI(Chuoi::docDong(iss, dong));
}

void kiemThuDanhSachLienKet()
{
    KiemThu::batDauNhom("DanhSachLienKet<T>");

    DanhSachLienKet<Chuoi> dslk;
    KIEM_TRA_DUNG(dslk.rong());

    dslk.themCuoi("Nuoc suoi");
    dslk.themCuoi("Bong da");
    dslk.themDau("Ao bib");

    KIEM_TRA_BANG(dslk.kichThuoc(), 3);
    KIEM_TRA_BANG(dslk.phanTuDau(), "Ao bib");
    KIEM_TRA_BANG(dslk.phanTuCuoi(), "Bong da");

    // Xoa gia tri
    KIEM_TRA_DUNG(dslk.xoaGiaTriDauTien("Bong da"));
    KIEM_TRA_BANG(dslk.kichThuoc(), 2);
    KIEM_TRA_BANG(dslk.phanTuCuoi(), "Nuoc suoi");

    // Copy constructor (Rule of Three)
    DanhSachLienKet<Chuoi> copyList(dslk);
    KIEM_TRA_BANG(copyList.kichThuoc(), 2);
    copyList.themCuoi("Gang tay");
    KIEM_TRA_BANG(copyList.kichThuoc(), 3);
    KIEM_TRA_BANG(dslk.kichThuoc(), 2);

    // xoaNeu
    int daXoa = copyList.xoaNeu([](const Chuoi& item) {
        return item.batDauBang("Ao");
    });
    KIEM_TRA_BANG(daXoa, 1);
    KIEM_TRA_BANG(copyList.phanTuDau(), "Nuoc suoi");
}

void kiemThuNganXep()
{
    KiemThu::batDauNhom("NganXep<T>");

    NganXep<int> st;
    KIEM_TRA_DUNG(st.rong());

    st.day(10);
    st.day(20);
    st.day(30);
    KIEM_TRA_BANG(st.kichThuoc(), 3);
    KIEM_TRA_BANG(st.dinh(), 30);

    KIEM_TRA_BANG(st.layRa(), 30);
    KIEM_TRA_BANG(st.dinh(), 20);
    KIEM_TRA_BANG(st.kichThuoc(), 2);

    st.layRa();
    st.layRa();
    KIEM_TRA_DUNG(st.rong());
    KIEM_TRA_NEM_NGOAI_LE(st.layRa(), NgoaiLeChiSo);
    KIEM_TRA_NEM_NGOAI_LE(st.dinh(), NgoaiLeChiSo);
}

void kiemThuThuatToan()
{
    KiemThu::batDauNhom("ThuatToan");

    int a = 5, b = 10;
    ThuatToan::hoanDoi(a, b);
    KIEM_TRA_BANG(a, 10);
    KIEM_TRA_BANG(b, 5);
    KIEM_TRA_BANG(ThuatToan::nhoNhat(a, b), 5);
    KIEM_TRA_BANG(ThuatToan::lonNhat(a, b), 10);

    DanhSach<int> ds;
    ds.them(42);
    ds.them(15);
    ds.them(88);
    ds.them(8);
    ds.them(23);

    ThuatToan::sapXep(ds);
    KIEM_TRA_BANG(ds[0], 8);
    KIEM_TRA_BANG(ds[1], 15);
    KIEM_TRA_BANG(ds[2], 23);
    KIEM_TRA_BANG(ds[3], 42);
    KIEM_TRA_BANG(ds[4], 88);

    // Tim kiem nhi phan
    KIEM_TRA_BANG(ThuatToan::timKiemNhiPhan(ds, 23), 2);
    KIEM_TRA_BANG(ThuatToan::timKiemNhiPhan(ds, 999), -1);

    // Loc neu
    auto dsChan = ThuatToan::locNeu(ds, [](int x) { return x % 2 == 0; });
    KIEM_TRA_BANG(dsChan.kichThuoc(), 3); // 8, 42, 88
}

int main()
{
    std::cout << "CHAY BO TEST CTDL (MILESTONE 1)\n";
    kiemThuCap();
    kiemThuDanhSach();
    kiemThuChuoi();
    kiemThuDanhSachLienKet();
    kiemThuNganXep();
    kiemThuThuatToan();

    return KiemThu::tongKet();
}

