#include "config.h"

char adminPass[20] = "1234";
int giaXeMay = 5000;
int giaOTo = 10000;
long long doanhThu = 0;

NhanVien dsNV[MAX_NV];
int soNV = 0;
char lichTruc[7][3][20];

MaGiamGia dsKM[MAX_KM];
int soKM = 0;

int baiOTo[OTO_R][OTO_C] = {0};
int baiXeMay[XEMAY_R][XEMAY_C] = {0};
TheXe dsXe[MAX_XE];
int soXe = 0;

char userLogin[20] = "";
time_t gioVaoCa = 0;

void tamDung(void) {
    printf("\nNhan Enter de tiep tuc...");
    char tmp[16];
    if (fgets(tmp, sizeof(tmp), stdin) && !strchr(tmp, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

void inTieuDe(const char *tieuDe) {
    printf("\n============================================================\n");
    printf("  %s\n", tieuDe);
    printf("============================================================\n");
}

void inDuongKe(void) {
    printf("------------------------------------------------------------\n");
}

int nhapTu(char *buf, int maxLen) {
    char line[256];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    if (!strchr(line, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    line[strcspn(line, "\r\n")] = 0;
    int j = 0;
    for (int i = 0; line[i] && j < maxLen - 1; i++) {
        if (!isspace((unsigned char)line[i])) buf[j++] = line[i];
        else if (j > 0) break;
    }
    buf[j] = '\0';
    return j > 0;
}

int nhapDong(char *buf, int maxLen) {
    char line[256];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    if (!strchr(line, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    line[strcspn(line, "\r\n")] = 0;
    int s = 0;
    while (line[s] && isspace((unsigned char)line[s])) s++;
    int e = (int)strlen(line);
    while (e > s && isspace((unsigned char)line[e - 1])) e--;
    int len = e - s;
    if (len <= 0) { buf[0] = '\0'; return 0; }
    if (len >= maxLen) len = maxLen - 1;
    memcpy(buf, line + s, (size_t)len);
    buf[len] = '\0';
    return 1;
}

int nhapSoNguyen(int *out) {
    char line[64], *endp;
    if (!fgets(line, sizeof(line), stdin)) return 0;
    if (!strchr(line, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    long v = strtol(line, &endp, 10);
    while (*endp && isspace((unsigned char)*endp)) endp++;
    if (endp == line || *endp != '\0') return 0;
    *out = (int)v;
    return 1;
}

int nhapSoLong(long long *out) {
    char line[64], *endp;
    if (!fgets(line, sizeof(line), stdin)) return 0;
    if (!strchr(line, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    long long v = strtoll(line, &endp, 10);
    while (*endp && isspace((unsigned char)*endp)) endp++;
    if (endp == line || *endp != '\0') return 0;
    *out = v;
    return 1;
}

void vietHoa(char *s) {
    for (int i = 0; s[i]; i++) s[i] = (char)toupper((unsigned char)s[i]);
}

int getCa(void) {
    time_t t = time(NULL);
    int h = localtime(&t)->tm_hour;
    return (h >= 6 && h < 14) ? 0 : (h >= 14 && h < 22) ? 1 : 2;
}

int getThu(void) {
    time_t t = time(NULL);
    int w = localtime(&t)->tm_wday;
    return (w == 0) ? 6 : w - 1;
}

int timNV(const char *id) {
    for (int i = 0; i < soNV; i++)
        if (strcmp(dsNV[i].id, id) == 0) return i;
    return -1;
}

void xuatBaoCaoTxt(int tuDong) {
    FILE *f = fopen("baocao_lichsu.txt", "w");
    if (!f) {
        if (!tuDong) printf("[LOI] Khong the tao file baocao_lichsu.txt!\n");
        return;
    }

    time_t now = time(NULL);
    char tXuat[30];
    strftime(tXuat, sizeof(tXuat), "%d/%m/%Y %H:%M:%S", localtime(&now));

    int dangDo = 0, daRa = 0;
    for (int i = 0; i < soXe; i++) {
        if (dsXe[i].dangDo) dangDo++;
        else daRa++;
    }

    fprintf(f, "========================================================================\n");
    fprintf(f, "      BAO CAO DOANH THU & LICH SU BAI DO XE (NHOM 16 - DE TAI 19)\n");
    fprintf(f, "      Thoi diem xuat bao cao: %s\n", tXuat);
    fprintf(f, "========================================================================\n");
    fprintf(f, "- Don gia hien tai : Xe may %d VND/gio | O to %d VND/gio\n", giaXeMay, giaOTo);
    fprintf(f, "- Xe dang trong bai: %d xe\n", dangDo);
    fprintf(f, "- Luot xe da tra   : %d luot\n", daRa);
    fprintf(f, "- TONG DOANH THU   : %lld VND\n", doanhThu);
    fprintf(f, "========================================================================\n\n");

    fprintf(f, "[1] DANH SACH XE DANG GUI TRONG BAI (%d xe)\n", dangDo);
    fprintf(f, "------------------------------------------------------------------------\n");
    fprintf(f, "%-8s | %-12s | %-7s | %-11s | %-19s\n", "Ma the", "Bien so", "Loai xe", "Vi tri", "Gio vao bai");
    fprintf(f, "------------------------------------------------------------------------\n");
    for (int i = 0; i < soXe; i++) {
        if (dsXe[i].dangDo) {
            char t1[25];
            strftime(t1, sizeof(t1), "%d/%m/%Y %H:%M:%S", localtime(&dsXe[i].gioVao));
            fprintf(f, "%-8s | %-12s | %-7s | Hang %d Cot %d | %s\n",
                    dsXe[i].maThe, dsXe[i].bienSo,
                    dsXe[i].loaiXe == O_TO ? "O to" : "Xe may",
                    dsXe[i].rowPos + 1, dsXe[i].colPos + 1, t1);
        }
    }

    fprintf(f, "\n[2] LICH SU XE DA TRA BAI (%d luot)\n", daRa);
    fprintf(f, "------------------------------------------------------------------------------------\n");
    fprintf(f, "%-8s | %-12s | %-7s | %-14s | %-14s | %-12s\n",
            "Ma the", "Bien so", "Loai xe", "Gio vao", "Gio ra", "Thanh tien");
    fprintf(f, "------------------------------------------------------------------------------------\n");
    for (int i = 0; i < soXe; i++) {
        if (!dsXe[i].dangDo) {
            char t1[20], t2[20];
            strftime(t1, sizeof(t1), "%d/%m %H:%M:%S", localtime(&dsXe[i].gioVao));
            strftime(t2, sizeof(t2), "%d/%m %H:%M:%S", localtime(&dsXe[i].gioRa));
            fprintf(f, "%-8s | %-12s | %-7s | %-14s | %-14s | %lld VND\n",
                    dsXe[i].maThe, dsXe[i].bienSo,
                    dsXe[i].loaiXe == O_TO ? "O to" : "Xe may",
                    t1, t2, dsXe[i].phiGui);
        }
    }
    fprintf(f, "====================================================================================\n");
    fclose(f);
    if (!tuDong) printf("=> Da xuat bao cao thanh cong ra file: baocao_lichsu.txt\n");
}

void luuData(void) {
    FILE *f = fopen("data.txt", "w");
    if (!f) return;

    fprintf(f, "[CAU_HINH]\n");
    fprintf(f, "%s %d %d %lld\n", adminPass, giaXeMay, giaOTo, doanhThu);

    fprintf(f, "[NHAN_SU] %d\n", soNV);
    for (int i = 0; i < soNV; i++)
        fprintf(f, "%s %s %lld %.4f %s\n", dsNV[i].id, dsNV[i].pass, dsNV[i].luongGio, dsNV[i].tongGioLam, dsNV[i].ten);

    fprintf(f, "[LICH_TRUC]\n");
    for (int t = 0; t < 7; t++) {
        for (int c = 0; c < 3; c++)
            fprintf(f, "%s ", strlen(lichTruc[t][c]) ? lichTruc[t][c] : "NONE");
        fprintf(f, "\n");
    }

    fprintf(f, "[KHUYEN_MAI] %d\n", soKM);
    for (int i = 0; i < soKM; i++)
        fprintf(f, "%s %d\n", dsKM[i].code, dsKM[i].phanTram);

    fprintf(f, "[LICH_SU_XE] %d\n", soXe);
    for (int i = 0; i < soXe; i++)
        fprintf(f, "%s %s %d %d %d %lld %lld %lld %d\n",
                dsXe[i].maThe, dsXe[i].bienSo, (int)dsXe[i].loaiXe,
                dsXe[i].rowPos, dsXe[i].colPos,
                (long long)dsXe[i].gioVao, (long long)dsXe[i].gioRa,
                dsXe[i].phiGui, dsXe[i].dangDo);

    fclose(f);
    xuatBaoCaoTxt(1);
}

void docData(void) {
    FILE *f = fopen("data.txt", "r");
    if (!f) {
        strcpy(dsNV[0].id, "NV01"); strcpy(dsNV[0].ten, "Nguyen Van A"); strcpy(dsNV[0].pass, "1234"); dsNV[0].luongGio = 25000; dsNV[0].tongGioLam = 0;
        strcpy(dsNV[1].id, "NV02"); strcpy(dsNV[1].ten, "Tran Thi B");   strcpy(dsNV[1].pass, "1234"); dsNV[1].luongGio = 25000; dsNV[1].tongGioLam = 0;
        soNV = 2;
        strcpy(lichTruc[0][0], "NV01"); strcpy(lichTruc[0][1], "NV02");

        strcpy(dsKM[0].code, "GIAM20"); dsKM[0].phanTram = 20;
        strcpy(dsKM[1].code, "VIP50");  dsKM[1].phanTram = 50;
        soKM = 2;

        luuData();
        return;
    }

    char tag[32];
    if (fscanf(f, "%31s", tag) != 1 || strcmp(tag, "[CAU_HINH]") != 0) {
        fclose(f);
        return;
    }
    fscanf(f, "%19s %d %d %lld", adminPass, &giaXeMay, &giaOTo, &doanhThu);

    if (fscanf(f, "%31s %d", tag, &soNV) == 2) {
        if (soNV > MAX_NV) soNV = MAX_NV;
        for (int i = 0; i < soNV; i++) {
            fscanf(f, "%19s %19s %lld %lf ", dsNV[i].id, dsNV[i].pass, &dsNV[i].luongGio, &dsNV[i].tongGioLam);
            fgets(dsNV[i].ten, 50, f);
            dsNV[i].ten[strcspn(dsNV[i].ten, "\r\n")] = 0;
        }
    }

    if (fscanf(f, "%31s", tag) == 1) {
        for (int t = 0; t < 7; t++) {
            for (int c = 0; c < 3; c++) {
                char tmp[20];
                if (fscanf(f, "%19s", tmp) == 1)
                    strcpy(lichTruc[t][c], strcmp(tmp, "NONE") == 0 ? "" : tmp);
            }
        }
    }

    if (fscanf(f, "%31s %d", tag, &soKM) == 2) {
        if (soKM > MAX_KM) soKM = MAX_KM;
        for (int i = 0; i < soKM; i++)
            fscanf(f, "%19s %d", dsKM[i].code, &dsKM[i].phanTram);
    }

    if (fscanf(f, "%31s %d", tag, &soXe) == 2) {
        if (soXe > MAX_XE) soXe = MAX_XE;
        for (int i = 0; i < soXe; i++) {
            int loai;
            long long tVao, tRa;
            fscanf(f, "%19s %19s %d %d %d %lld %lld %lld %d",
                   dsXe[i].maThe, dsXe[i].bienSo, &loai,
                   &dsXe[i].rowPos, &dsXe[i].colPos,
                   &tVao, &tRa, &dsXe[i].phiGui, &dsXe[i].dangDo);
            dsXe[i].loaiXe = (LoaiXe)loai;
            dsXe[i].gioVao = (time_t)tVao;
            dsXe[i].gioRa = (time_t)tRa;
            if (dsXe[i].dangDo) {
                if (dsXe[i].loaiXe == O_TO && dsXe[i].rowPos < OTO_R && dsXe[i].colPos < OTO_C)
                    baiOTo[dsXe[i].rowPos][dsXe[i].colPos] = 1;
                else if (dsXe[i].loaiXe == XE_MAY && dsXe[i].rowPos < XEMAY_R && dsXe[i].colPos < XEMAY_C)
                    baiXeMay[dsXe[i].rowPos][dsXe[i].colPos] = 1;
            }
        }
    }
    fclose(f);
}
