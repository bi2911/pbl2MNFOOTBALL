#pragma once

#include "IKhoDuLieu.h"
#include "QuanLyKhachHang.h"
#include "QuanLyTaiKhoan.h"
#include "QuanLySan.h"
#include "QuanLyDatSan.h"
#include "QuanLyDichVu.h"
#include "QuanLyHoaDon.h"

class DongBoDuLieu
{
private:
    IKhoDuLieu&      kho;
    QuanLyKhachHang& qlKH;
    QuanLyTaiKhoan&  qlTK;
    QuanLySan&       qlSan;
    QuanLyDatSan&    qlDS;
    QuanLyDichVu&    qlDV;
    QuanLyHoaDon&    qlHD;

public:
    DongBoDuLieu(IKhoDuLieu& kho,
                 QuanLyKhachHang& qlKH,
                 QuanLyTaiKhoan&  qlTK,
                 QuanLySan&       qlSan,
                 QuanLyDatSan&    qlDS,
                 QuanLyDichVu&    qlDV,
                 QuanLyHoaDon&    qlHD);

    void tai();
    bool luu();
};
