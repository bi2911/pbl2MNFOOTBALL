#include "QuanLyManHinh.h"
#include "LoginUI.h"
#include "CustomerUI.h"
#include "StaffUI.h"
#include "AdminUI.h"

QuanLyManHinh::~QuanLyManHinh()
{
    for (int i = 0; i < danhSachSoHuu.size(); ++i)
    {
        delete danhSachSoHuu[i];
    }
    danhSachSoHuu.clear();
}

void QuanLyManHinh::dangKy(Screen loai, ManHinh* mh)
{
    if (!mh) return;
    int khoa = static_cast<int>(loai);
    bangManHinh[khoa] = mh;
    danhSachSoHuu.push_back(mh);
}

void QuanLyManHinh::dangKyHam(Screen loai, ManHinhHam::HamVe fn)
{
    if (!fn) return;
    ManHinh* mh = new ManHinhHam(fn);
    dangKy(loai, mh);
}

void QuanLyManHinh::ve(Screen loai, AppState& app)
{
    int khoa = static_cast<int>(loai);
    ManHinh** timThay = bangManHinh.tim(khoa);
    if (timThay && *timThay)
    {
        (*timThay)->ve(app);
    }
}

void QuanLyManHinh::dangKyMacDinh()
{
    // He thong dang nhap / dang ky
    dangKyHam(Screen::LOGIN,    DrawLoginScreen);
    dangKyHam(Screen::REGISTER, DrawRegisterScreen);

    // Mien khach hang
    dangKyHam(Screen::CUSTOMER_DASHBOARD,        DrawCustomerDashboard);
    dangKyHam(Screen::CUSTOMER_FIELDS,           DrawCustomerFields);
    dangKyHam(Screen::CUSTOMER_BOOKING,          DrawCustomerBookingForm);
    dangKyHam(Screen::CUSTOMER_BOOKING_CONFIRM,  DrawCustomerBookingConfirm);
    dangKyHam(Screen::CUSTOMER_MY_BOOKINGS,      DrawCustomerMyBookings);
    dangKyHam(Screen::CUSTOMER_MY_INVOICES,      DrawCustomerMyInvoices);
    dangKyHam(Screen::CUSTOMER_INVOICE_DETAIL,   DrawCustomerInvoiceDetail);
    dangKyHam(Screen::CUSTOMER_PROFILE,          DrawCustomerProfile);
    dangKyHam(Screen::CUSTOMER_CHANGE_PASSWORD,  DrawCustomerChangePassword);

    // Mien nhan vien
    dangKyHam(Screen::STAFF_DASHBOARD,      DrawStaffDashboard);
    dangKyHam(Screen::STAFF_FIELDS,         DrawStaffFields);
    dangKyHam(Screen::STAFF_FIELD_FORM,     DrawStaffFieldForm);
    dangKyHam(Screen::STAFF_CUSTOMERS,      DrawStaffCustomers);
    dangKyHam(Screen::STAFF_CUSTOMER_FORM,  DrawStaffCustomerForm);
    dangKyHam(Screen::STAFF_BOOKINGS,       DrawStaffBookings);
    dangKyHam(Screen::STAFF_BOOKING_FORM,   DrawStaffBookingForm);
    dangKyHam(Screen::STAFF_INVOICES,       DrawStaffInvoices);
    dangKyHam(Screen::STAFF_INVOICE_DETAIL, DrawStaffInvoiceDetail);
    dangKyHam(Screen::STAFF_SERVICES,       DrawStaffServices);
    dangKyHam(Screen::STAFF_SERVICE_FORM,   DrawStaffServiceForm);
    dangKyHam(Screen::STAFF_GRID,           DrawStaffGrid);

    // Mien quan tri vien
    dangKyHam(Screen::ADMIN_DASHBOARD,    DrawAdminDashboard);
    dangKyHam(Screen::ADMIN_ACCOUNTS,     DrawAdminAccounts);
    dangKyHam(Screen::ADMIN_ACCOUNT_FORM, DrawAdminAccountForm);
    dangKyHam(Screen::ADMIN_REVENUE,      DrawAdminRevenue);
}

