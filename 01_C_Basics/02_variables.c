/*
 * =============================================================================
 *  BÀI 2: BIẾN, KIỂU DỮ LIỆU & HẰNG SỐ
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Hiểu các kiểu dữ liệu cơ bản trong C
 *     - Khai báo biến, gán giá trị
 *     - Hằng số (const, #define)
 *     - sizeof() — kích thước kiểu dữ liệu
 *     - Phạm vi biến (scope)
 *     - Nhập dữ liệu với scanf()
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 02_variables.c -o 02_variables
 *
 * =============================================================================
 */

#include <stdio.h>
#include <limits.h>   // Chứa INT_MAX, INT_MIN, CHAR_MAX, ...
#include <float.h>    // Chứa FLT_MAX, FLT_MIN, DBL_MAX, ...
#include <stdbool.h>  // Chứa kiểu bool (C99+)

int main(void) {
    printf("=== BAI 2: BIEN, KIEU DU LIEU & HANG SO ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. CÁC KIỂU DỮ LIỆU CƠ BẢN
    // ─────────────────────────────────────────────────────────────────────
    /*
     * Kiểu dữ liệu xác định:
     *   - Kích thước bộ nhớ (bytes)
     *   - Phạm vi giá trị
     *   - Các phép toán được phép
     *
     * Bảng kiểu dữ liệu cơ bản:
     * ┌───────────────────┬────────┬───────────────────────────────────┐
     * │ Kiểu              │ Bytes  │ Phạm vi                          │
     * ├───────────────────┼────────┼───────────────────────────────────┤
     * │ char              │ 1      │ -128 đến 127                     │
     * │ unsigned char     │ 1      │ 0 đến 255                        │
     * │ short             │ 2      │ -32,768 đến 32,767               │
     * │ int               │ 4      │ ~-2.1 tỷ đến ~2.1 tỷ            │
     * │ unsigned int      │ 4      │ 0 đến ~4.2 tỷ                   │
     * │ long              │ 4/8    │ Phụ thuộc hệ thống               │
     * │ long long         │ 8      │ ~-9.2×10^18 đến ~9.2×10^18      │
     * │ float             │ 4      │ ~3.4×10^38 (6-7 chữ số có nghĩa)│
     * │ double            │ 8      │ ~1.7×10^308 (15-16 chữ số)      │
     * │ long double       │ 12/16  │ Phụ thuộc hệ thống               │
     * └───────────────────┴────────┴───────────────────────────────────┘
     */

    // ─── 1.1 Kiểu số nguyên ─────────────────────────────────────────────
    printf("--- 1. KIEU SO NGUYEN ---\n");

    char            ky_tu    = 'A';          // 1 byte — lưu 1 ký tự ASCII
    short           so_nho   = 1000;         // 2 bytes
    int             so_nguyen = 42;          // 4 bytes — dùng phổ biến nhất
    long            so_lon   = 100000L;      // 4 hoặc 8 bytes (hậu tố L)
    long long       so_rat_lon = 9999999999LL; // 8 bytes (hậu tố LL)
    unsigned int    so_duong = 4000000000U;  // 4 bytes, chỉ số dương

    printf("  char:          '%c' (ASCII: %d, Size: %zu bytes)\n", ky_tu, ky_tu, sizeof(ky_tu));
    printf("  short:         %hd (Size: %zu bytes)\n", so_nho, sizeof(so_nho));
    printf("  int:           %d (Size: %zu bytes)\n", so_nguyen, sizeof(so_nguyen));
    printf("  long:          %ld (Size: %zu bytes)\n", so_lon, sizeof(so_lon));
    printf("  long long:     %lld (Size: %zu bytes)\n", so_rat_lon, sizeof(so_rat_lon));
    printf("  unsigned int:  %u (Size: %zu bytes)\n\n", so_duong, sizeof(so_duong));

    // ─── 1.2 Kiểu số thực ──────────────────────────────────────────────
    printf("--- 2. KIEU SO THUC ---\n");

    float       so_thuc_f = 3.14f;          // 4 bytes (hậu tố f)
    double      so_thuc_d = 3.141592653589; // 8 bytes — dùng phổ biến
    long double so_thuc_ld = 3.14159265358979323846L; // 12-16 bytes

    printf("  float:       %.7f (Size: %zu bytes)\n", so_thuc_f, sizeof(so_thuc_f));
    printf("  double:      %.15f (Size: %zu bytes)\n", so_thuc_d, sizeof(so_thuc_d));
    printf("  long double: %.18Lf (Size: %zu bytes)\n\n", so_thuc_ld, sizeof(so_thuc_ld));

    // ─── 1.3 Kiểu Boolean (C99+) ───────────────────────────────────────
    printf("--- 3. KIEU BOOLEAN ---\n");

    bool dung = true;   // 1 (true)
    bool sai  = false;  // 0 (false)

    printf("  true  = %d\n", dung);
    printf("  false = %d\n", sai);
    printf("  Size of bool: %zu byte\n\n", sizeof(bool));

    // ─────────────────────────────────────────────────────────────────────
    // 2. SIZEOF — KÍCH THƯỚC KIỂU DỮ LIỆU
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. SIZEOF TONG HOP ---\n");
    printf("  sizeof(char)        = %zu bytes\n", sizeof(char));
    printf("  sizeof(short)       = %zu bytes\n", sizeof(short));
    printf("  sizeof(int)         = %zu bytes\n", sizeof(int));
    printf("  sizeof(long)        = %zu bytes\n", sizeof(long));
    printf("  sizeof(long long)   = %zu bytes\n", sizeof(long long));
    printf("  sizeof(float)       = %zu bytes\n", sizeof(float));
    printf("  sizeof(double)      = %zu bytes\n", sizeof(double));
    printf("  sizeof(long double) = %zu bytes\n\n", sizeof(long double));

    // ─────────────────────────────────────────────────────────────────────
    // 3. GIỚI HẠN CỦA KIỂU DỮ LIỆU
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 5. GIOI HAN KIEU DU LIEU ---\n");
    printf("  INT_MIN    = %d\n", INT_MIN);
    printf("  INT_MAX    = %d\n", INT_MAX);
    printf("  UINT_MAX   = %u\n", UINT_MAX);
    printf("  LLONG_MAX  = %lld\n", LLONG_MAX);
    printf("  FLT_MAX    = %e\n", FLT_MAX);
    printf("  DBL_MAX    = %e\n\n", DBL_MAX);

    // ─────────────────────────────────────────────────────────────────────
    // 4. HẰNG SỐ (CONSTANTS)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 6. HANG SO ---\n");

    // Cách 1: Dùng const (khuyến khích — có kiểu dữ liệu, an toàn hơn)
    const double PI = 3.14159265358979;
    const int MAX_STUDENTS = 100;

    // Cách 2: Dùng #define (preprocessor — không có kiểu, thay thế text)
    // #define PI 3.14159  // Đặt ở đầu file, ngoài hàm main
    // #define MAX 100

    printf("  PI = %.10f\n", PI);
    printf("  MAX_STUDENTS = %d\n\n", MAX_STUDENTS);

    // PI = 3.0;  // ❌ LỖI! Không thể thay đổi hằng số

    // ─────────────────────────────────────────────────────────────────────
    // 5. KHAI BÁO NHIỀU BIẾN
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 7. KHAI BAO NHIEU BIEN ---\n");

    // Khai báo nhiều biến cùng kiểu
    int a = 1, b = 2, c = 3;
    printf("  a=%d, b=%d, c=%d\n", a, b, c);

    // Khai báo & khởi tạo sau
    int x;
    x = 10;  // Gán giá trị sau khai báo

    // ⚠️ CHÚ Ý: Biến chưa khởi tạo có giá trị RACS (garbage)!
    int bien_chua_khoi_tao;
    printf("  Bien chua khoi tao (garbage): %d\n\n", bien_chua_khoi_tao);
    (void)x;  // Tránh warning unused variable

    // ─────────────────────────────────────────────────────────────────────
    // 6. NHẬP DỮ LIỆU VỚI scanf()
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 8. NHAP DU LIEU VOI scanf() ---\n");

    /*
     * scanf() đọc dữ liệu từ bàn phím
     * Cú pháp: scanf("format", &bien);
     * ⚠️ PHẢI có dấu & trước tên biến (trừ chuỗi/mảng)
     *
     * Format specifiers cho scanf():
     *   %d   = đọc int
     *   %f   = đọc float
     *   %lf  = đọc double
     *   %c   = đọc char
     *   %s   = đọc chuỗi (dừng ở khoảng trắng)
     *   %[^\n] = đọc cả dòng (đến khi gặp Enter)
     */

    int tuoi;
    float diem;

    printf("  Nhap tuoi cua ban: ");
    scanf("%d", &tuoi);   // &tuoi = địa chỉ của biến tuoi

    printf("  Nhap diem TB: ");
    scanf("%f", &diem);

    printf("\n  => Tuoi: %d, Diem TB: %.2f\n", tuoi, diem);

    // Đọc nhiều giá trị cùng lúc
    int ngay, thang, nam;
    printf("\n  Nhap ngay thang nam (dd mm yyyy): ");
    scanf("%d %d %d", &ngay, &thang, &nam);
    printf("  => Ngay sinh: %02d/%02d/%d\n", ngay, thang, nam);

    // ─────────────────────────────────────────────────────────────────────
    // 7. ÉP KIỂU (TYPE CASTING)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 9. EP KIEU (TYPE CASTING) ---\n");

    // Ép kiểu ngầm định (implicit) — tự động
    int   i = 42;
    float f = i;      // int → float (tự động, không mất dữ liệu)
    printf("  Implicit: int %d -> float %.1f\n", i, f);

    // Ép kiểu tường minh (explicit) — thủ công
    float pi = 3.99f;
    int   pi_int = (int)pi;  // Cắt phần thập phân, KHÔNG làm tròn!
    printf("  Explicit: float %.2f -> int %d (cat phan thap phan)\n", pi, pi_int);

    // ⚠️ CẨN THẬN: Chia số nguyên
    int   p = 7, q = 2;
    printf("  7 / 2 (int)   = %d (mat phan du!)\n", p / q);
    printf("  7 / 2 (float) = %.2f (ep kieu truoc)\n", (float)p / q);
    printf("  7 %% 2 (mod)   = %d (lay phan du)\n\n", p % q);

    // ─────────────────────────────────────────────────────────────────────
    // 8. PHẠM VI BIẾN (VARIABLE SCOPE)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 10. PHAM VI BIEN (SCOPE) ---\n");

    int bien_ngoai = 100;  // Phạm vi: từ đây đến hết main()

    {
        // Block scope — biến chỉ tồn tại trong { }
        int bien_trong = 200;
        printf("  Trong block: bien_ngoai=%d, bien_trong=%d\n",
               bien_ngoai, bien_trong);

        bien_ngoai = 999;  // Có thể truy cập biến ngoài
    }
    // bien_trong không tồn tại ở đây nữa!
    // printf("%d", bien_trong);  // ❌ LỖI BIÊN DỊCH

    printf("  Ngoai block: bien_ngoai=%d\n", bien_ngoai);

    printf("\n=== KET THUC BAI 2 ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 2:
 * =============================================================================
 *
 *  1. C có các kiểu dữ liệu: char, short, int, long, float, double, bool
 *  2. sizeof() cho biết kích thước (bytes) của kiểu/biến
 *  3. Hằng số: dùng const (ưu tiên) hoặc #define
 *  4. scanf() để nhập dữ liệu, CẦN dấu & trước biến
 *  5. Ép kiểu: implicit (tự động) và explicit ((type)value)
 *  6. Biến có phạm vi (scope) trong { } chứa nó
 *  7. LUÔN khởi tạo biến trước khi sử dụng!
 *
 *  🏋️ BÀI TẬP:
 *  1. Viết chương trình nhập bán kính, tính diện tích & chu vi hình tròn
 *  2. Nhập nhiệt độ °C, chuyển sang °F (công thức: F = C * 9/5 + 32)
 *  3. Nhập 3 số, tính trung bình cộng (chú ý ép kiểu!)
 *
 * =============================================================================
 */
