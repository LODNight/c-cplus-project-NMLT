#pragma once


#ifndef SACH_H
#define SACH_H
#define MAX 200


// ============================
//  STRUCT SÁCH
// ============================
struct Sach {
    char ISBN[10];
    char tenSach[100];
    char tenTacGia[50];
    char tenNXB[100];
    char namXB[5];
    char theLoai[50];
    int giaTien;
    int soLuong;
};


extern Sach dsSach[MAX];
extern int tongSoSach;

void docFileSach();
void ghiFileSach();

// In Thong Tin Sach
void inThongTinToanBoSach();
void inThongTinSachv1(int i);
void inThongTinSachv2(int i);
void inThongTinSachv3(int i);
void inTongSoLuongSach();
void inTongSoLuongSachTheoTheLoai();
void inThongTinSachSauKhiTimThayISBNv1(char timISBN[]);
void inThongTinSachSauKhiTimThayISBNv2(char timISBN[]);
void inThongTinSachSauKhiTimThayTen(char timSach[]);

// Them Sach
void themThongTinSach();
void themTenSach(int vitri);
void themTenTacGia(int vitri);
void themNhaXuatBan(int vitri);
void themNamXuatBan(int vitri);
void themTheLoai(int vitri);
void themGiaSach(int vitri);
void themSoLuongSach(int vitri);

// Chinh sua toan bo Sach
void chinhSuaSach(char timISBN[]);
void thayDoiSoLuongSach(char timISBN[], int soLuong);

// Xoa Sach
void xoaSach(char timISBN[]);

// Tim kiem Sach
int timSachTheoISBN(char timISBN[]);
int timSachTheoTen(char timSach[]);
int timGiaSachSachTheoISBN(char timISBN[]);
int timSoLuongSachTheoISBN(char timISBN[]);

#endif