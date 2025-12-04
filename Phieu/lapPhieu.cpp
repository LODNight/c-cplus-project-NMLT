#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "lapPhieu.h"
#include "../DocGia/docGia.h"
#include "../Sach/sach.h"

#define MAX 200

// ------------------ Biến toàn cục ------------------
PhieuMuon dsPM[MAX];
PhieuTra  dsPT[MAX];
int tongPM = 0;
int tongPT = 0;


// ============= [PHIEU MUON SACH] =============

// ------------------------------
// docFilePhieuMuon()
//  Chức năng: Đọc dữ liệu từ file phieuMuon.txt
//  Tham số: null
//  Return: void
void docFilePhieuMuon() {
    FILE *f = fopen("Data/phieuMuon.txt", "r");
    if (!f) return;

    tongPM = 0;

    char line[300];

    while (fgets(line, sizeof(line), f)) {

        // loại bỏ \n
        line[strcspn(line, "\n")] = '\0';

        // bỏ qua dòng rỗng
        if (strlen(line) < 5) continue;

        PhieuMuon pm;
        char *token = strtok(line, "|");
        if (!token) continue;
        strcpy(pm.maPM, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pm.maDG, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pm.isbn, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        pm.soLuong = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pm.ngayMuon, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pm.ngayTraDuKien, token);

        token = strtok(NULL, "|");
        if (token)
            strcpy(pm.ngayTraThucTe, token);
        else
            pm.ngayTraThucTe[0] = '\0';

        dsPM[tongPM++] = pm;
    }

    fclose(f);
}

// ------------------------------
// ghiFilePhieuMuon()
//  Chức năng: lưu dữ liệu vào file phieuMuon.txt
//  Tham số: null
//  Return: void
void ghiFilePhieuMuon() {
    FILE *f = fopen("Data/phieuMuon.txt", "w");
    if (!f) return;

    for (int i = 0; i < tongPM; i++) {
        fprintf(f, "%s|%s|%s|%d|%s|%s|%s\n",
            dsPM[i].maPM,
            dsPM[i].maDG,
            dsPM[i].isbn,
            dsPM[i].soLuong,
            dsPM[i].ngayMuon,
            dsPM[i].ngayTraDuKien,
            dsPM[i].ngayTraThucTe
        );
    }
    fclose(f);
}

// ------------------------------
// docFilePhieuMuon()
//  Chức năng: Đọc dữ liệu từ file phieuMuon.txt
//  Tham số: null
//  Return: void
void docFilePhieuTra() {
    FILE *f = fopen("Data/phieuTra.txt", "r");
    if (!f) return;

    tongPT = 0;

    char line[300];

    while (fgets(line, sizeof(line), f)) {

        // Xóa ký tự xuống dòng
        line[strcspn(line, "\n")] = '\0';

        // Bỏ qua dòng rỗng
        if (strlen(line) < 5) continue;

        PhieuTra pt;

        char *token = strtok(line, "|");
        if (!token) continue;
        strcpy(pt.maPT, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pt.maDG, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pt.isbn, token);

        token = strtok(NULL, "|");
        if (!token) continue;
        pt.soLuong = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strcpy(pt.ngayTra, token);

        token = strtok(NULL, "|");
        if (token)
            pt.matSach = atoi(token);
        else
            pt.matSach = 0;

        dsPT[tongPT++] = pt;
    }

    fclose(f);
}


// ------------------------------
// ghiFilePhieuMuon()
//  Chức năng: lưu dữ liệu vào file phieuMuon.txt
//  Tham số: null
//  Return: void
void ghiFilePhieuTra() {
    FILE *f = fopen("Data/phieuTra.txt", "w");

    for (int i = 0; i < tongPT; i++) {
        fprintf(f, "%s|%s|%s|%d|%s|%d\n",
            dsPT[i].maPT,
            dsPT[i].maDG,
            dsPT[i].isbn,
            dsPT[i].soLuong,
            dsPT[i].ngayTra,
            dsPT[i].matSach
        );
    }
    fclose(f);
}

// ------------------------------
// inThongTinToanBoPhieuMuon()
//  Chức năng: In toàn bộ danh sách phiếu mượn sách.
//  Tham số: null
//  Return: void
void inThongTinToanBoPhieuMuon(){
    printf("\n----------------------------------\n");
    printf("\n====== DANH SACH [PHIEU MUON] ======\n");
    if(tongPM  == 0){
        printf("\n>>> Chua co Phieu Muon <<<\n");
        return;
    }
    printf("  ma   | ma DG |  ISBN | SL |   Ngay muon   | Ngay tra du kien | Ngay tra thuc te\n");
    for(int i=0; i < tongPM ; i++){
        printf("%6s | %5s | %5s | %2d | %13s | %16s | %16s\n",
            dsPM[i].maPM,
            dsPM[i].maDG,
            dsPM[i].isbn,
            dsPM[i].soLuong,
            dsPM[i].ngayMuon,
            dsPM[i].ngayTraDuKien,
            dsPM[i].ngayTraThucTe[0] == '\0' ? "(chua tra)" : dsPM[i].ngayTraThucTe
        );
    }
    printf("\n----------------------------------\n");
}

// ------------------------------
// inThongTinPhieuMuonv1()
//  Chức năng: In chi tiết thông tin 1 phiếu mượn theo dạng cột.
//  Tham số: i - vị trí phiếu trong danh sách.
//  Return: void
void inThongTinPhieuMuonv1(int i){
    printf("\tMa phieu:             | %s\n", dsPM[i].maPM);
    printf("\tMa Doc Gia:           | %s\n", dsPM[i].maDG);
    printf("\tMa ISBN:              | %s\n", dsPM[i].isbn);
    printf("\tSo luong sach muon:   | %d\n", dsPM[i].soLuong);
    printf("\tNgay muon sach:       | %s\n", dsPM[i].ngayMuon);
    printf("\tNgay tra du kien:     | %s\n", dsPM[i].ngayTraDuKien);
    
    // Nếu ngày trả trống => in "Chua tra" ngược lại in ngày
    printf("\tNgay tra thuc te:     | %s\n",
        dsPM[i].ngayTraThucTe[0] == '\0' ? "(chua tra)" : dsPM[i].ngayTraThucTe);
};

// ------------------------------
// inThongTinPhieuMuonv2()
//  Chức năng: In rút gọn thông tin phiếu mượn theo dạng hàng ngang.
//  Tham số: i - vị trí phiếu trong danh sách.
//  Return: void
void inThongTinPhieuMuonv2(int i){
    printf("\n%6s | %5s | %5s | %2d | %12s | %12s | %12s",
        dsPM[i].maPM,
        dsPM[i].maDG,
        dsPM[i].isbn,
        dsPM[i].soLuong,
        dsPM[i].ngayMuon,
        dsPM[i].ngayTraDuKien,
        dsPM[i].ngayTraThucTe[0] == '\0' ? "chua tra" : dsPM[i].ngayTraThucTe
    );
}

// ------------------------------
// inThongTinSachTheoDocGia()
//  Chức năng: In danh sách sách mà một độc giả đã mượn.
//  Tham số: maDGTim - mã độc giả cần tìm.
//  Return: void
void inThongTinSachTheoDocGia(char maDGTim[]){
    // In thong tin Sach
    int slSach = 0;

    printf("\n+++ SACH +++\n");
    printf("\n----------------------------------\n");
    for(int i=0; i<tongPM; i++){
        if(strstr(dsPM[i].maDG, maDGTim) != NULL){
            slSach++;
            inThongTinSachv3(i);
        }
    } 
    printf("\n----------------------------------\n");
    if(slSach <= 0){
        printf("\n>>> Khong tim thay sach <<<\n");
    }

}

// ------------------------------
// inThongTinDocGiaTheoISBN()
//  Chức năng: In danh sách độc giả đang mượn sách theo ISBN.
//  Tham số: maISBNTim - mã ISBN cần tìm.
//  Return: void
void inThongTinDocGiaTheoISBN(char maISBNTim[]){
    // In thong tin Sach
    int slDocGia = 0;
    printf("\n+++ THONG TIN DOC GIA MUON SACH +++\n");
    printf("\n----------------------------------\n");
    for(int i=0; i<tongPM; i++){
        if(strstr(dsPM[i].isbn,maISBNTim) != NULL){
            slDocGia++;
            inThongTinDocGiav2(i);
        }
    } 
    printf("\n----------------------------------\n");
    if(slDocGia <= 0){
        printf("\n>>> Khong tim thay Doc Gia muon <<<\n");
    }

}

// ------------------------------
// inSoLuongSachMuon()
//  Chức năng: Thống kê số lượng sách đang được mượn (chưa trả).
//  Tham số: null
//  Return: void
void inSoLuongSachMuon(){
    int soSachDangMuon = 0;
    printf("\n--------- THONG KE SO LUONG SACH DANG DUOC MUON ---------\n");

    for (int i = 0; i < tongPM; i++) {
        if (dsPM[i].ngayTraThucTe[0] == '\0') { // chưa trả
            soSachDangMuon += dsPM[i].soLuong;
        }
    }
    
    if(soSachDangMuon <= 0){
        printf("\n>>> Khong co sach nao dang duoc muon <<<\n");
        return;
    }
    printf("\n------------------------------------------------\n");
    printf("So luong sach dang duoc muon la: %d\n",soSachDangMuon);
    printf("------------------------------------------------\n");

}

// ------------------------------
// themThongTinPhieuMuon()
//  Chức năng: Thêm phiếu mượn mới (nhập CMND, ISBN, SL, auto ngày mượn).
//  Tham số: null
//  Return: void
void themThongTinPhieuMuon(){
    docFileDocGia();
    docFileSach();
    
    if(tongPM >= MAX){
        printf(">> Thu vien da day, khong the them phieu moi <<\n");
    }

    char timCMND[20];
    char timISBN[10];
    int vitriDocGia;
    int vitriSach;
    bool hopLe = false;
    printf("\n====== THEM PHIEU MUON SACH MOI ======\n");
    getchar();
    
    // Su dung CMND cua Doc Gia de them thong tin
    do{
        printf("Nhap CMND Doc Gia: ");
        fgets(timCMND, 20, stdin);
        timCMND[strcspn(timCMND,"\n")] = '\0';
        vitriDocGia = timDocGiaTheoCMND(timCMND);

        if(vitriDocGia >= 0){

            timMaDocGiaTheoCMND(timCMND, dsPM[tongPM].maDG);
            hopLe = true;
        }
        else
            printf("\n>>> Khong hop le. Vui long nhap lai <<<\n");
    } while(!hopLe);

    // Them ma ISBN
    hopLe = false;
    do{
        printf("Nhap ma sach(ISBN): ");
        fgets(timISBN, 10, stdin);
        timISBN[strcspn(timISBN,"\n")] = '\0';
        vitriSach = timSachTheoISBN(timISBN);
        if(vitriSach >= 0){
            strcpy(dsPM[tongPM].isbn,timISBN);
            hopLe = true;
        }
        else
            printf("\n>>> Khong hop le. Vui long nhap lai <<<\n");
    } while(!hopLe);
    
    // Them So luong Sach can muon
    int soLuong;
    int soluongSach = timSoLuongSachTheoISBN(timISBN); 
    hopLe = false;
    do {
        if(soluongSach == 0){
            printf("\n>>> Sach trong kho da het. Vui long chon sach khac <<<");
            return;
        }
        printf("Nhap so luong sach can muon: ");
        scanf("%d", &soLuong);
        if(soLuong < 0){
            printf("\n>>> So luong sach khong hop le <<<\n");
            } 
            else if(soLuong > soluongSach){
                printf("\n>>> Khong du sach <<<\n");
                printf(">>> Hien tai thu vien con lai [%2d] sach [%s] <<<\n\n", soluongSach, timISBN);
            } 
            else {
                if (soLuong > 0 && soLuong <= soluongSach) {
                    dsPM[tongPM].soLuong= soLuong;
                    thayDoiSoLuongSach(timISBN, soLuong);
                    break;
                }
            }
    } while (!hopLe);

    // Ngay muon - AUTO
    themNgayMuonSachTuDong();
    // Ngay tra du kien - AUTO

    
    // Them maPhieuMuon tang tu dong
    sprintf(dsPM[tongPM].maPM,"PM%04d",tongPM+1);
    
    tongPM++;
    ghiFilePhieuMuon();
    // THONG BAO
    printf(">> Them Thanh Cong <<\n");

}


// ===================== [XỬ LÝ THỜI GIAN] =====================

// ------------------------------
// chuyenThangSangSo()
//  Chức năng: Chuyển tên tháng tiếng Anh sang số tương ứng.
//  Tham số: thang - chuỗi tháng (Jan, Feb, ...)
//  Return: số tháng (int)
int chuyenThangSangSo(char *thang) {
    if (strcmp(thang, "Jan") == 0) return 1;
    if (strcmp(thang, "Feb") == 0) return 2;
    if (strcmp(thang, "Mar") == 0) return 3;
    if (strcmp(thang, "Apr") == 0) return 4;
    if (strcmp(thang, "May") == 0) return 5;
    if (strcmp(thang, "Jun") == 0) return 6;
    if (strcmp(thang, "Jul") == 0) return 7;
    if (strcmp(thang, "Aug") == 0) return 8;
    if (strcmp(thang, "Sep") == 0) return 9;
    if (strcmp(thang, "Oct") == 0) return 10;
    if (strcmp(thang, "Nov") == 0) return 11;
    if (strcmp(thang, "Dec") == 0) return 12;
    return 0;
}

// ------------------------------
// themNgayMuonSachTuDong()
//  Chức năng: Tự động lấy ngày hiện tại làm ngày mượn.
//  Tham số: null
//  Return: void
void themNgayMuonSachTuDong(){
    time_t now;
    // Lay ngya hien tai
    time(&now);
    char thoiGian[30];
    // chuyen thoi gian thanh chuoi
    strcpy(thoiGian,ctime(&now));

    char thang[4]; 
    char ngay[4];
    int d,y;

    sscanf(thoiGian,"%s %s %d %*s %d", ngay,thang,&d,&y);

    int m = chuyenThangSangSo(thang);

    if(!kiemTraNgayHopLe(d,m,y)){
        printf("\n>>> LOI: Ngay khong hop le <<<\n");
        return;
    }

    sprintf(dsPM[tongPM].ngayMuon, "%2d/%2d/%4d", d,m,y);
    themNgayTraDuKienTuDong(d,m,y);

}

// ------------------------------
// themNgayTraDuKienTuDong()
//  Chức năng: Tự động tính ngày trả dự kiến sau 7 ngày kể từ ngày mượn.
//  Tham số: d, m, y - ngày, tháng, năm mượn.
//  Return: void
void themNgayTraDuKienTuDong(int d, int m, int y){
    int d_new = d + 7;
    int m_new = m;
    int y_new = y;

    // Nếu vượt quá số ngày trong tháng
    int soNgayThang = timSoNgayTrongThang(m_new, y_new);
    if (d_new > soNgayThang) {
        d_new -= soNgayThang;
        m_new++;
        if (m_new > 12) {
            m_new = 1;
            y_new++;
        }
    }

    sprintf(dsPM[tongPM].ngayTraDuKien, "%2d/%2d/%4d", d_new,m_new,y_new);
}

// ------------------------------
// themNgayTraThucTeTuDong()
//  Chức năng: Ghi nhận ngày trả thực tế bằng thời gian hệ thống.
//  Tham số: i - vị trí phiếu trong danh sách.
//  Return: void
void themNgayTraThucTeTuDong(int i){    
    time_t now;
    // Lay ngya hien tai
    time(&now);
    char thoiGian[30];
    // chuyen thoi gian thanh chuoi
    strcpy(thoiGian,ctime(&now));
    char thang[4]; 
    char ngay[4];
    int d,y;

    sscanf(thoiGian, "%s %s %d %*s %d", ngay, thang, &d, &y);

    int m = chuyenThangSangSo(thang);

    sprintf(dsPM[i].ngayTraThucTe, "%02d/%02d/%04d", d, m, y);
}

// ------------------------------
// themNgayTraThucTeThuCong()
//  Chức năng: Cho phép nhập thủ công ngày trả thực tế.
//  Tham số: i - vị trí phiếu trong danh sách.
//  Return: void
void themNgayTraThucTeThuCong(int i){
    int d,m,y;
    bool hopLe = false;

    do{
        printf("Them ngay tra sach thuc te (dd/mm/yyyy): ");
        scanf("%d/%d/%d",&d,&m,&y);
       
        hopLe = kiemTraNgayHopLe(d,m,y);
        
        if(!hopLe) 
            printf("\n>> Ngay ko hop le. Vui long nhap lai <<\n");
    } while(!hopLe);

    // Lưu chuỗi ngày hợp lệ
    sprintf(dsPM[i].ngayTraThucTe, "%02d/%02d/%04d", d, m, y);
}


// ===================== [CHỈNH SỬA / TRA CỨU PHIẾU MƯỢN] =====================

// ------------------------------
// suaThongTinPhieuMuon()
//  Chức năng: Chỉnh sửa thông tin phiếu mượn theo mã phiếu.
//  Tham số: timPhieuMuon - mã phiếu cần chỉnh sửa.
//  Return: void
void suaThongTinPhieuMuon(char timPhieuMuon[]){
    docFileDocGia();
    docFileSach();
    docFilePhieuMuon();

    int vitriPhieuMuon = timPhieuMuonTheoMa(timPhieuMuon);
    if(vitriPhieuMuon < 0)
        printf("\n>>> Khong tim thay Phieu Muon <<<\n");
    else{
        char timCMND[20];
        char cmndMuon[12];
        bool hopLe = false;
        
        int soLuong;
        int soluongSach = timSoLuongSachTheoISBN(dsPM[vitriPhieuMuon].isbn); 

        printf("\n====== CHINH SUA PHIEU MUON SACH ======\n");
        getchar();  

        // ---------------------
        // Kiem tra Doc Gia
        printf("\nMa Doc Gia hien tai: %s", dsPM[vitriPhieuMuon].maDG);

        timCMNDDocGiaTheoMaDG(dsPM[vitriPhieuMuon].maDG, cmndMuon); 
        printf("\nCMND Doc Gia:  | %s", cmndMuon);
        printf("\nISBN:          | %s", dsPM[vitriPhieuMuon].isbn);
        printf("\nTen Sach:      | %s");
        printf("\nSo luong Sach: | %d", dsPM[vitriPhieuMuon].soLuong);
        printf("\nSo luong Sach con lai: %d",soluongSach);

        // ---------------------
        // Kiem Tra So Luong Sach

        printf("\n---- Chinh sua so luong Sach muon ----\n");

        hopLe = false;
        do {
            printf("Nhap so luong sach can muon: ");
            scanf("%d", &soLuong);
            if(soLuong < 0){
                printf(">>> So luong sach khong hop le <<<\n");
            } 
            else if(soLuong > soluongSach){
                printf(">>> Khong du sach <<<\n");
            } 
            else {
                if (soLuong > 0 && soLuong <= soluongSach) {
                    dsPM[vitriPhieuMuon].soLuong = soLuong;
                    thayDoiSoLuongSach(dsPM[vitriPhieuMuon].isbn, soLuong);
                    hopLe = true;
                    break;
                }
            }
        } while (!hopLe);

        if(hopLe){
            printf("\n>>> Chinh sua so luong Sach thanh cong <<<\n");
        } 
        else {
            printf("\n>>> Chinh sua That bai <<<\n");
        }
    }
}

// ------------------------------
// timPhieuMuonTheoMa()
//  Chức năng: Tìm vị trí phiếu mượn theo mã phiếu mượn.
//  Tham số: timPhieuMuon - mã phiếu cần tìm.
//  Return: vị trí phiếu (int), -1 nếu không tìm thấy.
int timPhieuMuonTheoMa(char timPhieuMuon[]){
    int vitriPhieuMuon = -1;
    for(int i=0; i<tongPM; i++){
        if(strcmp(dsPM[i].maPM,timPhieuMuon) == 0){
            return i;
        }
    }
    return -1;
}

// ------------------------------
// inThongTinPhieuMuonKhiTimThayMa()
//  Chức năng: In thông tin chi tiết khi tìm thấy phiếu mượn.
//  Tham số: timPhieuMuon - mã phiếu cần tìm.
//  Return: void
void inThongTinPhieuMuonKhiTimThayMa(char timPhieuMuon[]){
    int vitriPhieuMuon = timDocGiaTheoCMND(timPhieuMuon);
    if(vitriPhieuMuon >= 0){
        printf("\n>> Tim Thay Phieu Muon <<\n");
        printf("------------------------------------------\n");
        inThongTinPhieuMuonv1(vitriPhieuMuon);
        printf("------------------------------------------\n");
    }
    if(vitriPhieuMuon < 0) 
        printf("\n>> Khong tim thay Phieu Muon <<\n");
}


// ===================== [PHIEU TRA SACH] =====================

// ------------------------------
// inThongTinPhieuTra()
//  Chức năng: In thông tin 1 phiếu trả.
//  Tham số: i - vị trí phiếu trả trong danh sách.
//  Return: void
void inThongTinPhieuTra(int i){
    printf("%5s | %5s | %5s | %3d | %12s\n",
    dsPT[i].maPT, dsPT[i].maDG, dsPT[i].isbn, dsPT[i].soLuong, dsPT[i].ngayTra);
}

// ------------------------------
// inToanBoThongTinPhieuTra()
//  Chức năng: In toàn bộ danh sách phiếu trả.
//  Tham số: null
//  Return: void
void inToanBoThongTinPhieuTra(){
    printf("\n----------------------------------\n");
    printf("\n====== DANH SACH [PHIEU TRA] ======\n");
    if(tongPT == 0){
        printf("\n>>> Chua co Phieu Tra <<<\n");
        return;
    }
    for(int i=0; i<tongPT; i++){
        inThongTinPhieuTra(i);
    }
    printf("\n----------------------------------\n");

}

// ------------------------------
// timPhieuMuonTheoCMND()
//  Chức năng: Tìm và in các phiếu mượn của độc giả theo CMND.
//  Tham số: timCMND - số CMND độc giả.
//  Return: void
void timPhieuMuonTheoCMND(char timCMND[]){
    // Chuyen doi tu CMND sang MaDG
    docFileDocGia();
    docFilePhieuMuon();

    char maDGCanTim[10];
    timMaDocGiaTheoCMND(timCMND, maDGCanTim);

    if (strcmp(maDGCanTim, "NULL") == 0) {
        printf("\n>>> Khong tim thay doc gia <<<\n");
        return;
    }

    // tim Phieu Muon theo MaDG
    int dem = 0;
    for(int i=0; i<tongPM; i++){
        if(strcmp(dsPM[i].maDG, maDGCanTim) == 0){
            inThongTinPhieuMuonv2(i);
            dem++;
        }
    }

    if(dem == 0)
        printf("\n>>> Doc gia chua co phieu <<<\n");
    else
        printf("\n++++ Doc Gia %s co %d phieu muon ++++\n", maDGCanTim,dem);
        
}

// ------------------------------
// themPhieuTraSach()
//  Chức năng: Lập phiếu trả sách, kiểm tra trễ hạn, mất sách, tính tiền phạt.
//  Tham số: null
//  Return: void
void themPhieuTraSach(){
    docFileDocGia();
    docFileSach();
    docFilePhieuMuon();
    docFilePhieuTra();

    char cmnd [20];
    char maPhieuMuonCanTim[5];
    int matSach;
    int hopLe = -1;

    // tim Phieu Muon theo CMND Doc Gia
    printf("\nNhap CMND cua doc gia can tra sach:");
    scanf("%s",cmnd);

    int idxDG = timDocGiaTheoCMND(cmnd);
    if (idxDG < 0){ 
        printf("Khong tim thay doc gia\n"); 
        return; 
    }

    // In danh sach phieu muon cua doc gia
    char maDGtmp[10];
    int found = 0;
    timMaDocGiaTheoCMND(cmnd, maDGtmp);

    // In danh sách phiếu mượn của độc giả
    printf("Cac phieu muon cua doc gia %s:\n", maDGtmp);
    for (int i = 0; i < tongPM; i++){
        if (strcmp(dsPM[i].maDG, maDGtmp) == 0){
            printf("- %s (ISBN=%s, SL=%d, ngayTraDuKien=%s, ngayTraThucTe=%s)\n",
                dsPM[i].maPM, dsPM[i].isbn, dsPM[i].soLuong, dsPM[i].ngayTraDuKien,
                strlen(dsPM[i].ngayTraThucTe) ? dsPM[i].ngayTraThucTe : "(chua tra)");
            found++;
        }
    }
    if (!found){ 
        printf("Khong co phieu muon nao\n"); 
        return; 
    }

    // ---- CHỌN PHIẾU MƯỢN ----
    char maPMch[20];
    printf("Nhap ma phieu muon can tra: ");
    scanf("%s", maPMch);

    int idxPM = timPhieuMuonTheoMa(maPMch);
    if (idxPM < 0){ 
        printf("Khong tim thay phieu muon\n"); 
        return; 
    }

    // ---- NHẬP SỐ LƯỢNG TRẢ ----
    int sltra = 0;
    while (1){
        printf("Nhap so luong tra (max %d): ", dsPM[idxPM].soLuong);
        scanf("%d", &sltra);
        if (sltra <= 0 || sltra > dsPM[idxPM].soLuong) { 
            printf("So luong khong hop le\n"); 
            continue; 
        }
        break;
    }


    // Tim vi tri cua Phieu muon theo Ma Phieu Muon
    int vitriPhieuMuon = idxPM;
    if(vitriPhieuMuon == -1){
        printf("\n>>> Khong tim thay Phieu muon <<<\n");
        return;
    }

    // themNgayTraThucTeTuDong(vitriPhieuMuon);
    themNgayTraThucTeThuCong(vitriPhieuMuon);


    // ---- TÍNH TIỀN PHẠT ----
    // Gia tien 1 quyen Sach
    int giaTien = timGiaSachSachTheoISBN(dsPM[vitriPhieuMuon].isbn);
    int phat = 0;
    int tre = tinhSoNgayTre(dsPM[idxPM].ngayTraDuKien, dsPM[idxPM].ngayTraThucTe);

    do{
        printf("Sach co bi mat khong? (1:Co / 0:Khong): ");
        scanf("%d",&matSach);
        if(matSach == 1){
            phat = giaTien * 2.0 * sltra;
            hopLe = 1;
        } 
        else if (matSach == 0)
        {
            phat = giaTien * tre * sltra;
            hopLe = 1;
        }
        else {
            printf("\n>>> LOI: Khong hop le. Vui long thu lai <<<\n");
        }
    } while(hopLe < 0);
    
    // -----------------------------------------------------------------
    //  GHI PHIẾU TRẢ VÀ CẬP NHẬT HỆ THỐNG
    // -----------------------------------------------------------------
    
    // cập nhật phiếu mượn
    dsPM[idxPM].soLuong -= sltra;

    // if (dsPM[idxPM].soLuong == 0) {
    //     strcpy(dsPM[idxPM].ngayTraThucTe, dsPM[vitriPhieuMuon].ngayTraThucTe);
    // }

    ghiFilePhieuMuon();

    // --------------------------
    // TẠO PHIẾU TRẢ (quan trọng!)
    // --------------------------
    PhieuTra pt;
    sprintf(pt.maPT, "PT%04d", tongPT + 1);
    strcpy(pt.maDG, dsPM[idxPM].maDG);
    strcpy(pt.isbn, dsPM[idxPM].isbn);
    pt.soLuong = sltra;
    strcpy(pt.ngayTra, dsPM[idxPM].ngayTraThucTe);
    pt.matSach = matSach;

    dsPT[tongPT++] = pt;
    ghiFilePhieuTra();

    printf("\nNgay du kien tra Sach: %s | Ngay Tra Sach thuc te: %s\n", dsPM[vitriPhieuMuon].ngayTraDuKien, dsPM[vitriPhieuMuon].ngayTraThucTe);
    printf("Phat: %d | Tre: %d ngay\n",phat,tre);
    printf("\n\t>>> Tien phat phai dong: %d VND <<<\n",phat);

}


// ===================== [XỬ LÝ NGÀY THÁNG & THỐNG KÊ] =====================

// ------------------------------
// tachNgay()
//  Chức năng: Tách ngày/tháng/năm từ chuỗi "dd/mm/yyyy".
//  Tham số: s - chuỗi ngày, d/m/y - tham chiếu lưu kết quả.
//  Return: void
void tachNgay(char s[], int &d, int &m, int &y){
    sscanf(s, "%d/%d/%d", &d, &m, &y);
}

// ------------------------------
// tinhKhoangNgayDuKienVaThucTe()
//  Chức năng: Tính số ngày chênh lệch giữa 2 mốc thời gian (d1/m1/y1 → d2/m2/y2).
//  Tham số: d1, m1, y1, d2, m2, y2.
//  Return: số ngày chênh lệch (int)
int tinhKhoangNgayDuKienVaThucTe(int d1,int m1,int y1,int d2,int m2,int y2){
    int ngay = 0;
    while(y1 < y2 || m1 < m2 || d1 < d2){
        d1++;
        ngay++;
        if(d1 > timSoNgayTrongThang(m1,y1)){
            d1 = 1; 
            m1++;
            if(m1 > 12){ 
                m1 = 1; 
                y1++; 
            }
        }
        if(y1 == y2 && m1 == m2 && d1 == d2) break;
    }
    return ngay;
}

// ------------------------------
// tinhSoNgayTre()
//  Chức năng: Tính số ngày trả trễ giữa ngày dự kiến và ngày thực tế.
//  Tham số: duKien - ngày dự kiến, thucTe - ngày thực tế.
//  Return: số ngày trễ (int)
int tinhSoNgayTre(char duKien[], char thucTe[]){
    int d1,m1,y1,d2,m2,y2;
    tachNgay(duKien, d1,m1,y1);
    tachNgay(thucTe, d2,m2,y2);

    if(y2 < y1 || (y2 == y1&& m2<m1) || (y2 == y1 && m2 == m1 && d2 <= d1))
        return 0; 
    return tinhKhoangNgayDuKienVaThucTe(d1,m1,y1,d2,m2,y2);
}

// ------------------------------
// thongKeDanhSachDocGiaTreHan()
//  Chức năng: Thống kê danh sách độc giả bị trễ hạn (chưa trả & quá ngày).
//  Tham số: null
//  Return: void
void thongKeDanhSachDocGiaTreHan(){
    int d1,m1,y1,d2,m2,y2;
    bool hopLe = false;
    char cmndTim[MAX];
    int vitriDocGia;
    int dem=0;
    printf("\n--------- THONG KE SO LUONG SACH DANG DUOC MUON ---------\n");
     do{
        printf("Them ngay hien tai (dd/mm/yyyy): ");
        scanf("%d/%d/%d",&d1,&m1,&y1);
        hopLe = kiemTraNgayHopLe(d1,m1,y1);
        if(!hopLe) 
            printf("\n>> Ngay ko hop le. Vui long nhap lai <<\n");
    } while(!hopLe);

    // Check co so luong doc gia nop tre hay ko
    // Neu ngay tra sach thuc te = NULL va ngay tre >= 1 
    for(int i=0; i < tongPM; i++){
        tachNgay(dsPM[i].ngayTraDuKien,d2,m2,y2);
        int tre = tinhKhoangNgayDuKienVaThucTe(d1,m1,y1,d2,m2,y2);
        if(tre >= 1 && (strcmp(dsPM[i].ngayTraThucTe, "NULL") == 0 || strcmp(dsPM[i].ngayTraThucTe, "") == 0)){
            dem++;
        }
    }
    // In du lieu neu ngay tra sach thuc te = NULL va ngay tre >= 1 
    if(dem>0){
        printf("Co %d dang bi tre han",dem);
        for(int i=0; i < tongPM; i++){
            tachNgay(dsPM[i].ngayTraDuKien,d2,m2,y2);
            int tre = tinhKhoangNgayDuKienVaThucTe(d1,m1,y1,d2,m2,y2);
            if(tre >= 1 && (strcmp(dsPM[i].ngayTraThucTe, "NULL") == 0 || strcmp(dsPM[i].ngayTraThucTe, "") == 0)){
                timCMNDDocGiaTheoMaDG(dsPM[i].maDG,cmndTim);
                inThongTinDocGiaSauKhiTimTheoCMNDv2(cmndTim);
                inThongTinSachSauKhiTimThayISBNv2(dsPM[i].isbn);
                printf("\n=====================================\n");
            }
        }
    } else {
        printf("\n Khong tim thay Doc gia tre han \n");
    }

}