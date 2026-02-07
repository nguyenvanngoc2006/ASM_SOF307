#include <stdio.h>
#include <conio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define sl 100 
#define FILENAME "DulieuNhanVien.bin" 

// --- DINH NGHIA MAU SAC ---
#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// --- CAU TRUC DU LIEU ---
struct Date {
    int ngay;
    int thang;
    int nam;
};
typedef struct Date date;

typedef enum { TRUONG_PHONG = 1, NHAN_VIEN = 2 } ChucVu;

struct NhanVien {
    int msnv;
    char ho[20];
    char ten[20];
    char gioiTinh[10];
    date namsinh;
    char noisinh[100];
    char diachi[200];
    
    ChucVu chucVu;
    float luongCoBan;
    float phanTram;  
    float doanhSo;   
    float thuongHH;  
    float tongLuong;
    
    date ngayvao;
};
typedef struct NhanVien nhanvien;

struct DanhSach {
    nhanvien a[sl];
    int n;
};
typedef struct DanhSach danhsach;

// --- NGUYEN MAU HAM ---
void xuatTieuDe();
void xuat1nv(nhanvien nv);
void dinhDangTien(char *dest, char *src);
void ghiFile(danhsach ds);
void tinhTongLuong(nhanvien *nv);
void timTheoLuong(danhsach ds);
void taoDuLieuMacDinh(danhsach *ds);

// --- HAM TIEN ICH ---
void xoaBoDem() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void xoaXuongDong(char* s) {
    size_t len = strlen(s);
    if (len > 0 && s[len-1] == '\n') s[len-1] = '\0';
}

float nhapSoDuong(char* thongBao) {
    float n;
    do {
        printf("%s: ", thongBao);
        if (scanf("%f", &n) != 1) {
            printf(ANSI_COLOR_RED "\t(!) Loi: Vui long nhap so!\n" ANSI_COLOR_RESET);
            xoaBoDem();
        } else if (n < 0) {
            printf(ANSI_COLOR_RED "\t(!) Loi: Gia tri khong duoc nho hon 0!\n" ANSI_COLOR_RESET);
        } else {
            xoaBoDem();
            return n;
        }
    } while (1);
}

int nhapSoNguyen(char* thongBao) {
    int n;
    char check;
    do {
        printf("%s", thongBao);
        if (scanf("%d%c", &n, &check) != 2 || check != '\n') {
            printf(ANSI_COLOR_RED "\t(!) Loi: Vui long nhap so nguyen!\n" ANSI_COLOR_RESET);
            xoaBoDem(); 
        } else if (n < 0) {
            printf(ANSI_COLOR_RED "\t(!) Loi: Gia tri khong duoc am!\n" ANSI_COLOR_RESET);
        } else return n;
    } while (1);
}

void dinhDangTien(char *dest, char *src) {
    int len = strlen(src);
    int dotCount = (len - 1) / 3;
    int j = len + dotCount;
    dest[j--] = '\0';
    int k = 0;
    for (int i = len - 1; i >= 0; i--) {
        dest[j--] = src[i];
        k++;
        if (k == 3 && i > 0) {
            dest[j--] = '.';
            k = 0;
        }
    }
}

void tinhTongLuong(nhanvien *nv) {
    if (nv->chucVu == TRUONG_PHONG) {
        nv->doanhSo = 0;
        nv->thuongHH = nv->luongCoBan * (nv->phanTram / 100);
    } else {
        nv->thuongHH = nv->doanhSo * (nv->phanTram / 100);
    }
    nv->tongLuong = nv->luongCoBan + nv->thuongHH;
}

int taoMaTuDong(danhsach ds) {
    int maxId = 0;
    for (int i = 0; i < ds.n; i++) 
        if (ds.a[i].msnv > maxId) maxId = ds.a[i].msnv;
    return (maxId == 0) ? 101 : maxId + 1;
}

void nhapNgayThangAuto(date *d) {
    char buf[11] = ""; 
    int i = 0; char ch;
    while (1) {
        printf(" (dd/mm/yyyy): ");
        i = 0; buf[0] = '\0';
        while (1) {
            ch = getch();
            if (ch == 13 && i == 10) break;
            else if (ch == 8 && i > 0) { 
                printf("\b \b"); i--; 
                if (i == 2 || i == 5) { printf("\b \b"); i--; }
                buf[i] = '\0';
            }
            else if (isdigit(ch) && i < 10) { 
                printf("%c", ch); buf[i++] = ch;
                if (i == 2 || i == 5) { printf("/"); buf[i++] = '/'; }
            }
        }
        if (sscanf(buf, "%d/%d/%d", &d->ngay, &d->thang, &d->nam) == 3) {
            if (d->ngay > 0 && d->ngay <= 31 && d->thang > 0 && d->thang <= 12) {
                printf("\n"); 
                break;
            }
        }
        printf(ANSI_COLOR_RED "\n\t(!) Ngay khong hop le. Nhap lai!\n" ANSI_COLOR_RESET "Nhap ");
    }
}

// --- XU LY FILE ---
void ghiFile(danhsach ds) {
    FILE *f = fopen(FILENAME, "wb");
    if (f == NULL) {
        printf(ANSI_COLOR_RED "Khong the mo file de ghi!\n" ANSI_COLOR_RESET);
        return;
    }
    fwrite(&ds.n, sizeof(int), 1, f);
    fwrite(ds.a, sizeof(nhanvien), ds.n, f);
    fclose(f);
}

void docFile(danhsach *ds) {
    FILE *f = fopen(FILENAME, "rb");
    if (f == NULL) { 
        ds->n = 0; 
        return; 
    }
    fread(&ds->n, sizeof(int), 1, f);
    fread(ds->a, sizeof(nhanvien), ds->n, f);
    fclose(f);
}

// --- TAO DU LIEU MAC DINH (MOI HOAN TOAN) ---
void taoDuLieuMacDinh(danhsach *ds) {
    ds->n = 0;

    // 1 - Truong phong
    ds->a[0].msnv = 101;
    strcpy(ds->a[0].ho, "Trinh"); strcpy(ds->a[0].ten, "Van Quyet");
    strcpy(ds->a[0].gioiTinh, "Nam");
    ds->a[0].namsinh = (date){10, 2, 1980};
    strcpy(ds->a[0].noisinh, "Vinh Phuc");
    strcpy(ds->a[0].diachi, "Cau Giay, Ha Noi");
    ds->a[0].chucVu = TRUONG_PHONG;
    ds->a[0].luongCoBan = 35000000;
    ds->a[0].phanTram = 30.0f;
    ds->a[0].doanhSo = 0;
    tinhTongLuong(&ds->a[0]);
    ds->a[0].ngayvao = (date){01, 01, 2010};

    // 2 - Nhan vien
    ds->a[1].msnv = 102;
    strcpy(ds->a[1].ho, "La"); strcpy(ds->a[1].ten, "Thanh Huyen");
    strcpy(ds->a[1].gioiTinh, "Nu");
    ds->a[1].namsinh = (date){15, 5, 1995};
    strcpy(ds->a[1].noisinh, "Lang Son");
    strcpy(ds->a[1].diachi, "Quan 1, TP. HCM");
    ds->a[1].chucVu = NHAN_VIEN;
    ds->a[1].luongCoBan = 10000000;
    ds->a[1].doanhSo = 500000000;
    ds->a[1].phanTram = 5.0f;
    tinhTongLuong(&ds->a[1]);
    ds->a[1].ngayvao = (date){15, 6, 2018};

    // 3 - Nhan vien
    ds->a[2].msnv = 103;
    strcpy(ds->a[2].ho, "Mac"); strcpy(ds->a[2].ten, "Van Khoa");
    strcpy(ds->a[2].gioiTinh, "Nam");
    ds->a[2].namsinh = (date){04, 11, 1992};
    strcpy(ds->a[2].noisinh, "Hai Duong");
    strcpy(ds->a[2].diachi, "Binh Thanh, TP. HCM");
    ds->a[2].chucVu = NHAN_VIEN;
    ds->a[2].luongCoBan = 9500000;
    ds->a[2].doanhSo = 650000000;
    ds->a[2].phanTram = 4.5f;
    tinhTongLuong(&ds->a[2]);
    ds->a[2].ngayvao = (date){20, 8, 2019};

    // 4 - Truong phong
    ds->a[3].msnv = 104;
    strcpy(ds->a[3].ho, "Luu"); strcpy(ds->a[3].ten, "Thi Diem");
    strcpy(ds->a[3].gioiTinh, "Nu");
    ds->a[3].namsinh = (date){28, 9, 1988};
    strcpy(ds->a[3].noisinh, "Tay Ninh");
    strcpy(ds->a[3].diachi, "Quan 3, TP. HCM");
    ds->a[3].chucVu = TRUONG_PHONG;
    ds->a[3].luongCoBan = 29000000;
    ds->a[3].phanTram = 25.0f;
    ds->a[3].doanhSo = 0;
    tinhTongLuong(&ds->a[3]);
    ds->a[3].ngayvao = (date){10, 3, 2015};

    // 5 - Nhan vien
    ds->a[4].msnv = 105; strcpy(ds->a[4].ho, "Chau"); strcpy(ds->a[4].ten, "Tinh Tri");
    strcpy(ds->a[4].gioiTinh, "Nam"); ds->a[4].namsinh = (date){22, 6, 1996};
    strcpy(ds->a[4].noisinh, "Soc Trang"); strcpy(ds->a[4].diachi, "Quan 10, TP. HCM");
    ds->a[4].chucVu = NHAN_VIEN; ds->a[4].luongCoBan = 8500000;
    ds->a[4].doanhSo = 400000000; ds->a[4].phanTram = 4.0f;
    tinhTongLuong(&ds->a[4]); ds->a[4].ngayvao = (date){05, 9, 2020};

    // 6 - Nhan vien
    ds->a[5].msnv = 106; strcpy(ds->a[5].ho, "Kha"); strcpy(ds->a[5].ten, "Thi Nhu");
    strcpy(ds->a[5].gioiTinh, "Nu"); ds->a[5].namsinh = (date){18, 12, 1993};
    strcpy(ds->a[5].noisinh, "Hau Giang"); strcpy(ds->a[5].diachi, "Quan Phu Nhuan, TP. HCM");
    ds->a[5].chucVu = NHAN_VIEN; ds->a[5].luongCoBan = 9200000;
    ds->a[5].doanhSo = 550000000; ds->a[5].phanTram = 4.2f;
    tinhTongLuong(&ds->a[5]); ds->a[5].ngayvao = (date){12, 4, 2017};

    // 7 - Nhan vien
    ds->a[6].msnv = 107; strcpy(ds->a[6].ho, "Ta"); strcpy(ds->a[6].ten, "Dinh Phong");
    strcpy(ds->a[6].gioiTinh, "Nam"); ds->a[6].namsinh = (date){30, 8, 1990};
    strcpy(ds->a[6].noisinh, "Bac Lieu"); strcpy(ds->a[6].diachi, "Quan Go Vap, TP. HCM");
    ds->a[6].chucVu = NHAN_VIEN; ds->a[6].luongCoBan = 11000000;
    ds->a[6].doanhSo = 700000000; ds->a[6].phanTram = 4.8f;
    tinhTongLuong(&ds->a[6]); ds->a[6].ngayvao = (date){02, 11, 2016};

    // 8 - Truong phong
    ds->a[7].msnv = 108; strcpy(ds->a[7].ho, "Dao"); strcpy(ds->a[7].ten, "Thi Mo");
    strcpy(ds->a[7].gioiTinh, "Nu"); ds->a[7].namsinh = (date){14, 2, 1985};
    strcpy(ds->a[7].noisinh, "Tien Giang"); strcpy(ds->a[7].diachi, "Quan Tan Binh, TP. HCM");
    ds->a[7].chucVu = TRUONG_PHONG; ds->a[7].luongCoBan = 31000000;
    ds->a[7].phanTram = 28.0f; ds->a[7].doanhSo = 0;
    tinhTongLuong(&ds->a[7]); ds->a[7].ngayvao = (date){19, 5, 2012};

    // 9 - Nhan vien
    ds->a[8].msnv = 109; strcpy(ds->a[8].ho, "Quach"); strcpy(ds->a[8].ten, "Phu Thanh");
    strcpy(ds->a[8].gioiTinh, "Nam"); ds->a[8].namsinh = (date){25, 10, 1997};
    strcpy(ds->a[8].noisinh, "Kien Giang"); strcpy(ds->a[8].diachi, "Quan 12, TP. HCM");
    ds->a[8].chucVu = NHAN_VIEN; ds->a[8].luongCoBan = 8000000;
    ds->a[8].doanhSo = 350000000; ds->a[8].phanTram = 3.5f;
    tinhTongLuong(&ds->a[8]); ds->a[8].ngayvao = (date){01, 7, 2021};

    // 10 - Nhan vien
    ds->a[9].msnv = 110; strcpy(ds->a[9].ho, "Lam"); strcpy(ds->a[9].ten, "Vy Da");
    strcpy(ds->a[9].gioiTinh, "Nu"); ds->a[9].namsinh = (date){8, 3, 1998};
    strcpy(ds->a[9].noisinh, "Hue"); strcpy(ds->a[9].diachi, "Quan Binh Tan, TP. HCM");
    ds->a[9].chucVu = NHAN_VIEN; ds->a[9].luongCoBan = 8800000;
    ds->a[9].doanhSo = 450000000; ds->a[9].phanTram = 3.8f;
    tinhTongLuong(&ds->a[9]); ds->a[9].ngayvao = (date){14, 2, 2022};

    ds->n = 10;
    ghiFile(*ds);
    printf(ANSI_COLOR_GREEN "\n[OK] Da tao 10 nhan vien mac dinh (Ten moi) thanh cong!\n" ANSI_COLOR_RESET);
}

// --- CAC HAM CHINH ---
void xuatngaythang(date d) {
    printf("%02d/%02d/%04d", d.ngay, d.thang, d.nam);
}

void xuatTieuDe() {
    printf(ANSI_COLOR_YELLOW);
    printf("\n%-5s %-18s %-7s %-10s %-11s %-15s %-15s\n", 
           "MSNV", "Ho va Ten", "G.Tinh", "Chuc vu", "Ngay sinh", "Luong CB", "Tong Luong");
    printf("-----------------------------------------------------------------------------------------------\n");
    printf(ANSI_COLOR_RESET);
}

void xuat1nv(nhanvien nv) {
    char sLcb[20], sTong[20], temp[20];
    char hoTen[40]; 
    sprintf(hoTen, "%s %s", nv.ho, nv.ten);
    
    sprintf(temp, "%.0f", nv.luongCoBan); 
    dinhDangTien(sLcb, temp);
    sprintf(temp, "%.0f", nv.tongLuong); 
    dinhDangTien(sTong, temp);

    printf("%-5d %-18s %-7s %-10s ", 
           nv.msnv, hoTen, nv.gioiTinh, 
           (nv.chucVu == TRUONG_PHONG) ? "T.Phong" : "N.Vien");
    xuatngaythang(nv.namsinh);
    printf(" %-15s %-15s\n", sLcb, sTong);
}

void nhapdanhsach(danhsach *ds) {
    int k = nhapSoNguyen("Nhap so luong nhan vien muon them: ");
    for (int i = 0; i < k; i++) {
        printf(ANSI_COLOR_BLUE "\n--- Nhap thong tin nhan vien thu %d ---\n" ANSI_COLOR_RESET, ds->n + 1);
        nhanvien *nv = &ds->a[ds->n];
        nv->msnv = taoMaTuDong(*ds);
        
        printf("Chon chuc vu (1: Truong phong, 2: Nhan vien): ");
        nv->chucVu = (nhapSoNguyen("") == 1) ? TRUONG_PHONG : NHAN_VIEN;

        printf("Nhap Ho: "); fgets(nv->ho, 20, stdin); xoaXuongDong(nv->ho);
        printf("Nhap Ten: "); fgets(nv->ten, 20, stdin); xoaXuongDong(nv->ten);
        
        printf("Chon gioi tinh (1: Nam, 2: Nu): ");
        strcpy(nv->gioiTinh, (nhapSoNguyen("") == 1) ? "Nam" : "Nu");

        printf("Nhap Ngay sinh"); nhapNgayThangAuto(&nv->namsinh);
        printf("Nhap Noi sinh: "); fgets(nv->noisinh, 100, stdin); xoaXuongDong(nv->noisinh);
        printf("Nhap Dia chi: "); fgets(nv->diachi, 200, stdin); xoaXuongDong(nv->diachi);
        
        nv->luongCoBan = nhapSoDuong("Nhap Luong co ban");
        
        if(nv->chucVu == TRUONG_PHONG) {
            nv->phanTram = nhapSoDuong("Nhap %% thuong quan ly");
        } else {
            nv->doanhSo = nhapSoDuong("Nhap Doanh so ban hang");
            nv->phanTram = nhapSoDuong("Nhap %% hoa hong doanh so");
        }
            
        tinhTongLuong(nv);
        printf("Nhap Ngay vao lam"); nhapNgayThangAuto(&nv->ngayvao);
        ds->n++; 
    }
    ghiFile(*ds);
    printf(ANSI_COLOR_GREEN "\nDa them thanh cong!\n" ANSI_COLOR_RESET);
}

void xuatdanhsach(danhsach ds) {
    if (ds.n == 0) { 
        printf(ANSI_COLOR_RED "\n(!) Danh sach hien dang trong!\n" ANSI_COLOR_RESET); 
        return; 
    }
    xuatTieuDe();
    for (int i = 0; i < ds.n; i++) 
        xuat1nv(ds.a[i]);
    printf("-----------------------------------------------------------------------------------------------\n");
}

int timMSNV(danhsach ds, int msCanTim) {
    for (int i = 0; i < ds.n; i++) 
        if (ds.a[i].msnv == msCanTim) return i;
    return -1;
}

void suaNhanVien(danhsach *ds) {
    int ms = nhapSoNguyen("Nhap MSNV can sua: ");
    int vt = timMSNV(*ds, ms);
    if (vt == -1) { 
        printf(ANSI_COLOR_RED "\n(!) Khong tim thay!\n" ANSI_COLOR_RESET); 
        return; 
    }
    
    printf(ANSI_COLOR_YELLOW "\n--- Sua thong tin: %s %s ---\n" ANSI_COLOR_RESET, 
           ds->a[vt].ho, ds->a[vt].ten);
    
    printf("Chon chuc vu moi (1: TP, 2: NV): ");
    ds->a[vt].chucVu = (nhapSoNguyen("") == 1) ? TRUONG_PHONG : NHAN_VIEN;
    
    printf("Nhap Ho moi: "); fgets(ds->a[vt].ho, 20, stdin); xoaXuongDong(ds->a[vt].ho);
    printf("Nhap Ten moi: "); fgets(ds->a[vt].ten, 20, stdin); xoaXuongDong(ds->a[vt].ten);
    
    ds->a[vt].luongCoBan = nhapSoDuong("Nhap Luong co ban moi");
    if(ds->a[vt].chucVu == TRUONG_PHONG) {
        ds->a[vt].phanTram = nhapSoDuong("Nhap %% thuong moi");
    } else {
        ds->a[vt].doanhSo = nhapSoDuong("Nhap Doanh so moi");
        ds->a[vt].phanTram = nhapSoDuong("Nhap %% hoa hong moi");
    }
        
    tinhTongLuong(&ds->a[vt]);
    ghiFile(*ds);
    printf(ANSI_COLOR_GREEN "\n(OK) Da cap nhat thong tin!\n" ANSI_COLOR_RESET);
}

void xoanv(danhsach *ds, int xoaTenNV) {
    int vitri = timMSNV(*ds, xoaTenNV);
    
    if (vitri == -1) {
        printf(ANSI_COLOR_RED "\n(!) Khong tim thay!\n" ANSI_COLOR_RESET);
        return;
    }
    for (int i = vitri; i < ds->n - 1; i++) 
        ds->a[i] = ds->a[i+1];
    ds->n--; 
    ghiFile(*ds);
    printf(ANSI_COLOR_GREEN "\n(OK) Da xoa nhan vien!\n" ANSI_COLOR_RESET);
}

void sapxep(danhsach *ds) {
    for (int i = 0; i < ds->n - 1; i++) {
        for (int j = i + 1; j < ds->n; j++) {
            if (ds->a[i].tongLuong > ds->a[j].tongLuong) {
                nhanvien temp = ds->a[i];
                ds->a[i] = ds->a[j];
                ds->a[j] = temp;
            }
        }
    }
    ghiFile(*ds);
}

void timTheoLuong(danhsach ds) {
    if (ds.n == 0) {
        printf(ANSI_COLOR_RED "\n(!) Danh sach hien dang trong!\n" ANSI_COLOR_RESET);
        return;
    }

    printf(ANSI_COLOR_CYAN "\n--- TIM KIEM NHAN VIEN THEO TONG LUONG ---\n" ANSI_COLOR_RESET);
    printf("1. Tim nhan vien co tong luong >= mot muc\n");
    printf("2. Tim nhan vien trong khoang luong (tu min den max)\n");
    int loai = nhapSoNguyen("Chon kieu tim kiem (1 hoac 2): ");

    float mucLuong = 0, luongMin = 0, luongMax = 0;

    if (loai == 1) {
        mucLuong = nhapSoDuong("Nhap muc luong toi thieu (>=): ");
    } else if (loai == 2) {
        do {
            luongMin = nhapSoDuong("Nhap luong toi thieu: ");
            luongMax = nhapSoDuong("Nhap luong toi da    : ");
            if (luongMin > luongMax) 
                printf(ANSI_COLOR_RED "\t(!) Luong toi thieu khong duoc lon hon toi da!\n" ANSI_COLOR_RESET);
        } while (luongMin > luongMax);
    } else {
        printf(ANSI_COLOR_RED "\n(!) Lua chon khong hop le!\n" ANSI_COLOR_RESET);
        return;
    }

    int found = 0;
    xuatTieuDe();

    for (int i = 0; i < ds.n; i++) {
        float luong = ds.a[i].tongLuong;
        int thoaMan = 0;

        if (loai == 1) {
            if (luong >= mucLuong) thoaMan = 1;
        } else {
            if (luong >= luongMin && luong <= luongMax) thoaMan = 1;
        }

        if (thoaMan) {
            xuat1nv(ds.a[i]);
            found++;
        }
    }

    if (found == 0) {
        printf(ANSI_COLOR_RED "\n\n(!) Khong tim thay nhan vien nao thoa man.\n" ANSI_COLOR_RESET);
    } else {
        printf("\n-----------------------------------------------------------------------------------------------\n");
        printf(ANSI_COLOR_GREEN "\nDa tim thay %d nhan vien thoa man.\n" ANSI_COLOR_RESET, found);
    }
}

void thongKe(danhsach ds) {
    if (ds.n == 0) return;

    float tong = 0;
    int maxVt = 0;
    for (int i = 0; i < ds.n; i++) {
        tong += ds.a[i].tongLuong;
        if (ds.a[i].tongLuong > ds.a[maxVt].tongLuong) maxVt = i;
    }

    printf(ANSI_COLOR_MAGENTA "\n======= BAO CAO THONG KE =======\n" ANSI_COLOR_RESET);
    printf("- Tong so nhan su     : %d nguoi\n", ds.n);
    printf("- Tong quy luong      : %.0f VND\n", tong);
    printf("- Nhan vien luong cao nhat : %s %s (%.0f VND)\n", 
           ds.a[maxVt].ho, ds.a[maxVt].ten, ds.a[maxVt].tongLuong);
    printf("================================\n");
}

// --- TIM THEO TEN ---
void timTheoTen(danhsach ds) {
    char tenTim[20];
    printf("Nhap ten can tim: "); 
    fgets(tenTim, 20, stdin); 
    xoaXuongDong(tenTim);

    int found = 0;
    for (int i = 0; i < ds.n; i++) {
        if (strcasecmp(ds.a[i].ten, tenTim) == 0) {
            if (!found) xuatTieuDe();
            xuat1nv(ds.a[i]);
            found = 1;
        }
    }
    if (!found) 
        printf(ANSI_COLOR_RED "\n(!) Khong tim thay ten nay!\n" ANSI_COLOR_RESET);
    else 
        printf("\n");
}

// --- MENU ---
void menu() {
    printf(ANSI_COLOR_CYAN "\n\n\t=== QUAN LY NHAN SU SOF307 ===\n" ANSI_COLOR_RESET);
    printf("\t1. Nhap them nhan vien\n");
    printf("\t2. Xuat danh sach luong\n");
    printf("\t3. Tim theo MSNV\n");
    printf("\t4. Tim theo Ten\n");
    printf("\t5. Tim theo Tong luong\n");
    printf("\t6. Sap xep theo tong luong (tang dan) + hien thi\n");
    printf("\t7. Sua thong tin nhan vien\n");
    printf("\t8. Xoa nhan vien\n");
    printf("\t9. Bao cao thong ke\n");
    printf("\t0. Thoat chuong trinh\n");
    printf("\t=================================\n");
}

// --- MAIN ---
int main() {
    danhsach ds;
    docFile(&ds);

    if (ds.n == 0) {
        printf(ANSI_COLOR_YELLOW "\n[INFO] Danh sach hien dang trong. Tao du lieu mac dinh...\n" ANSI_COLOR_RESET);
        taoDuLieuMacDinh(&ds);
    } else {
        printf(ANSI_COLOR_GREEN "\n[System] Da tai %d nhan vien tu file!\n" ANSI_COLOR_RESET, ds.n);
    }

    int chon;
    do {
        menu();
        chon = nhapSoNguyen("\n>> Lua chon: ");

        switch(chon) {
            case 1: 
                nhapdanhsach(&ds); 
                break;
            case 2: 
                xuatdanhsach(ds); 
                break;
            case 3: {
                int msnvTim = nhapSoNguyen("Nhap MSNV can tim: ");
                int kq = timMSNV(ds, msnvTim);
                if (kq != -1) { 
                    xuatTieuDe(); 
                    xuat1nv(ds.a[kq]); 
                    printf("\n");
                } else {
                    printf(ANSI_COLOR_RED "\n(!) Khong tim thay MSNV nay!\n" ANSI_COLOR_RESET);
                }
                break;
            }
            case 4: 
                timTheoTen(ds); 
                break;
            case 5: 
                timTheoLuong(ds); 
                break;
            case 6: 
                sapxep(&ds); 
                printf(ANSI_COLOR_GREEN "\n(OK) Da sap xep theo tong luong tang dan!\n" ANSI_COLOR_RESET);
                printf(ANSI_COLOR_CYAN "\nDanh sach sau khi sap xep:\n" ANSI_COLOR_RESET);
                xuatdanhsach(ds);
                break;
            case 7: 
                suaNhanVien(&ds); 
                break;
            case 8: {
                int msXoa = nhapSoNguyen("Nhap MSNV can xoa: ");
                xoanv(&ds, msXoa);
                break;
            }
            case 9: 
                thongKe(ds); 
                break;
            case 0:
                printf(ANSI_COLOR_GREEN "\nTam biet! Hen gap lai.\n" ANSI_COLOR_RESET);
                break;
            default:
                printf(ANSI_COLOR_RED "\n(!) Lua chon khong hop le. Vui long chon lai!\n" ANSI_COLOR_RESET);
        }

        if (chon != 0) {
            printf("\nNhan phim bat ky de tiep tuc...");
            getch();
        }
    } while(chon != 0);

    return 0;
}