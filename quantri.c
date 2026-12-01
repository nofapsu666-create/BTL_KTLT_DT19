#include "quantri.h"

void thongKeVaLichSu(void) {
    int chon;
    do {
        int dangDo = 0, daRa = 0;
        for (int i = 0; i < soXe; i++) {
            if (dsXe[i].dangDo) dangDo++;
            else daRa++;
        }

        inTieuDe("DOANH THU & LICH SU HOAT DONG");
        printf("  * Don gia hien tai : Xe may %d VND/h | O to %d VND/h\n", giaXeMay, giaOTo);
        printf("  * Xe dang trong bai: %d xe\n", dangDo);
        printf("  * Luot xe da tra   : %d luot\n", daRa);
        printf("  * TONG DOANH THU   : %lld VND\n", doanhThu);
        inDuongKe();
        printf("  1. Xem danh sach xe dang gui trong bai (%d xe)\n", dangDo);
        printf("  2. Xem lich su xe da tra bai (%d luot)\n", daRa);
        printf("  3. Xuat bao cao doanh thu & lich su ra file (.txt)\n");
        printf("  0. Quay lai menu chinh\n");
        inDuongKe();
        printf("Nhap lua chon: ");
        if (!nhapSoNguyen(&chon)) chon = -1;

        if (chon == 1) {
            printf("\n--- DANH SACH XE DANG TRONG BAI ---\n");
            if (dangDo == 0) printf("  (Hien khong co xe nao trong bai)\n");
            else {
                printf("%-8s | %-12s | %-7s | %-11s | %-19s\n", "Ma the", "Bien so", "Loai xe", "Vi tri", "Gio vao");
                inDuongKe();
                for (int i = 0; i < soXe; i++) {
                    if (dsXe[i].dangDo) {
                        char t1[25];
                        strftime(t1, sizeof(t1), "%d/%m/%Y %H:%M:%S", localtime(&dsXe[i].gioVao));
                        printf("%-8s | %-12s | %-7s | Hang %d Cot %d | %s\n",
                               dsXe[i].maThe, dsXe[i].bienSo,
                               dsXe[i].loaiXe == O_TO ? "O to" : "Xe may",
                               dsXe[i].rowPos + 1, dsXe[i].colPos + 1, t1);
                    }
                }
            }
            tamDung();
        } else if (chon == 2) {
            printf("\n--- LICH SU XE DA TRA BAI ---\n");
            if (daRa == 0) printf("  (Chua co luot xe nao hoan thanh)\n");
            else {
                printf("%-8s | %-12s | %-7s | %-14s | %-14s | %-12s\n",
                       "Ma the", "Bien so", "Loai xe", "Gio vao", "Gio ra", "Thanh tien");
                inDuongKe();
                for (int i = 0; i < soXe; i++) {
                    if (!dsXe[i].dangDo) {
                        char t1[20], t2[20];
                        strftime(t1, sizeof(t1), "%d/%m %H:%M:%S", localtime(&dsXe[i].gioVao));
                        strftime(t2, sizeof(t2), "%d/%m %H:%M:%S", localtime(&dsXe[i].gioRa));
                        printf("%-8s | %-12s | %-7s | %-14s | %-14s | %lld VND\n",
                               dsXe[i].maThe, dsXe[i].bienSo,
                               dsXe[i].loaiXe == O_TO ? "O to" : "Xe may",
                               t1, t2, dsXe[i].phiGui);
                    }
                }
            }
            tamDung();
        } else if (chon == 3) {
            xuatBaoCaoTxt(0);
            tamDung();
        } else if (chon != 0) {
            printf("[LOI] Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

void suaGiaVaKhuyenMai(void) {
    int chon;
    do {
        inTieuDe("BANG GIA & MA GIAM GIA");
        printf("  Don gia hien tai: Xe may %d VND/gio | O to %d VND/gio\n", giaXeMay, giaOTo);
        inDuongKe();
        printf("  1. Cap nhat don gia gui xe\n");
        printf("  2. Xem danh sach ma giam gia\n");
        printf("  3. Them / Cap nhat ma giam gia\n");
        printf("  4. Xoa ma giam gia\n");
        printf("  0. Quay lai menu chinh\n");
        inDuongKe();
        printf("Nhap lua chon: ");
        if (!nhapSoNguyen(&chon)) chon = -1;

        if (chon == 1) {
            int xm, oto;
            printf("Gia xe may moi (VND/gio): ");
            if (!nhapSoNguyen(&xm) || xm <= 0) { printf("[LOI] Gia sai!\n"); continue; }
            printf("Gia o to moi (VND/gio)  : ");
            if (!nhapSoNguyen(&oto) || oto <= 0) { printf("[LOI] Gia sai!\n"); continue; }
            giaXeMay = xm; giaOTo = oto;
            luuData();
            printf("=> Da cap nhat bang gia moi!\n");
        } else if (chon == 2) {
            printf("\nDanh sach ma giam gia:\n");
            if (soKM == 0) printf("  (Chua co ma giam gia nao)\n");
            for (int i = 0; i < soKM; i++)
                printf("  %d. Ma: %-12s | Giam: %d%%\n", i + 1, dsKM[i].code, dsKM[i].phanTram);
            tamDung();
        } else if (chon == 3) {
            if (soKM >= MAX_KM) { printf("[LOI] Danh sach day!\n"); continue; }
            char c[20]; int pt;
            printf("Nhap ma giam gia (VD: SV50): ");
            if (!nhapTu(c, 20)) continue;
            vietHoa(c);
            printf("Phan tram giam (1 - 100)   : ");
            if (!nhapSoNguyen(&pt) || pt < 1 || pt > 100) { printf("[LOI] Phan tram phai tu 1 den 100!\n"); continue; }

            int idx = -1;
            for (int i = 0; i < soKM; i++) if (strcmp(dsKM[i].code, c) == 0) idx = i;
            if (idx != -1) dsKM[idx].phanTram = pt;
            else { strcpy(dsKM[soKM].code, c); dsKM[soKM].phanTram = pt; soKM++; }
            luuData();
            printf("=> Da luu ma '%s' (-%d%%)!\n", c, pt);
        } else if (chon == 4) {
            char c[20];
            printf("Nhap ma giam gia can xoa: ");
            if (!nhapTu(c, 20)) continue;
            vietHoa(c);
            int found = 0;
            for (int i = 0; i < soKM; i++) {
                if (strcmp(dsKM[i].code, c) == 0) {
                    for (int j = i; j < soKM - 1; j++) dsKM[j] = dsKM[j + 1];
                    soKM--; luuData(); found = 1;
                    printf("=> Da xoa ma '%s'!\n", c);
                    break;
                }
            }
            if (!found) printf("[LOI] Khong tim thay ma '%s'!\n", c);
        } else if (chon != 0) {
            printf("[LOI] Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

void quanLyNV(void) {
    int chon;
    do {
        inTieuDe("QUAN LY NHAN SU (BAO VE)");
        printf("  1. Xem danh sach nhan vien\n");
        printf("  2. Them nhan vien moi\n");
        printf("  3. Sua ho ten & muc luong\n");
        printf("  4. Cap lai mat khau cho nhan vien\n");
        printf("  5. Xoa nhan vien\n");
        printf("  0. Quay lai menu chinh\n");
        inDuongKe();
        printf("Nhap lua chon: ");
        if (!nhapSoNguyen(&chon)) chon = -1;

        if (chon == 1) {
            printf("\n%-8s | %-20s | %-10s | %-10s | %-10s\n", "Ma NV", "Ho va ten", "Mat khau", "Luong/gio", "Gio lam");
            inDuongKe();
            for (int i = 0; i < soNV; i++)
                printf("%-8s | %-20s | %-10s | %-10lld | %.3f h\n",
                       dsNV[i].id, dsNV[i].ten, dsNV[i].pass, dsNV[i].luongGio, dsNV[i].tongGioLam);
            tamDung();
        } else if (chon == 2) {
            if (soNV >= MAX_NV) { printf("[LOI] Danh sach day!\n"); continue; }
            char id[20], ten[50], mk[20]; long long luong;
            printf("1. Ma NV (VD: NV03)         : ");
            if (!nhapTu(id, 20)) { printf("[LOI] Ma NV rong!\n"); continue; }
            vietHoa(id);
            if (strcmp(id, "NONE") == 0 || strcmp(id, "ADMIN") == 0 || timNV(id) != -1) {
                printf("[LOI] Ma NV khong hop le hoac da ton tai!\n");
                continue;
            }
            printf("2. Ho va ten nhan vien      : ");
            if (!nhapDong(ten, 50)) { printf("[LOI] Ho ten khong duoc de trong!\n"); continue; }
            printf("3. Mat khau dang nhap       : ");
            if (!nhapTu(mk, 20)) { printf("[LOI] Mat khau rong!\n"); continue; }
            printf("4. Luong/gio (0 = Thu viec) : ");
            if (!nhapSoLong(&luong) || luong < 0) { printf("[LOI] Muc luong khong hop le!\n"); continue; }

            strcpy(dsNV[soNV].id, id); strcpy(dsNV[soNV].ten, ten); strcpy(dsNV[soNV].pass, mk);
            dsNV[soNV].luongGio = luong; dsNV[soNV].tongGioLam = 0;
            soNV++; luuData();
            printf("=> Da them nhan vien %s - %s!\n", id, ten);
        } else if (chon == 3) {
            char id[20], tenMoi[50]; long long luongMoi;
            printf("Nhap Ma NV can sua: ");
            if (!nhapTu(id, 20)) continue;
            vietHoa(id);
            int idx = timNV(id);
            if (idx == -1) { printf("[LOI] Khong tim thay Ma NV!\n"); continue; }
            printf("Ho ten moi (%s): ", dsNV[idx].ten);
            if (!nhapDong(tenMoi, 50)) continue;
            printf("Luong/gio moi (%lld): ", dsNV[idx].luongGio);
            if (!nhapSoLong(&luongMoi) || luongMoi < 0) continue;
            strcpy(dsNV[idx].ten, tenMoi); dsNV[idx].luongGio = luongMoi;
            luuData(); printf("=> Da cap nhat thong tin!\n");
        } else if (chon == 4) {
            char id[20], mk[20];
            printf("Nhap Ma NV can cap lai mat khau: ");
            if (!nhapTu(id, 20)) continue;
            vietHoa(id);
            int idx = timNV(id);
            if (idx == -1) { printf("[LOI] Khong tim thay Ma NV!\n"); continue; }
            printf("Mat khau moi: ");
            if (!nhapTu(mk, 20)) continue;
            strcpy(dsNV[idx].pass, mk);
            luuData(); printf("=> Da doi mat khau cho %s!\n", id);
        } else if (chon == 5) {
            char id[20];
            printf("Nhap Ma NV can xoa: ");
            if (!nhapTu(id, 20)) continue;
            vietHoa(id);
            int idx = timNV(id);
            if (idx == -1) { printf("[LOI] Khong tim thay Ma NV!\n"); continue; }
            for (int t = 0; t < 7; t++)
                for (int c = 0; c < 3; c++)
                    if (strcmp(lichTruc[t][c], id) == 0) lichTruc[t][c][0] = '\0';
            for (int j = idx; j < soNV - 1; j++) dsNV[j] = dsNV[j + 1];
            soNV--; luuData(); printf("=> Da xoa nhan vien %s!\n", id);
        } else if (chon != 0) {
            printf("[LOI] Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

void quanLyCa(void) {
    int chon;
    do {
        inTieuDe("PHAN CA TRUC TUAN");
        printf("  1. Xem lich truc 7 ngay\n");
        printf("  2. Phan ca / Xoa ca truc\n");
        printf("  0. Quay lai menu chinh\n");
        inDuongKe();
        printf("Nhap lua chon: ");
        if (!nhapSoNguyen(&chon)) chon = -1;

        if (chon == 1) {
            const char *thu[] = {"Thu 2", "Thu 3", "Thu 4", "Thu 5", "Thu 6", "Thu 7", "Chu Nhat"};
            const char *ca[] = {"Sang (06-14h)", "Chieu (14-22h)", "Dem (22-06h)"};
            printf("\n%-9s | %-16s | %-16s | %-16s\n", "Ngay", ca[0], ca[1], ca[2]);
            inDuongKe();
            for (int t = 0; t < 7; t++) {
                printf("%-9s | %-16s | %-16s | %-16s\n",
                       thu[t],
                       strlen(lichTruc[t][0]) ? lichTruc[t][0] : "(Trong)",
                       strlen(lichTruc[t][1]) ? lichTruc[t][1] : "(Trong)",
                       strlen(lichTruc[t][2]) ? lichTruc[t][2] : "(Trong)");
            }
            tamDung();
        } else if (chon == 2) {
            printf("Danh sach NV hien co: ");
            for (int i = 0; i < soNV; i++) printf("[%s: %s]  ", dsNV[i].id, dsNV[i].ten);
            printf("\n");

            int t, c; char id[20];
            printf("Chon Thu (0:Thu 2, 1:Thu 3, 2:Thu 4, 3:Thu 5, 4:Thu 6, 5:Thu 7, 6:CN): ");
            if (!nhapSoNguyen(&t) || t < 0 || t > 6) { printf("[LOI] Thu khong hop le!\n"); continue; }
            printf("Chon Ca  (0:Sang, 1:Chieu, 2:Dem): ");
            if (!nhapSoNguyen(&c) || c < 0 || c > 2) { printf("[LOI] Ca khong hop le!\n"); continue; }
            printf("Nhap Ma NV truc (hoac nhap NONE de xoa ca): ");
            if (!nhapTu(id, 20)) continue;
            vietHoa(id);

            if (strcmp(id, "NONE") == 0) lichTruc[t][c][0] = '\0';
            else if (timNV(id) == -1) { printf("[LOI] Ma NV khong ton tai!\n"); continue; }
            else strcpy(lichTruc[t][c], id);

            luuData(); printf("=> Da cap nhat lich truc!\n");
        } else if (chon != 0) {
            printf("[LOI] Lua chon khong hop le!\n");
        }
    } while (chon != 0);
}

void tinhLuong(void) {
    inTieuDe("BANG LUONG THOI GIAN THUC");
    printf("%-8s | %-20s | %-10s | %-12s | %-14s\n", "Ma NV", "Ho va ten", "Gio lam", "Luong/gio", "Tong luong");
    inDuongKe();
    for (int i = 0; i < soNV; i++) {
        if (dsNV[i].luongGio == 0) {
            printf("%-8s | %-20s | %.3f h    | Thu viec     | 0 VND\n",
                   dsNV[i].id, dsNV[i].ten, dsNV[i].tongGioLam);
        } else {
            long long luong = (long long)llround(dsNV[i].tongGioLam * dsNV[i].luongGio);
            printf("%-8s | %-20s | %.3f h    | %-12lld | %lld VND\n",
                   dsNV[i].id, dsNV[i].ten, dsNV[i].tongGioLam, dsNV[i].luongGio, luong);
        }
    }
    inDuongKe();
    int rs;
    printf("Nhap 1 de chot & reset gio cong ve 0 (0 de quay lai): ");
    if (nhapSoNguyen(&rs) && rs == 1) {
        for (int i = 0; i < soNV; i++) dsNV[i].tongGioLam = 0;
        luuData();
        printf("=> Da reset gio cong cho ky luong moi!\n");
        tamDung();
    }
}

void doiMatKhau(int role) {
    char cu[20], moi[20], lai[20];
    inTieuDe("DOI MAT KHAU TAI KHOAN");
    printf("1. Nhap mat khau hien tai : ");
    if (!nhapTu(cu, 20)) { tamDung(); return; }
    if (role == 1 && strcmp(cu, adminPass) != 0) { printf("[LOI] Sai mat khau hien tai!\n"); tamDung(); return; }
    if (role == 2 && strcmp(cu, dsNV[timNV(userLogin)].pass) != 0) { printf("[LOI] Sai mat khau hien tai!\n"); tamDung(); return; }

    printf("2. Nhap mat khau moi      : ");
    if (!nhapTu(moi, 20)) { tamDung(); return; }
    printf("3. Nhap lai mat khau moi  : ");
    if (!nhapTu(lai, 20) || strcmp(moi, lai) != 0) { printf("[LOI] Hai lan nhap khong khop!\n"); tamDung(); return; }

    if (role == 1) strcpy(adminPass, moi);
    else strcpy(dsNV[timNV(userLogin)].pass, moi);
    luuData();
    printf("=> Doi mat khau thanh cong!\n");
    tamDung();
}

int dangNhap(void) {
    char chon[20], pass[20];
    while (1) {
        inTieuDe("HE THONG QUAN LY BAI DO XE (NHOM 16 - DE TAI 19)");
        printf("  1. Dang nhap Quan tri (Admin)\n");
        printf("  2. Dang nhap Bao ve\n");
        printf("  0. Thoat chuong trinh\n");
        inDuongKe();
        printf("Nhap lua chon: ");
        if (!nhapTu(chon, 20)) continue;
        if (strcmp(chon, "0") == 0) {
            luuData();
            printf("Da tu dong luu data.txt & xuat baocao_lichsu.txt. Tam biet!\n");
            exit(0);
        }

        if (strcmp(chon, "1") == 0) {
            printf("Mat khau Admin: ");
            if (!nhapTu(pass, 20)) continue;
            if (strcmp(pass, adminPass) == 0) { strcpy(userLogin, "ADMIN"); gioVaoCa = 0; return 1; }
            printf("[LOI] Sai mat khau!\n");
        } else if (strcmp(chon, "2") == 0) {
            char id[20];
            printf("Ma nhan vien  : ");
            if (!nhapTu(id, 20)) continue;
            vietHoa(id);
            printf("Mat khau      : ");
            if (!nhapTu(pass, 20)) continue;

            int idx = timNV(id);
            if (idx != -1 && strcmp(dsNV[idx].pass, pass) == 0) {
                strcpy(userLogin, id);
                int ca = getCa(), thu = getThu();
                if (strcmp(lichTruc[thu][ca], id) == 0) {
                    gioVaoCa = time(NULL);
                    printf("=> Xin chao %s! Ban dang truc DUNG CA (Bat dau tinh gio cong).\n", dsNV[idx].ten);
                } else {
                    gioVaoCa = 0;
                    printf("=> Xin chao %s! Ban dang truc TRAI CA (Khong tinh gio cong).\n", dsNV[idx].ten);
                }
                tamDung();
                return 2;
            }
            printf("[LOI] Sai ma nhan vien hoac mat khau!\n");
        } else {
            printf("[LOI] Lua chon khong hop le!\n");
        }
    }
}

void dangXuat(int role) {
    if (role == 2 && gioVaoCa > 0) {
        int idx = timNV(userLogin);
        if (idx != -1) {
            double giay = difftime(time(NULL), gioVaoCa);
            if (giay < 1) giay = 1;
            double gio = giay / 3600.0;
            dsNV[idx].tongGioLam += gio;
            luuData();
            printf("=> Da chot ca: +%.3f gio (%.0f giay) cho %s.\n", gio, giay, dsNV[idx].ten);
        }
    }
    gioVaoCa = 0;
    printf("Da dang xuat tai khoan.\n");
}
