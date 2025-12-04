#pragma once


#ifndef DOCGIA_H
#define DOCGIA_H


#define MAX 200

// Khởi tạo Struct
struct DocGia {
    char maDG[7];
    char tenDG[40];
    char cmnd[12];
    int gioiTinh; // 0: Nam, 1: Nu, 2: Khac
    char email[40];
    char diachi[100];
    char ngayLapThe[20];
    char ngayHetHanThe[20];
};


extern DocGia dsDG[MAX];
extern int tongSoDG;

// --- Xử lý File ---
void docFileDocGia();
void ghiFile();


// --- In dữ liệu ---
void inThongTinToanBoDocGia();
void inThongTinDocGiav1(int i);
void inThongTinDocGiav2(int i);
void inThongTinDocGiav3(int i);
void inThongTinDocGiaSauKhiTimTheoMaDG(char maDGtim[]);
void inThongTinDocGiaSauKhiTimTheoCMND(char timCMND[]);
void inThongTinDocGiaSauKhiTimTheoCMNDv2(char timCMND[]);
void inTongSoLuongDocGia();
void inTongSoLuongDocGiaTheoGioiTinh();

// --- Tìm kiếm ---
int timDocGiaTheoCMND(char timCMND[]);
void timDocGiaTheoTen(char tenDG[]);
void timMaDocGiaTheoCMND(char timCMND[], char ketqua[]);
void timCMNDDocGiaTheoMaDG(char maDGtim[], char ketqua[]);

// --- Thêm/Sửa/Xóa độc giả ---
void themThongTinDocGia();
void suaThongTinDocGia(char timCMND[]);
void xoaDGTheoCMND(char timCMND[]);

// --- Kiểm tra dữ liệu ---
void kiemTraCMNDDocGia(char out[]);
void kiemTraEmail(char out[]);
bool kiemTraNgayHopLe(int d, int m, int y);
void kiemTraNgayLapThe();
int timNamNhuan(int y);
int timSoNgayTrongThang(int m, int y);
bool kiemTraNgayHopLe(int d, int m, int y);
void kiemTraNgayLapThe(DocGia* dg);
void themNgayHetHanThe(int d, int m, int y , DocGia* dg);
#endif