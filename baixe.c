#include "baixe.h"

static const int MA_TINH[] = {
    11,12,14,99,98,22,23,24,21,25,27,26,20,97,19,28,88,29,30,31,32,33,40,15,16,
    34,89,17,35,18,90,36,37,38,74,73,75,43,92,76,82,81,77,47,78,79,85,49,48,86,
    60,39,93,41,50,51,52,53,54,55,56,57,58,59,61,72,70,62,66,63,65,83,95,64,71,
    84,69,94,68,67
};

int checkBienSo(const char *bs, LoaiXe loai) {
    int len = (int)strlen(bs);
    if (len < 6 || len > 12 || !isdigit((unsigned char)bs[0]) || !isdigit((unsigned char)bs[1])) return 0;
    int maTinh = (bs[0] - '0') * 10 + (bs[1] - '0'), hopLe = 0;
    for (int i = 0; i < (int)(sizeof(MA_TINH) / sizeof(int)); i++)
        if (MA_TINH[i] == maTinh) hopLe = 1;
    if (!hopLe) return 0;

    int idx = 2;
    for (int k = 0; k < (loai == O_TO ? 1 : 2); k++, idx++) {
        char c = (char)toupper((unsigned char)bs[idx]);
        if (c < 'A' || c > 'Z' || c == 'I' || c == 'J' || c == 'O' || c == 'Q' || c == 'R' || c == 'W') return 0;
    }
    if (bs[idx] == '-') idx++;

    int so = 0, cham = 0;
    while (bs[idx]) {
        if (isdigit((unsigned char)bs[idx])) so++;
        else if (bs[idx] == '.' && so == 3 && !cham) cham = 1;
        else return 0;
        idx++;
    }
    return (so >= 4 && so <= 5) && (!cham || so == 5);
}

int timChoBFS(LoaiXe loai, int *outR, int *outC) {
    int maxR = (loai == O_TO) ? OTO_R : XEMAY_R;
    int maxC = (loai == O_TO) ? OTO_C : XEMAY_C;
    int vis[10][10] = {0}, front = 0, rear = 0;
    Point q[MAX_XE];
    q[rear++] = (Point){0, 0};
    vis[0][0] = 1;
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};

    while (front < rear) {
        Point p = q[front++];
        int ban = (loai == O_TO) ? baiOTo[p.r][p.c] : baiXeMay[p.r][p.c];
        if (!ban) { *outR = p.r; *outC = p.c; return 1; }
        for (int i = 0; i < 4; i++) {
            int nr = p.r + dr[i], nc = p.c + dc[i];
            if (nr >= 0 && nr < maxR && nc >= 0 && nc < maxC && !vis[nr][nc]) {
                vis[nr][nc] = 1;
                q[rear++] = (Point){nr, nc};
            }
        }
    }
    return 0;
}

void gonLichSuCu(void) {
    if (soXe < MAX_XE) return;
    int daXoa = 0, j = 0;
    for (int i = 0; i < soXe; i++) {
        if (!dsXe[i].dangDo && daXoa < 30) { daXoa++; continue; }
        dsXe[j++] = dsXe[i];
    }
    soXe = j;
}

void xeVao(void) {
    gonLichSuCu();
    if (soXe >= MAX_XE) { printf("[LOI] Bo nho lich su da day!\n"); tamDung(); return; }

    TheXe x;
    int loai;
    inTieuDe("NHAN XE VAO BAI");

    while (1) {
        printf("1. Ma the xe (nhap 0 de huy)     : ");
        if (!nhapTu(x.maThe, 20)) { printf("   [LOI] Khong duoc de trong!\n"); continue; }
        if (strcmp(x.maThe, "0") == 0) return;
        int trung = 0;
        for (int i = 0; i < soXe; i++)
            if (dsXe[i].dangDo && strcmp(dsXe[i].maThe, x.maThe) == 0) trung = 1;
        if (trung) { printf("   [LOI] Ma the '%s' dang gui xe khac!\n", x.maThe); continue; }
        break;
    }

    while (1) {
        printf("2. Loai xe (1: Xe may | 2: O to) : ");
        if (!nhapSoNguyen(&loai) || (loai != 1 && loai != 2)) {
            printf("   [LOI] Vui long nhap 1 hoac 2!\n");
            continue;
        }
        x.loaiXe = (LoaiXe)loai;
        break;
    }

    int r, c;
    if (!timChoBFS(x.loaiXe, &r, &c)) {
        printf("[HET CHO] Khu vuc %s da kin cho!\n", x.loaiXe == O_TO ? "O to" : "Xe may");
        tamDung();
        return;
    }

    while (1) {
        printf("3. Bien so (VD: 29A-123.45 | 0:Huy): ");
        if (!nhapTu(x.bienSo, 20)) { printf("   [LOI] Khong duoc de trong!\n"); continue; }
        if (strcmp(x.bienSo, "0") == 0) return;
        if (!checkBienSo(x.bienSo, x.loaiXe)) {
            printf("   [LOI] Sai dinh dang bien so %s!\n", x.loaiXe == O_TO ? "O to (VD: 30A-123.45)" : "Xe may (VD: 29AB-123.45)");
            continue;
        }
        vietHoa(x.bienSo);
        int trung = 0;
        for (int i = 0; i < soXe; i++)
            if (dsXe[i].dangDo && strcmp(dsXe[i].bienSo, x.bienSo) == 0) trung = 1;
        if (trung) { printf("   [LOI] Bien so '%s' dang o trong bai!\n", x.bienSo); continue; }
        break;
    }

    if (x.loaiXe == O_TO) baiOTo[r][c] = 1;
    else baiXeMay[r][c] = 1;

    x.rowPos = r; x.colPos = c;
    x.gioVao = time(NULL); x.gioRa = 0; x.phiGui = 0; x.dangDo = 1;
    dsXe[soXe++] = x;
    luuData();

    char buf[30];
    strftime(buf, 30, "%H:%M:%S %d/%m/%Y", localtime(&x.gioVao));
    inDuongKe();
    printf("=> NHAN XE THANH CONG!\n");
    printf("   - Ma the  : %s\n", x.maThe);
    printf("   - Bien so : %s (%s)\n", x.bienSo, x.loaiXe == O_TO ? "O to" : "Xe may");
    printf("   - Gio vao : %s\n", buf);
    printf("   - Vi tri  : Khu %s -> Hang %d, Cot %d\n", x.loaiXe == O_TO ? "O to" : "Xe may", r + 1, c + 1);
    tamDung();
}

void xeRa(void) {
    char key[20], maKM[20];
    inTieuDe("TRA XE & TINH PHI");
    printf("1. Nhap Ma the HOAC Bien so xe     : ");
    if (!nhapTu(key, 20)) { tamDung(); return; }
    vietHoa(key);

    for (int i = 0; i < soXe; i++) {
        char theUp[20], bsUp[20];
        strcpy(theUp, dsXe[i].maThe); vietHoa(theUp);
        strcpy(bsUp, dsXe[i].bienSo); vietHoa(bsUp);

        if (dsXe[i].dangDo && (strcmp(theUp, key) == 0 || strcmp(bsUp, key) == 0)) {
            dsXe[i].gioRa = time(NULL);
            dsXe[i].dangDo = 0;
            if (dsXe[i].loaiXe == O_TO) baiOTo[dsXe[i].rowPos][dsXe[i].colPos] = 0;
            else baiXeMay[dsXe[i].rowPos][dsXe[i].colPos] = 0;

            double giay = difftime(dsXe[i].gioRa, dsXe[i].gioVao);
            if (giay < 1) giay = 1;
            double gio = giay / 3600.0;
            int donGia = (dsXe[i].loaiXe == O_TO) ? giaOTo : giaXeMay;
            long long phiGoc = (long long)llround(gio * donGia);

            int giam = 0;
            printf("2. Ma giam gia (Enter de bo qua)   : ");
            if (nhapTu(maKM, 20)) {
                vietHoa(maKM);
                for (int k = 0; k < soKM; k++) {
                    if (strcmp(dsKM[k].code, maKM) == 0) { giam = dsKM[k].phanTram; break; }
                }
                if (giam == 0) printf("   (!) Ma giam gia khong hop le, ap dung gia goc.\n");
            }

            long long phiThuc = (long long)llround(phiGoc * (100 - giam) / 100.0);
            dsXe[i].phiGui = phiThuc;
            doanhThu += phiThuc;
            luuData();

            inDuongKe();
            printf("=> HOA DON THANH TOAN GUI XE:\n");
            printf("   - Ma the    : %s\n", dsXe[i].maThe);
            printf("   - Bien so   : %s (%s)\n", dsXe[i].bienSo, dsXe[i].loaiXe == O_TO ? "O to" : "Xe may");
            printf("   - Thoi gian : %.0f giay (%.3f gio)\n", giay, gio);
            if (giam > 0) printf("   - Khuyen mai: Giam %d%% (Gia goc: %lld VND)\n", giam, phiGoc);
            printf("   - THANH TIEN: %lld VND\n", phiThuc);
            tamDung();
            return;
        }
    }
    printf("[LOI] Khong tim thay xe dang gui khop voi '%s'!\n", key);
    tamDung();
}

void inSoDoVaTraCuu(void) {
    int trongOTo = 0, trongXM = 0;
    for (int i = 0; i < OTO_R; i++) for (int j = 0; j < OTO_C; j++) if (!baiOTo[i][j]) trongOTo++;
    for (int i = 0; i < XEMAY_R; i++) for (int j = 0; j < XEMAY_C; j++) if (!baiXeMay[i][j]) trongXM++;

    inTieuDe("SO DO BAI DO XE & TRA CUU VI TRI");
    printf("Chu thich: [.] Cho trong | [X] Da co xe | Cong vao: Hang 1, Cot 1\n\n");

    printf("KHU VUC O TO (Trong %d/%d cho):\n", trongOTo, OTO_R * OTO_C);
    for (int i = 0; i < OTO_R; i++) {
        printf("  Hang %d: ", i + 1);
        for (int j = 0; j < OTO_C; j++) printf(baiOTo[i][j] ? "[X] " : "[.] ");
        printf("\n");
    }

    printf("\nKHU VUC XE MAY (Trong %d/%d cho):\n", trongXM, XEMAY_R * XEMAY_C);
    for (int i = 0; i < XEMAY_R; i++) {
        printf("  Hang %d: ", i + 1);
        for (int j = 0; j < XEMAY_C; j++) printf(baiXeMay[i][j] ? "[X] " : "[.] ");
        printf("\n");
    }

    inDuongKe();
    char key[20];
    printf("Tra cuu xe dang gui (Nhap Bien so/Ma the, hoac Enter bo qua): ");
    if (nhapTu(key, 20)) {
        vietHoa(key);
        int timThay = 0;
        for (int i = 0; i < soXe; i++) {
            char bsUp[20], theUp[20];
            strcpy(bsUp, dsXe[i].bienSo); vietHoa(bsUp);
            strcpy(theUp, dsXe[i].maThe); vietHoa(theUp);
            if (dsXe[i].dangDo && (strstr(bsUp, key) || strcmp(theUp, key) == 0)) {
                printf("  -> Tim thay: The [%s] | Bien so [%s] | %s | Vi tri: Hang %d, Cot %d\n",
                       dsXe[i].maThe, dsXe[i].bienSo,
                       dsXe[i].loaiXe == O_TO ? "O to" : "Xe may",
                       dsXe[i].rowPos + 1, dsXe[i].colPos + 1);
                timThay = 1;
            }
        }
        if (!timThay) printf("  -> Khong tim thay xe nao khop voi '%s'.\n", key);
    }
    tamDung();
}
