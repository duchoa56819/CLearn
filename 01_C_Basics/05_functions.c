/*
 * =============================================================================
 *  BÀI 5: HÀM (FUNCTIONS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Khai báo, định nghĩa, gọi hàm
 *     - Tham số (parameters) và đối số (arguments)
 *     - Giá trị trả về (return value)
 *     - Truyền tham trị (pass by value) vs tham chiếu (pass by reference)
 *     - Đệ quy (recursion)
 *     - Biến static, extern, register
 *     - Prototype (khai báo trước)
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 05_functions.c -o 05_functions
 *
 * =============================================================================
 */

#include <stdio.h>

// ─────────────────────────────────────────────────────────────────────────────
// FUNCTION PROTOTYPES (Khai báo trước)
// ─────────────────────────────────────────────────────────────────────────────
/*
 * Prototype = khai báo hàm TRƯỚC main(), định nghĩa SAU main()
 * Giúp compiler biết hàm tồn tại trước khi nó được gọi
 * Cú pháp: kieu_tra_ve ten_ham(kieu_tham_so1, kieu_tham_so2, ...);
 */

void chao_mung(void);                           // Không nhận, không trả
int cong(int a, int b);                         // Nhận 2 int, trả int
double tinh_dien_tich_tron(double ban_kinh);     // Nhận double, trả double
void in_mang(const int arr[], int size);         // Nhận mảng
void swap_by_pointer(int *a, int *b);            // Truyền tham chiếu
int giai_thua(int n);                            // Đệ quy
int fibonacci(int n);                            // Đệ quy
void dem_goi_ham(void);                          // Biến static
void hanoi(int n, char from, char to, char aux); // Tháp Hà Nội

// ─────────────────────────────────────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────────────────────────────────────
int main(void) {
    printf("=== BAI 5: HAM (FUNCTIONS) ===\n\n");

    // ─── 1. Gọi hàm đơn giản ────────────────────────────────────────────
    printf("--- 1. HAM CO BAN ---\n");
    chao_mung();  // Gọi hàm không tham số, không trả về

    // ─── 2. Hàm có tham số và giá trị trả về ────────────────────────────
    printf("\n--- 2. THAM SO & GIA TRI TRA VE ---\n");

    int tong = cong(10, 20);
    printf("  cong(10, 20) = %d\n", tong);

    double dt = tinh_dien_tich_tron(5.0);
    printf("  Dien tich hinh tron (r=5): %.4f\n", dt);

    // ─── 3. Truyền tham trị vs tham chiếu ───────────────────────────────
    printf("\n--- 3. THAM TRI vs THAM CHIEU ---\n");

    /*
     * TRUYỀN THAM TRỊ (Pass by Value):
     *   - Hàm nhận BẢN SAO của biến
     *   - Thay đổi trong hàm KHÔNG ảnh hưởng biến gốc
     *
     * TRUYỀN THAM CHIẾU (Pass by Reference — dùng con trỏ):
     *   - Hàm nhận ĐỊA CHỈ của biến
     *   - Thay đổi trong hàm CÓ ảnh hưởng biến gốc
     */

    // Tham trị — KHÔNG đổi
    int x = 10, y = 20;
    printf("  Truoc swap (tham tri): x=%d, y=%d\n", x, y);
    // Nếu gọi swap(x, y) bình thường → KHÔNG đổi (vì là bản sao)

    // Tham chiếu — CÓ đổi
    swap_by_pointer(&x, &y);  // Truyền ĐỊA CHỈ
    printf("  Sau swap (tham chieu): x=%d, y=%d\n", x, y);

    // ─── 4. Truyền mảng vào hàm ─────────────────────────────────────────
    printf("\n--- 4. TRUYEN MANG VAO HAM ---\n");

    /*
     * Mảng luôn được truyền theo THAM CHIẾU (thực chất là con trỏ)
     * ⚠️ Hàm KHÔNG biết kích thước mảng → phải truyền size riêng
     * Dùng const nếu hàm không sửa mảng (bảo vệ dữ liệu)
     */
    int arr[] = {10, 20, 30, 40, 50};
    int size = sizeof(arr) / sizeof(arr[0]);
    in_mang(arr, size);

    // ─── 5. Đệ quy (Recursion) ──────────────────────────────────────────
    printf("\n--- 5. DE QUY (RECURSION) ---\n");

    /*
     * Đệ quy = hàm gọi chính nó
     * Cần có: 1. Base case (điều kiện dừng)
     *         2. Recursive case (gọi lại với input nhỏ hơn)
     *
     * ⚠️ Không có base case → Stack Overflow!
     */

    printf("  5! = %d\n", giai_thua(5));
    printf("  10! = %d\n", giai_thua(10));

    printf("  Fibonacci(10) = %d\n", fibonacci(10));
    printf("  Day Fibonacci: ");
    for (int i = 0; i <= 10; i++) {
        printf("%d ", fibonacci(i));
    }
    printf("\n");

    // Tháp Hà Nội
    printf("\n  Thap Ha Noi (3 dia):\n");
    hanoi(3, 'A', 'C', 'B');

    // ─── 6. Biến Static trong hàm ───────────────────────────────────────
    printf("\n--- 6. BIEN STATIC ---\n");

    /*
     * static int x = 0;
     * - Chỉ khởi tạo 1 LẦN
     * - GIỮ GIÁ TRỊ giữa các lần gọi hàm
     * - Phạm vi vẫn trong hàm
     */
    for (int i = 0; i < 5; i++) {
        dem_goi_ham();
    }

    // ─── 7. Hàm với nhiều giá trị trả về (dùng con trỏ) ────────────────
    printf("\n--- 7. TRA VE NHIEU GIA TRI ---\n");

    /*
     * C không hỗ trợ trả về nhiều giá trị trực tiếp
     * Giải pháp: Dùng con trỏ hoặc struct
     */
    int min_val, max_val;
    int data[] = {4, 2, 9, 1, 7, 3, 8};
    int data_size = sizeof(data) / sizeof(data[0]);

    // Tìm min và max cùng lúc
    min_val = max_val = data[0];
    for (int i = 1; i < data_size; i++) {
        if (data[i] < min_val) min_val = data[i];
        if (data[i] > max_val) max_val = data[i];
    }
    printf("  Mang: ");
    in_mang(data, data_size);
    printf("  Min = %d, Max = %d\n", min_val, max_val);

    printf("\n=== KET THUC BAI 5 ===\n");
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// ĐỊNH NGHĨA CÁC HÀM (Function Definitions)
// ─────────────────────────────────────────────────────────────────────────────

// Hàm không tham số, không trả về
void chao_mung(void) {
    printf("  Xin chao! Day la ham chao_mung()\n");
    printf("  void = khong tra ve gi ca\n");
    // Không cần return (hoặc dùng return; không có giá trị)
}

// Hàm cộng 2 số
int cong(int a, int b) {
    return a + b;  // Trả về kết quả
}

// Hàm tính diện tích hình tròn
double tinh_dien_tich_tron(double ban_kinh) {
    const double PI = 3.14159265358979;
    return PI * ban_kinh * ban_kinh;
}

// In mảng — dùng const để bảo vệ dữ liệu
void in_mang(const int arr[], int size) {
    printf("  [");
    for (int i = 0; i < size; i++) {
        printf("%d", arr[i]);
        if (i < size - 1) printf(", ");
    }
    printf("]\n");
}

// Swap dùng con trỏ (pass by reference)
void swap_by_pointer(int *a, int *b) {
    int temp = *a;  // Lấy giá trị tại địa chỉ a
    *a = *b;        // Gán giá trị tại b vào a
    *b = temp;      // Gán temp vào b
}

// Đệ quy — Giai thừa
int giai_thua(int n) {
    // Base case
    if (n <= 1) return 1;

    // Recursive case: n! = n * (n-1)!
    return n * giai_thua(n - 1);

    /*
     * Ví dụ: giai_thua(4)
     *   = 4 * giai_thua(3)
     *   = 4 * 3 * giai_thua(2)
     *   = 4 * 3 * 2 * giai_thua(1)
     *   = 4 * 3 * 2 * 1
     *   = 24
     */
}

// Đệ quy — Fibonacci
int fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);

    /*
     * ⚠️ ĐỘ PHỨC TẠP: O(2^n) — RẤT CHẬM!
     * Mỗi lần gọi tạo 2 nhánh → tăng theo hàm mũ
     * Giải pháp tối ưu: Dynamic Programming (sẽ học sau)
     */
}

// Biến static — giữ giá trị giữa các lần gọi
void dem_goi_ham(void) {
    static int count = 0;  // Chỉ khởi tạo 1 lần!
    count++;
    printf("  Ham duoc goi lan thu: %d\n", count);
}

// Đệ quy — Tháp Hà Nội
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        printf("    Chuyen dia 1 tu %c -> %c\n", from, to);
        return;
    }
    hanoi(n - 1, from, aux, to);    // Chuyển n-1 đĩa từ from → aux
    printf("    Chuyen dia %d tu %c -> %c\n", n, from, to);
    hanoi(n - 1, aux, to, from);    // Chuyển n-1 đĩa từ aux → to
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 5:
 * =============================================================================
 *
 *  1. Hàm = khối code có tên, thực hiện 1 nhiệm vụ cụ thể
 *  2. Prototype khai báo trước main(), định nghĩa sau main()
 *  3. Truyền tham trị: hàm nhận bản sao, KHÔNG đổi biến gốc
 *  4. Truyền tham chiếu: dùng con trỏ (&, *), CÓ đổi biến gốc
 *  5. Mảng luôn truyền theo tham chiếu (con trỏ)
 *  6. Đệ quy: hàm gọi chính nó, PHẢI có base case
 *  7. static: biến giữ giá trị giữa các lần gọi hàm
 *
 *  🏋️ BÀI TẬP:
 *  1. Viết hàm tìm UCLN của 2 số (thuật toán Euclid)
 *  2. Viết hàm kiểm tra số nguyên tố
 *  3. Viết hàm đệ quy tính a^n (lũy thừa)
 *  4. Viết hàm đệ quy đếm chữ số của một số nguyên
 *
 * =============================================================================
 */
