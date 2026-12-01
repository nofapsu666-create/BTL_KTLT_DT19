# Hệ thống Quản lý Bãi đỗ xe Thông minh (Nhóm 16 - Đề tài 19)

Bài tập lớn môn **Kỹ thuật lập trình** (Ngôn ngữ C chuẩn C99), xây dựng hệ thống quản lý bãi đỗ xe ô tô và xe máy theo thời gian thực, hỗ trợ phân quyền Admin / Bảo vệ, điều phối chỗ đỗ tối ưu bằng thuật toán BFS và lưu trữ dữ liệu bền vững.

## 1. Cấu trúc thư mục dự án

```text
QuanLyBaiDoXe-Nhom16-DT19/
├── main.c          # Điểm vào chương trình, vòng lặp menu chính theo phân quyền
├── config.h        # Khai báo hằng số, struct, enum, biến toàn cục (extern) & hàm tiện ích
├── config.c        # Xử lý nhập liệu an toàn, quản lý thời gian & đọc/ghi file data.txt, baocao_lichsu.txt
├── baixe.h         # Khai báo nghiệp vụ bãi xe & thuật toán BFS
├── baixe.c         # Kiểm tra biển số VN, tìm chỗ trống gần cổng (BFS), nhận xe, trả xe, tra cứu
├── quantri.h       # Khai báo chức năng quản trị & tài khoản
├── quantri.c       # Thống kê doanh thu, bảng giá, khuyến mãi, quản lý nhân sự, phân ca, tính lương
└── README.md       # Tài liệu hướng dẫn cài đặt và sử dụng
```

## 2. Hướng dẫn biên dịch & chạy chương trình

### Cách 1: Sử dụng Dev-C++ (Khuyên dùng)
1. Mở Dev-C++, chọn **File $\rightarrow$ New $\rightarrow$ Project...**
2. Chọn **Console Application**, chọn ngôn ngữ **C Project**, đặt tên dự án (VD: `QuanLyBaiDoXe`) và lưu vào thư mục chứa 7 file mã nguồn ở trên.
3. Xóa file `main.c` mặc định do Dev-C++ tự sinh, sau đó bấm chuột phải vào tên Project ở cột bên trái $\rightarrow$ **Add to Project** $\rightarrow$ chọn toàn bộ 7 file (`main.c`, `config.h`, `config.c`, `baixe.h`, `baixe.c`, `quantri.h`, `quantri.c`).
4. Nhấn **F11** (Compile & Run) để biên dịch và chạy.

### Cách 2: Biên dịch bằng dòng lệnh GCC (Terminal / VS Code)
```bash
gcc -std=c99 -Wall -Wextra main.c config.c baixe.c quantri.c -o baidoxe -lm
./baidoxe
```

## 3. Hướng dẫn sử dụng nhanh

### Tài khoản mặc định
* **Quản trị viên (Admin):** Chọn `1` $\rightarrow$ Mật khẩu: `1234`
* **Nhân viên Bảo vệ:** Chọn `2` $\rightarrow$ Mã NV: `NV01` hoặc `NV02` (không phân biệt hoa/thường) $\rightarrow$ Mật khẩu: `1234`

> **Lưu ý quan trọng:** Luôn kết thúc phiên làm việc bằng cách chọn **`0. Đăng xuất` $\rightarrow$ `0. Thoát chương trình`** (không bấm dấu `X` tắt ngang cửa sổ console) để hệ thống chốt giờ công ca trực và đồng bộ đầy đủ dữ liệu ra file.

### Chức năng chính
* **Chức năng chung (Admin & Bảo vệ):**
  * `1. Nhận xe vào bãi`: Quét mã thẻ, chọn loại xe (`1` Xe máy / `2` Ô tô), nhập biển số chuẩn Việt Nam (VD: `29A-123.45`). Hệ thống tự động tìm ô trống gần cổng nhất bằng thuật toán BFS.
  * `2. Trả xe & Tính phí`: Nhập mã thẻ **hoặc** biển số xe, áp dụng mã giảm giá nếu có (sẵn `GIAM20` giảm 20%, `VIP50` giảm 50%), xuất hóa đơn và cộng doanh thu.
  * `3. Sơ đồ bãi đỗ & Tra cứu vị trí`: Hiển thị trực quan ô trống `[.]` / đã đỗ `[X]` (Khu Ô tô 4x5 = 20 chỗ, Khu Xe máy 5x6 = 30 chỗ) và tìm nhanh tọa độ xe đang gửi.
* **Chức năng quản trị (Chỉ Admin):**
  * `4. Doanh thu, Lịch sử & Xuất báo cáo (.txt)`: Xem tổng doanh thu, danh sách xe đang đỗ, lịch sử xe đã trả và xuất file báo cáo bảng biểu `baocao_lichsu.txt`.
  * `5. Bảng giá & Mã giảm giá`: Cập nhật đơn giá theo giờ (mặc định Xe máy `5.000đ/h`, Ô tô `10.000đ/h`), thêm hoặc xóa mã khuyến mãi.
  * `6. Quản lý nhân sự (Bảo vệ)`: Xem, thêm mới (nhập lương `0` nếu thử việc), sửa thông tin, cấp lại mật khẩu và xóa nhân viên.
  * `7. Phân ca trực tuần`: Xếp lịch trực 7 ngày (Thứ 2 $\rightarrow$ Chủ Nhật) với 3 ca (`0`: Sáng 06h–14h, `1`: Chiều 14h–22h, `2`: Đêm 22h–06h; nhập `NONE` để xóa ca).
  * `8. Tính lương thời gian thực`: Tính lương tự động dựa trên tổng thời gian làm việc thực tế đúng ca phân công và hỗ trợ chốt/reset kỳ lương mới.

## 4. Các kỹ thuật áp dụng
* **Lập trình mô-đun đa tệp (`.h` / `.c`):** Tách biệt rõ ràng tầng cấu hình/dữ liệu (`config`), tầng nghiệp vụ bãi đỗ (`baixe`), tầng quản trị (`quantri`) và tầng điều khiển (`main`), có sử dụng Include Guard (`#ifndef ... #define ... #endif`) và từ khóa `extern` đúng chuẩn C99.
* **Thuật toán tìm kiếm theo chiều rộng (BFS):** Quét từ cửa vào `(Hàng 1, Cột 1)` để cấp phát vị trí đỗ tối ưu gần cổng nhất.
* **Xử lý thời gian thực (`<time.h>`):** Tính cước gửi xe và chấm công bảo vệ chính xác từng giây; tự động đối chiếu ca trực hiện tại khi bảo vệ đăng nhập.
* **Lưu trữ bền vững 2 lớp:** Tự động đồng bộ dữ liệu cấu hình vào `data.txt` (khôi phục nguyên trạng ở phiên chạy sau) và tự động xuất báo cáo đọc trực tiếp ra `baocao_lichsu.txt`.
