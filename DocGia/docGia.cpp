#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>


#include "docGia.h"
// Khai báo biến toàn cục là MAX với kí tự tối đa là 200 đơn vị
#define MAX 200

// ------------------ Biến toàn cục ------------------

DocGia dsDG[MAX];
int tongSoDG = 0;

// -----------------------
// docFileDocGia()
//  Chức năng: Doc thông tin tep docGia.txt
//  Tham số: null
//  Return: void
void docFileDocGia() {
    FILE* fp = fopen("Data/docGia.txt", "r");
    if (!fp) {
        printf("Chua co file docgia.txt. Vui long tao file moi...\n");
        return;
    }

    tongSoDG = 0;
    char line[256];

    // fgets(line, sizeof(line), fp);

    while (fgets(line, sizeof(line), fp) != NULL && tongSoDG < MAX) {

        if (strlen(line) <= 2) continue; // skip dòng trống

        DocGia dg;
        char* token;

        token = strtok(line, "|");
        if (!token) continue;
        strcpy(dg.maDG, token);

        token = strtok(NULL, "|");
        strcpy(dg.tenDG, token);

        token = strtok(NULL, "|");
        strcpy(dg.cmnd, token);

        token = strtok(NULL, "|");
        dg.gioiTinh = atoi(token);

        token = strtok(NULL, "|");
        strcpy(dg.email, token);

        token = strtok(NULL, "|");
        strcpy(dg.diachi, token);

        token = strtok(NULL, "|");
        strcpy(dg.ngayLapThe, token);

        token = strtok(NULL, "|");
        strcpy(dg.ngayHetHanThe, token);

        dsDG[tongSoDG++] = dg;
    }

    fclose(fp);
}


// -----------------------
// ghiFileDocGia()
//  Chức năng: Lưu thông tin vào tệp docGia.txt
//  Tham số: null
//  Return: void
void ghiFileDocGia() {
    FILE* fp = fopen("Data/docGia.txt", "wt");
    if (!fp) {
        printf("Khong the ghi file docgia.txt!\n");
        return;
    }

    fprintf(fp, "%d\n", tongSoDG);

    for (int i = 0; i < tongSoDG; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s|%s|%s|%s\n",
            dsDG[i].maDG,
            dsDG[i].tenDG,
            dsDG[i].cmnd,
            dsDG[i].gioiTinh,
            dsDG[i].email,
            dsDG[i].diachi,
            dsDG[i].ngayLapThe,
            dsDG[i].ngayHetHanThe
        );
    }

    fclose(fp);
}

// -----------------------
// themThongTinDocGia()
//  Chức năng: Thêm thông tin độc giả mới vào hệ thống.
//  Tham số: null
//  Return: void
void themThongTinDocGia() {
    if (tongSoDG >= MAX) {
        printf("Thu vien da day!\n");
        return;
    }

    DocGia dg;

    getchar();
    printf("Nhap ho ten: ");
    fgets(dg.tenDG, 40, stdin);
    dg.tenDG[strcspn(dg.tenDG, "\n")] = '\0';

    // CMND
    kiemTraCMNDDocGia(dg.cmnd);

    // Giới tính
    do {
        printf("Gioi tinh (0. Nam, 1. Nu, 2. Khac): ");
        scanf("%d", &dg.gioiTinh);
    } while (dg.gioiTinh < 0 || dg.gioiTinh > 2);

    getchar();
    // Email
    kiemTraEmail(dg.email);

    // Địa chỉ
    getchar();
    printf("Nhap dia chi: ");
    fgets(dg.diachi, 100, stdin);
    dg.diachi[strcspn(dg.diachi, "\n")] = '\0';

    // Ngày lập và ngày hết hạn
    kiemTraNgayLapThe(&dg);

    // Mã DG
    sprintf(dg.maDG, "DG%03d", tongSoDG + 1);

    // Lưu vào mảng struct
    dsDG[tongSoDG++] = dg;

    printf("\n>> Them thanh cong <<<\n");
    ghiFileDocGia();
}

// -----------------------
// inThongTinToanBoDocGia()
//  Chức năng: In danh sách toàn bộ độc giả trong thư viện.
//  Tham số: null
//  Return: void
void inThongTinToanBoDocGia(){
    docFileDocGia();
    printf("\n----------------------------------\n");
    printf("\n====== DANH SACH [DOC GIA] ======\n");
    if(tongSoDG == 0){
        printf("Chua co doc gia");
        return;
    }
    printf("Ma DG |    ho va ten    |    cmnd    |         email        | gender |     dia chi       |  ngay lap  | ngay het han" );
    for(int i=0; i < tongSoDG; i++){
        inThongTinDocGiav3(i);
    }
    printf("\n----------------------------------\n");
}


// -----------------------
// inThongTinDocGiav1
//  Chức năng: In thông tin chi tiết của một độc giả theo hàng dọc.
//  Tham số: i - vị trí độc giả trong danh sách
//  Return: void


void inThongTinDocGiav1(int i){
    docFileDocGia();
    printf("\tMa DG:         | %s\n", dsDG[i].maDG);
    printf("\tTen DG:        | %s\n", dsDG[i].tenDG);
    printf("\tCMND:          | %s\n", dsDG[i].cmnd);

    int gender = dsDG[i].gioiTinh;
    if(gender == 0) printf("| Nam ");
    else if(gender == 1) printf("| Nu ");
    else if(gender == 2) printf("| Khac "); 

    printf("\tEmail:         | %s\n", dsDG[i].email);
    printf("\tDia chi:       | %s\n", dsDG[i].diachi);
    printf("\tNgay Lap The:  | %s\n", dsDG[i].ngayLapThe);
    printf("\tNgay Het Han:  | %s\n", dsDG[i].ngayHetHanThe);  
}

// -----------------------
// inThongTinDocGiav2() 
//  Chức năng: In thông tin tóm tắt của một độc giả theo hàng ngang.
//  Tham số: i - vị trí độc giả trong danh sách
//  Return: void
void inThongTinDocGiav2(int i){
    docFileDocGia();

    printf("%05s | %20s | %12s | %20s \n", dsDG[i].maDG, dsDG[i].tenDG, dsDG[i].cmnd, dsDG[i].email);    
}

// -----------------------
// inThongTinDocGiav3() 
//  Chức năng: In thông tin đầy đủ của một độc giả theo hàng ngang.
//  Tham số: i - vị trí độc giả trong danh sách
//  Return: void
void inThongTinDocGiav3(int i) {
    docFileDocGia();
    printf("\n%s | %15s | %10s | %20s ",
        dsDG[i].maDG, dsDG[i].tenDG, dsDG[i].cmnd, dsDG[i].email);

    if (dsDG[i].gioiTinh == 0) printf("| Nam ");
    else if (dsDG[i].gioiTinh == 1) printf("| Nu ");
    else printf("| Khac ");

    printf("| %20s | %10s | %10s",
        dsDG[i].diachi,
        dsDG[i].ngayLapThe,
        dsDG[i].ngayHetHanThe);
}


// -----------------------
// inTongSoLuongDocGia() 
//  Chức năng: In số lượng đọc giả đang có trong Thư viện.
//  Tham số: null
//  Return: void
void inTongSoLuongDocGia(){
    docFileDocGia();
    printf("\n--------- THONG KE SO LUONG DOC GIA ---------\n");
    if(tongSoDG < 1){
        printf("\n>>> Khong tim thay doc gia <<<\n");
        return;
    }
    printf("Tong so Doc Gia hien dang co la: %d\n", tongSoDG);
}

// -----------------------
// inTongSoLuongDocGiaTheoGioiTinh() 
//  Chức năng: In số lượng đọc giả theo giới tính đang có trong Thư viện.
//  Tham số: null
//  Return: void
void inTongSoLuongDocGiaTheoGioiTinh(){
    printf("\n--------- THONG KE SO LUONG DOC GIA ---------\n");
    if(tongSoDG < 1){
        printf("\n>>> Khong tim thay doc gia <<<\n");
        return;
    }
    int tongNam = 0;
    int tongNu = 0;
    int tongKhac = 0;
    for(int i = 0; i < tongSoDG; i++){
        int gender = dsDG[i].gioiTinh;
        if(gender == 0) tongNu++;
        if(gender == 1) tongNam++;
        if(gender == 2) tongKhac++;
    }

    printf("Tong so Doc Gia hien dang co la: %d\n", tongSoDG);
    printf("\n------------------------------\n");
    printf("Trong do co\n");
    printf("- NAM: %d\n", tongNam);
    printf("- NU: %d\n", tongNu);
    printf("- KHAC: %d\n", tongKhac);
    printf("------------------------------\n");
}

// -----------------------
// timDocGiaTheoCMND()
//  Chức năng: Tìm độc giả theo CMND.
//  Tham số: timCMND - số CMND cần tìm
//  Return: vị trí độc giả (int) hoặc -1 nếu không tìm thấy
int timDocGiaTheoCMND(char cmnd[]) {
    for (int i = 0; i < tongSoDG; i++) {
        if (strcmp(dsDG[i].cmnd, cmnd) == 0)
            return i;
    }
    return -1;
}

// -----------------------
// timDocGiaTheoTen()
//  Chức năng: In thông tin độc giả cần tìm theo tên đọc giả.
//  Tham số: timTenDG - tên đọc giả (có thể dùng ký tự) cần tìm
//  Return: void
void timDocGiaTheoTen(char tenDG[]){
    for(int i=0; i < tongSoDG; i++){
        if(strstr(dsDG[i].tenDG,tenDG) != NULL){
            inThongTinDocGiav3(i);
        }
    }
}

// -----------------------
// timMaDocGiaTheoCMND()
//  Chức năng: Tìm mã đọc giả theo CMND cần tìm.
//  Tham số: 
//      timCMND - số CMND cần tìm
//      ketqua  - kết quả trả về khi tìm thấy đọc giả theo cmnd
//  Return: maDG
void timMaDocGiaTheoCMND(char cmnd[], char ketqua[]){
    int vitri = timDocGiaTheoCMND(cmnd);
    if(vitri != -1){
        strcpy(ketqua,dsDG[vitri].maDG);
    } else{
        strcpy(ketqua,"NULL");
    }
}

// -----------------------
// timDocGiaTheoMaDG()
//  Chức năng: Tìm đọc giả theo mã đọc giả.
//  Tham số: maDGtim - mã đọc giả cần tìm
//  Return: vị trí đọc giả
int timDocGiaTheoMaDG(char maDGtim[]){
    int vitriDocGia = -1;
    for(int i=0; i<tongSoDG; i++){
        if(strstr(dsDG[i].maDG, maDGtim) != NULL){
            vitriDocGia = i;
        }
    }
    return vitriDocGia;
}

// -----------------------
// timCMNDDocGiaTheoMaDG()
//  Chức năng: Tìm CMND của đọc giả theo mã đọc giả.
//  Tham số: 
//      maDGtim - mã đọc giả cần tìm
//      ketqua  - kết quả trả về khi chạy xong hàm là cmnd của đọc giả
//  Return: cmnd đọc giả
void timCMNDDocGiaTheoMaDG(char maDGtim[], char ketqua[]){
    int vitriDocGia = -1;
    for(int i=0; i < tongSoDG; i++){
        if(strcmp(dsDG[i].maDG, maDGtim) == 0){
            vitriDocGia = i;
            break;
        }
    }

    if(vitriDocGia != -1){
        strcpy(ketqua, dsDG[vitriDocGia].cmnd);
    } else {
        strcpy(ketqua, "NULL");
    }
}


// -----------------------
// inThongTinDocGiaSauKhiTimTheoCMND()
//  Chức năng: In ra thông tin của Đọc giả sau khi tìm thấy CMND cần tìm chi tiết theo hàng dọc.
//  Tham số: timCMND - cmnd cần tìm
//  Return: void
void inThongTinDocGiaSauKhiTimTheoCMND(char timCMND[]){
    int vitriDocGia = timDocGiaTheoCMND(timCMND);
    if(vitriDocGia >= 0){
        printf("\n>> Tim Thay Doc Gia <<\n");
        printf("------------------------------------------\n");
        inThongTinDocGiav1(vitriDocGia);
        printf("------------------------------------------\n");
    }
    if(vitriDocGia < 0) 
        printf("\n>> Khong tim thay doc gia <<\n");
}

// -----------------------
// inThongTinDocGiaSauKhiTimTheoCMNDv2()
//  Chức năng: In ra thông tin của Đọc giả sau khi tìm thấy CMND cần tìm chi tiết theo hàng ngang
//  Tham số: timCMND - cmnd cần tìm
//  Return: void
void inThongTinDocGiaSauKhiTimTheoCMNDv2(char timCMND[]){
    int vitriDocGia = timDocGiaTheoCMND(timCMND);
    if(vitriDocGia >= 0){
        printf("\n>> Tim Thay Doc Gia <<\n");
        inThongTinDocGiav2(vitriDocGia);
    }
    if(vitriDocGia < 0) 
        printf("\n>> Khong tim thay doc gia <<\n");
}

// -----------------------
// inThongTinDocGiaSauKhiTimTheoMaDG()
//  Chức năng: In ra thông tin của Đọc giả sau khi tìm thấy mã đọc giả cần tìm chi tiết theo hàng ngang
//  Tham số: maDGtim - cmnd cần tìm
//  Return: void
void inThongTinDocGiaSauKhiTimTheoMaDG(char maDGtim[]){
    int vitriDocGia = timDocGiaTheoMaDG(maDGtim);
    if(vitriDocGia >= 0){
        printf("\n>> Tim Thay Doc Gia <<\n");
        printf("------------------------------------------\n");
        inThongTinDocGiav2(vitriDocGia);
        printf("------------------------------------------\n");
    }
    if(vitriDocGia < 0) 
        printf("\n>> Khong tim thay doc gia <<\n");
}

// --------------------------
// suaThongTinDocGia()
//  Chức năng: Chỉnh sửa thông tin độc giả theo CMND.
//  Tham số: timCMND - chuỗi CMND cần sửa
//  Return: void
void suaThongTinDocGia(char timCMND[]) {
    int vitriDG = timDocGiaTheoCMND(timCMND);
    if (vitriDG == -1) {
        printf(">>> Khong tim thay doc gia <<<\n");
        return;
    }

    printf("\n>> Bat dau sua thong tin Doc Gia <<\n");

    int choice = -1;

    do {
        printf("---------------------------------------");
        printf("\n+++ CHINH SUA CAC THONG TIN SAU +++\n");
        printf("\t1. Ten DG\n");
        printf("\t2. CMND\n");
        printf("\t3. Gioi Tinh\n");
        printf("\t4. Email\n");
        printf("\t5. Dia chi\n");
        printf("\t6. Ngay Lap The\n");
        printf("\t7. Ngay Het Han The\n");
        printf("\t0. Thoat\n");
        printf("---------------------------------------\n");
        printf("Lua chon chinh sua: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {

        // =============================
        case 1: { // Tên
            char tenMoi[40];
            printf("Ten cu: %s\n", dsDG[vitriDG].tenDG);
            printf("Nhap ten moi: ");
            fgets(tenMoi, sizeof(tenMoi), stdin);
            tenMoi[strcspn(tenMoi, "\n")] = '\0';

            strcpy(dsDG[vitriDG].tenDG, tenMoi);
            printf(">> Da cap nhat Ten!\n");
            break;
        }

        // =============================
        case 2: { // CMND
            printf("CMND cu: %s\n", dsDG[vitriDG].cmnd);
            char cmndMoi[12];
            kiemTraCMNDDocGia(cmndMoi);
            strcpy(dsDG[vitriDG].cmnd, cmndMoi);
            printf(">> Da cap nhat CMND!\n");
            break;
        }

        // =============================
        case 3: { // Giới tính
            printf("Gioi tinh cu: ");
            if (dsDG[vitriDG].gioiTinh == 0) printf("Nam\n");
            else if (dsDG[vitriDG].gioiTinh == 1) printf("Nu\n");
            else printf("Khac\n");

            int gt;
            do {
                printf("Nhap gioi tinh moi (0:Nam, 1:Nu, 2:Khac): ");
                scanf("%d", &gt);
                getchar();
            } while (gt < 0 || gt > 2);

            dsDG[vitriDG].gioiTinh = gt;
            printf(">> Da cap nhat Gioi tinh!\n");
            break;
        }

        // =============================
        case 4: { // Email
            printf("Email cu: %s\n", dsDG[vitriDG].email);
            char mailMoi[40];
            kiemTraEmail(mailMoi);
            strcpy(dsDG[vitriDG].email, mailMoi);
            printf(">> Da cap nhat Email!\n");
            break;
        }

        // =============================
        case 5: { // Địa chỉ
            printf("Dia chi cu: %s\n", dsDG[vitriDG].diachi);
            printf("Nhap dia chi moi: ");
            fgets(dsDG[vitriDG].diachi, sizeof(dsDG[vitriDG].diachi), stdin);
            dsDG[vitriDG].diachi[strcspn(dsDG[vitriDG].diachi, "\n")] = '\0';
            printf(">> Da cap nhat Dia chi!\n");
            break;
        }

        // =============================
        case 6: { // Ngày lập thẻ
            kiemTraNgayLapThe(&dsDG[vitriDG]); 
            break;
        }

        // =============================
        case 7: { // Ngày hết hạn thẻ
            int d,m,y;
            printf("Ngay het han cu: %s\n", dsDG[vitriDG].ngayHetHanThe);
            printf("Nhap Ngay Het Han moi (dd/mm/yyyy): ");
            scanf("%d/%d/%d", &d, &m, &y);

            if (kiemTraNgayHopLe(d, m, y)) {
                sprintf(dsDG[vitriDG].ngayHetHanThe, "%02d/%02d/%04d", d,m,y);
                printf(">> Da cap nhat Ngay Het Han The!\n");
            } else {
                printf(">>> Ngay khong hop le!\n");
            }
            break;
        }

        // =============================
        case 0:
            printf("\n>> Thoat Chinh Sua <<\n");
            break;

        default:
            printf("Lua chon khong hop le!\n");
        }

    } while (choice != 0);

    ghiFileDocGia();   // lưu sau khi sửa
}


// --------------------------
// xoaDGTheoCMND()
//  Chức năng: Xóa độc giả khỏi danh sách theo CMND.
//  Tham số: timCMND - số CMND cần xóa
//  Return: void
void xoaDGTheoCMND(char cmnd[]) {
    int vt = timDocGiaTheoCMND(cmnd);
    if (vt < 0) {
        printf("\n>>> Khong tim thay doc gia <<<\n");
        return;
    }

    printf("\n >>>> Ban co muon xoa DocGia  [%s - %s] khong <<<<\n", 
    dsDG[vt].maDG, dsDG[vt].tenDG);

    char xacNhan;
    getchar();
    printf("Xac nhan (y/n): ");
    scanf("%c",&xacNhan);

    if(xacNhan == 'y' || xacNhan == 'Y'){
        for (int i = vt; i < tongSoDG - 1; i++) {
        dsDG[i] = dsDG[i + 1];
        }
        tongSoDG--;

        printf("\n>>> Xoa thanh cong <<<\n");
        ghiFileDocGia();
    } else if(xacNhan == 'n' || xacNhan == 'N'){
        printf("\n >>> Huy xoa Doc Gia <<<\n");
    }
    else{
        printf("\n >>> Sai cu phap <<<\n");
    }
}

// --------------------------
// kiemTraCMNDDocGia()
//  Chức năng: Kiểm tra trùng CMND khi thêm mới độc giả.
//  Tham số: null
//  Return: void
void kiemTraCMNDDocGia(char out[]) {
    bool hopLe = false;
    do {
        hopLe = true;
        printf("Them CMND: ");
        scanf("%s", out);

        for (int i = 0; i < tongSoDG; i++) {
            if (strcmp(dsDG[i].cmnd, out) == 0) {
                printf(">> CMND da ton tai <<\n");
                hopLe = false;
                break;
            }
        }
    } while (!hopLe);
}
// --------------------------
// kiemTraEmail()
//  Chức năng: Kiểm tra trùng Email khi thêm mới độc giả.
//  Tham số: null
//  Return: void
void kiemTraEmail(char out[]){
    bool hopLe = false;
    
    DocGia dg;

    do{
        hopLe = true;
        printf("Them Email: ");
        scanf("%s",out);

        for(int i=0; i < tongSoDG; i++){
            if(strcmp(dsDG[i].email, out) == 0){
                printf("\n>> Email da ton tai <<\n");
                hopLe = false;
            }
        }
    } while(!hopLe);

}

// --------------------------
// timSoNgayTrongThang()
//  Chức năng: Tìm tháng 2 của năm đó có phải là nhuận không.
//  Tham số:  y - năm
//  Return: số ngày trong tháng 2 nhuận thì 29, không nhuận là 28
int timNamNhuan(int y){
    if((y % 400 == 0) || (y % 4 == 0 && y % 100 != 0)){
        return 29;
    } else {
        return 28;
    }
}

// --------------------------
// timSoNgayTrongThang()
//  Chức năng: Tìm số ngày trong 1 tháng.
//  Tham số:  m - tháng, y - năm
//  Return: số ngày trong tháng đã cho
int timSoNgayTrongThang(int m, int y){
    if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12){
        return 31;
    } 
    if (m == 4 || m == 6 || m == 9 || m == 11){
        return 30;
    } else {
        return timNamNhuan(y);
    }
}

// --------------------------
// kiemTraNgayHopLe()
//  Chức năng: Kiểm tra xem ngày, tháng, năm có hợp lệ không.
//  Tham số: d - ngày, m - tháng, y - năm
//  Return: true nếu hợp lệ, false nếu không
bool kiemTraNgayHopLe(int d, int m, int y){
    if(d <=0 || m <=0 || m > 12 || y <= 2003)
        return false;
    else if(d > timSoNgayTrongThang(m,y))
        return  false;
    else return true;
}

// --------------------------
// kiemTraNgayHopLe()
//  Chức năng: kiểm tra ngày có hợp lệ hay không theo định dạng là (dd/mm/yyyy)
//  Tham số: null
//  Return: void
void kiemTraNgayLapThe(DocGia* dg){
    int d, m, y;
    bool hopLe = false;

    do {
        printf("Them Ngay Lap The (dd/mm/yyyy): ");
        scanf("%d/%d/%d", &d, &m, &y);

        hopLe = kiemTraNgayHopLe(d, m, y);

        if (!hopLe)
            printf("\n>> Ngay ko hop le. Vui long nhap lai <<\n");

    } while (!hopLe);

    sprintf(dg->ngayLapThe, "%02d/%02d/%04d", d, m, y);

    themNgayHetHanThe(d, m, y, dg);
}

// --------------------------
// kiemTraNgayHopLe()
//  Chức năng: Tự động thêm ngày hết hạn thẻ. 48 tháng sau khi lập thẻ
//  Tham số: d - ngày, m - tháng, y - năm
//  Return: void
void themNgayHetHanThe(int d, int m, int y, DocGia* dg){
    m += 48;
    y += (m - 1) / 12;
    m = ((m - 1) % 12) + 1;

    int dayMax = timSoNgayTrongThang(m, y);
    if (d > dayMax) d = dayMax;

    sprintf(dg->ngayHetHanThe, "%02d/%02d/%04d", d, m, y);
}