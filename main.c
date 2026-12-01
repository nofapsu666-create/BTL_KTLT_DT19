/* BTL Ky thuat lap trinh - De tai 19 - Nhom 16
 * He thong Quan ly Bai do xe O to & Xe may Thong minh (Chuan C99)
 * Cau truc da tep tin: config.h/c, baixe.h/c, quantri.h/c, main.c
 */
#include "config.h"
#include "baixe.h"
#include "quantri.h"

void tuDongLuuKhiThoat(void) {
    luuData();
}

int main(void) {
    docData();
    luuData();
    atexit(tuDongLuuKhiThoat);
    while (1) {
        int role = dangNhap(), chon;
        do {
            inTieuDe(role == 1 ? "MENU CHINH - QUAN TRI VIEN (ADMIN)" : "MENU CHINH - NHAN VIEN BAO VE");
            printf("  Tai khoan dang nhap: %s\n", userLogin);
            inDuongKe();
            printf("  1. Nhan xe vao bai\n");
            printf("  2. Tra xe & Tinh phi\n");
            printf("  3. So do bai do & Tra cuu vi tri xe\n");
            if (role == 1) {
                printf("  4. Doanh thu, Lich su & Xuat bao cao (.txt)\n");
                printf("  5. Bang gia & Ma giam gia\n");
                printf("  6. Quan ly nhan su (Bao ve)\n");
                printf("  7. Phan ca truc tuan\n");
                printf("  8. Tinh luong thoi gian thuc\n");
                printf("  9. Doi mat khau\n");
            } else {
                printf("  4. Doi mat khau\n");
            }
            printf("  0. Dang xuat (Doi tai khoan)\n");
            inDuongKe();
            printf("Nhap lua chon: ");
            if (!nhapSoNguyen(&chon)) chon = -1;

            if (role == 1) {
                if (chon == 1) xeVao();
                else if (chon == 2) xeRa();
                else if (chon == 3) inSoDoVaTraCuu();
                else if (chon == 4) thongKeVaLichSu();
                else if (chon == 5) suaGiaVaKhuyenMai();
                else if (chon == 6) quanLyNV();
                else if (chon == 7) quanLyCa();
                else if (chon == 8) tinhLuong();
                else if (chon == 9) doiMatKhau(role);
                else if (chon == 0) dangXuat(role);
                else printf("[LOI] Lua chon khong hop le!\n");
            } else {
                if (chon == 1) xeVao();
                else if (chon == 2) xeRa();
                else if (chon == 3) inSoDoVaTraCuu();
                else if (chon == 4) doiMatKhau(role);
                else if (chon == 0) dangXuat(role);
                else printf("[LOI] Lua chon khong hop le!\n");
            }
        } while (chon != 0);
    }
    return 0;
}
