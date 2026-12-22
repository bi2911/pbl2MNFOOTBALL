#pragma once

#include "ctdl/DanhSach.h"
#include "TaiKhoan.h"
#include "KhachHang.h"
#include "SanBong.h"
#include "DatSan.h"
#include "DichVu.h"
#include "HoaDon.h"

struct DuLieu
{
    DanhSach<KhachHang> khachHang;
    DanhSach<TaiKhoan*> taiKhoan;
    DanhSach<SanBong*>  sanBong;
    DanhSach<DatSan>    datSan;
    DanhSach<DichVu>    dichVu;
    DanhSach<HoaDon>    hoaDon;
};

class IKhoDuLieu
{
public:
    virtual ~IKhoDuLieu() = default;

    virtual DuLieu tai() const = 0;
    virtual bool   luu(const DuLieu& duLieu) = 0;
};
