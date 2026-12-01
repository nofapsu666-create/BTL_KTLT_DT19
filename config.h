#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <ctype.h>

#define OTO_R 4
#define OTO_C 5
#define XEMAY_R 5
#define XEMAY_C 6
#define MAX_XE 200
#define MAX_NV 50
#define MAX_KM 20

typedef enum { XE_MAY = 1, O_TO = 2 } LoaiXe;

typedef struct {
    char id[20];
    char ten[50];
    char pass[20];
    long long luongGio;
    double tongGioLam;
} NhanVien;

typedef struct {
    char maThe[20];
    char bienSo[20];
    LoaiXe loaiXe;
    int rowPos, colPos;
    time_t gioVao;
    time_t gioRa;
    long long phiGui;
    int dangDo; // 1: dang trong bai, 0: da ra
} TheXe;

typedef struct {
    char code[20];
    int phanTram;
} MaGiamGia;

typedef struct { int r, c; } Point;

extern char adminPass[20];
extern int giaXeMay;
extern int giaOTo;
extern long long doanhThu;

extern NhanVien dsNV[MAX_NV];
extern int soNV;
extern char lichTruc[7][3][20];

extern MaGiamGia dsKM[MAX_KM];
extern int soKM;

extern int baiOTo[OTO_R][OTO_C];
extern int baiXeMay[XEMAY_R][XEMAY_C];
extern TheXe dsXe[MAX_XE];
extern int soXe;

extern char userLogin[20];
extern time_t gioVaoCa;

// Tien ich giao dien & nhap lieu an toan
void tamDung(void);
void inTieuDe(const char *tieuDe);
void inDuongKe(void);
int nhapTu(char *buf, int maxLen);
int nhapDong(char *buf, int maxLen);
int nhapSoNguyen(int *out);
int nhapSoLong(long long *out);
void vietHoa(char *s);

// Tien ich thoi gian & nhan su
int getCa(void);
int getThu(void);
int timNV(const char *id);

// Doc, luu du lieu & xuat bao cao
void xuatBaoCaoTxt(int tuDong);
void luuData(void);
void docData(void);

#endif
