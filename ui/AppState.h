#pragma once

#include "CacLoaiSan.h"
#include "CsvKhoDuLieu.h"
#include "DongBoDuLieu.h"
#include "GiaTheoTungGio.h"
#include "QuanLyDatSan.h"
#include "QuanLyDichVu.h"
#include "QuanLyHoaDon.h"
#include "QuanLyKhachHang.h"
#include "QuanLySan.h"
#include "QuanLyTaiKhoan.h"
#include "Screen.h"
#include "SessionManager.h"
#include "ctdl/NganXep.h"

struct AppState {
  GiaTheoTungGio chinhSachGia;

  CsvKhoDuLieu khoDuLieu{"data"};

  QuanLyKhachHang qlKH;
  QuanLyTaiKhoan qlTK;
  QuanLySan qlSan;
  QuanLyDatSan qlDS;
  QuanLyDichVu qlDV;
  QuanLyHoaDon qlHD;

  DongBoDuLieu dongBo;

  SessionManager session;

  Screen currentScreen = Screen::LOGIN;
  NganXep<Screen> lichSuManHinh;

  int selectedDatSanId = -1;
  int selectedHoaDonId = -1;
  int selectedSanId = -1;
  int selectedKhachHangId = -1;
  int selectedTaiKhoanId = -1;
  int selectedDichVuId = -1;
  bool formEditMode = false;

  AppState()
      : qlDS(qlSan, qlKH, chinhSachGia), qlHD(qlDV, qlDS, &qlKH),
        dongBo(khoDuLieu, qlKH, qlTK, qlSan, qlDS, qlDV, qlHD) {}

  void loadAll() {
    dongBo.tai();

    qlTK.khoiTaoAdmin("admin", "admin123");
  }

  void saveAll() { dongBo.luu(); }

  void goTo(Screen s) {
    if (s == currentScreen)
      return;

    if (s == Screen::LOGIN || s == Screen::CUSTOMER_DASHBOARD ||
        s == Screen::STAFF_DASHBOARD || s == Screen::ADMIN_DASHBOARD) {
      lichSuManHinh.clear();
      currentScreen = s;
      return;
    }

    if (!lichSuManHinh.empty() && lichSuManHinh.back() == s) {
      lichSuManHinh.pop_back();
      currentScreen = s;
      return;
    }

    lichSuManHinh.push_back(currentScreen);
    currentScreen = s;
  }

  void goBack() {
    if (lichSuManHinh.empty()) {
      if (session.isAdmin())
        currentScreen = Screen::ADMIN_DASHBOARD;
      else if (session.isStaff())
        currentScreen = Screen::STAFF_DASHBOARD;
      else if (session.isCustomer())
        currentScreen = Screen::CUSTOMER_DASHBOARD;
      else
        currentScreen = Screen::LOGIN;
      return;
    }

    currentScreen = lichSuManHinh.back();
    lichSuManHinh.pop_back();
  }
};
