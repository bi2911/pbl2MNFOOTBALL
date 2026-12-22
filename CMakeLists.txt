cmake_minimum_required(VERSION 3.20)
project(MiniFootball VERSION 1.0 LANGUAGES CXX C)

# Chi bien dich bang chuan C++17 (code du an) va C99 (thu vien Raylib)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 99)

# Ho tro tieng Viet UTF-8 tren Windows
if (MINGW)
    add_compile_options(-finput-charset=UTF-8 -fexec-charset=UTF-8)
elseif (MSVC)
    add_compile_options(/utf-8)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS NOMINMAX)
endif()

# Tim thu vien Raylib; neu chua cai thi tu tai ban 5.5
find_package(raylib QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

# Lien ket tinh de file .exe tu chay ma khong can chep kem DLL cua MinGW
if (MINGW)
    add_link_options(-static)
endif()

# =============================================================================
# Chuong trinh chinh: MiniFootball
# =============================================================================
set(APP_SOURCES
    main.cpp
    src/TaiKhoan.cpp
    src/KhachHang.cpp
    src/SanBong.cpp
    src/CacLoaiSan.cpp
    src/LichSan.cpp
    src/DatSan.cpp
    src/DichVu.cpp
    src/ChiTietDichVu.cpp
    src/HoaDon.cpp
    src/QuanLyTaiKhoan.cpp
    src/QuanLyKhachHang.cpp
    src/QuanLySan.cpp
    src/QuanLyDatSan.cpp
    src/QuanLyDichVu.cpp
    src/QuanLyHoaDon.cpp
    src/BoDatSan.cpp
    src/SessionManager.cpp
    src/Validator.cpp
    src/GiaTheoTungGio.cpp
    src/CsvKhoDuLieu.cpp
    src/DongBoDuLieu.cpp
    ui/UIHelper.cpp
    ui/QuanLyManHinh.cpp
    ui/LoginUI.cpp
    ui/CustomerUI.cpp
    ui/StaffUI.cpp
    ui/AdminUI.cpp
)

add_executable(MiniFootball ${APP_SOURCES})
target_include_directories(MiniFootball PRIVATE include/ ui/)
target_link_libraries(MiniFootball PRIVATE raylib winmm gdi32 opengl32 shell32 user32)

# Sao chep du lieu CSV, font chu va tao thu muc export canh file .exe
file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/export)
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/data DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# =============================================================================
# 3 chuong trinh kiem thu (CTDL, Tien Ich, Nghiep Vu)
# =============================================================================
add_executable(test_ctdl tests/test_ctdl.cpp)
target_include_directories(test_ctdl PRIVATE include/)

add_executable(test_tienich tests/test_tienich.cpp)
target_include_directories(test_tienich PRIVATE include/)

add_executable(test_nghiepvu
    tests/test_nghiepvu.cpp
    src/KhachHang.cpp
    src/TaiKhoan.cpp
    src/SanBong.cpp
    src/CacLoaiSan.cpp
    src/DichVu.cpp
    src/DatSan.cpp
    src/HoaDon.cpp
    src/ChiTietDichVu.cpp
    src/QuanLySan.cpp
    src/QuanLyKhachHang.cpp
    src/QuanLyTaiKhoan.cpp
    src/QuanLyDichVu.cpp
    src/QuanLyDatSan.cpp
    src/QuanLyHoaDon.cpp
    src/LichSan.cpp
    src/BoDatSan.cpp
    src/Validator.cpp
    src/GiaTheoTungGio.cpp
    src/CsvKhoDuLieu.cpp
)
target_include_directories(test_nghiepvu PRIVATE include/)
