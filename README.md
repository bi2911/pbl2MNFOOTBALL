# Mini Football 24/7 — Phần mềm Quản lý Sân bóng Mini (PBL2)

Đồ án PBL2 xây dựng phần mềm quản lý sân bóng mini bằng **C++17** và thư viện đồ họa **Raylib** trên **Windows**.

## Cấu trúc thư mục
- `main.cpp`: Điểm khởi chạy chương trình và vòng lặp giao diện Raylib.
- `include/`: Các file header (cấu trúc dữ liệu tự cài đặt, model, lớp quản lý, tiện ích).
- `src/`: Mã nguồn cài đặt phần xử lý nghiệp vụ và đọc/ghi CSV.
- `ui/`: Các màn hình giao diện (Đăng nhập, Khách hàng, Nhân viên, Admin).
- `tests/`: 3 chương trình kiểm thử (`test_ctdl.cpp`, `test_tienich.cpp`, `test_nghiepvu.cpp`).
- `data/`: Dữ liệu mẫu dạng CSV.
- `assets/`: Font chữ tiếng Việt (`BeVietnamPro-Regular.ttf`).
- `CMakeLists.txt`: File cấu hình biên dịch bằng CMake trên Windows.

## Yêu cầu trên Windows
- CMake (tối thiểu 3.20)
- MinGW-w64 (`g++`) và Ninja

*(Lần cấu hình đầu tiên cần kết nối Internet để CMake tự tải Raylib 5.5 nếu máy chưa cài sẵn.)*

## Cách build và chạy

Mở terminal tại thư mục này và chạy 2 lệnh:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

Chạy chương trình chính:

```powershell
cd build
.\MiniFootball.exe
```

Chạy 3 chương trình kiểm thử (đứng trong thư mục `build`):

```powershell
.\test_ctdl.exe
.\test_tienich.exe
.\test_nghiepvu.exe
```

## Tài khoản mẫu (`data/taikhoan.csv`)
| Vai trò | Tài khoản | Mật khẩu |
| --- | --- | --- |
| Admin | `admin` | `admin123` |
| Nhân viên | `staff` | `staff123` |
| Khách hàng | `thinh123` | `1234` |
