/*
 * =============================================================================
 *  BÀI 4: CON TRỎ HÀM (FUNCTION POINTERS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Khai báo và sử dụng con trỏ hàm
 *     - Callback functions
 *     - Mảng con trỏ hàm
 *     - Ứng dụng: qsort(), strategy pattern
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 04_function_pointers.c -o 04_func_ptr
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ─── Các hàm ví dụ ──────────────────────────────────────────────────────
int cong(int a, int b) { return a + b; }
int tru(int a, int b)  { return a - b; }
int nhan(int a, int b) { return a * b; }
int chia(int a, int b) { return b != 0 ? a / b : 0; }

// Hàm bình phương và lập phương
double binh_phuong(double x) { return x * x; }
double lap_phuong(double x) { return x * x * x; }
double can_bac_hai(double x) { return x >= 0 ? x * 0.5 : 0; } // Gần đúng

// Hàm so sánh cho qsort
int so_sanh_tang(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int so_sanh_giam(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

int so_sanh_chuoi(const void *a, const void *b) {
    return strcmp(*(const char**)a, *(const char**)b);
}

// Callback: Apply function đến mỗi phần tử mảng
void apply_to_array(int arr[], int n, int (*func)(int)) {
    for (int i = 0; i < n; i++) {
        arr[i] = func(arr[i]);
    }
}

int gap_doi(int x) { return x * 2; }
int binh_phuong_int(int x) { return x * x; }
int tang_mot(int x) { return x + 1; }

// Callback: Filter
int is_even(int x) { return x % 2 == 0; }
int is_positive(int x) { return x > 0; }

int filter(const int arr[], int n, int result[], int (*predicate)(int)) {
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (predicate(arr[i])) {
            result[count++] = arr[i];
        }
    }
    return count;
}

// In mảng
void in_mang(const int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d%s", arr[i], i < n - 1 ? ", " : "");
    }
    printf("]");
}

int main(void) {
    printf("=== CON TRO HAM (FUNCTION POINTERS) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. KHAI BÁO CON TRỎ HÀM
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. KHAI BAO CON TRO HAM ---\n");

    /*
     * Cú pháp: kieu_tra_ve (*ten_con_tro)(kieu_tham_so, ...);
     *
     * Ví dụ:
     *   int (*fp)(int, int);  → con trỏ đến hàm nhận 2 int, trả về int
     *
     * ⚠️ Ngoặc () quanh *fp RẤT QUAN TRỌNG!
     *   int (*fp)(int, int)  → con trỏ hàm ✅
     *   int *fp(int, int)    → hàm trả về int* ❌ (khác hoàn toàn!)
     *
     * Tên hàm = con trỏ đến hàm (tương tự tên mảng = con trỏ)
     *   cong ≡ &cong
     */

    // Khai báo con trỏ hàm
    int (*phep_tinh)(int, int);

    // Gán con trỏ hàm
    phep_tinh = cong;      // Hoặc: phep_tinh = &cong;

    // Gọi hàm qua con trỏ
    int ket_qua = phep_tinh(10, 5);    // Hoặc: (*phep_tinh)(10, 5);
    printf("  phep_tinh = cong => phep_tinh(10, 5) = %d\n", ket_qua);

    phep_tinh = tru;
    printf("  phep_tinh = tru  => phep_tinh(10, 5) = %d\n", phep_tinh(10, 5));

    phep_tinh = nhan;
    printf("  phep_tinh = nhan => phep_tinh(10, 5) = %d\n", phep_tinh(10, 5));

    // ─────────────────────────────────────────────────────────────────────
    // 2. MẢNG CON TRỎ HÀM
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 2. MANG CON TRO HAM ---\n");

    /*
     * Mảng con trỏ hàm: gom nhiều hàm cùng signature vào 1 mảng
     * Rất hữu ích cho menu, calculator, command dispatch
     */

    int (*operations[])(int, int) = {cong, tru, nhan, chia};
    const char *op_names[] = {"Cong", "Tru", "Nhan", "Chia"};
    const char op_signs[] = {'+', '-', '*', '/'};

    int a = 20, b = 4;
    printf("  Calculator: a=%d, b=%d\n", a, b);

    for (int i = 0; i < 4; i++) {
        printf("    %s: %d %c %d = %d\n",
               op_names[i], a, op_signs[i], b, operations[i](a, b));
    }

    // ─────────────────────────────────────────────────────────────────────
    // 3. CALLBACK FUNCTIONS
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 3. CALLBACK FUNCTIONS ---\n");

    /*
     * Callback = truyền hàm như tham số cho hàm khác
     * → Hàm gọi lại (callback) được thực thi bên trong hàm nhận
     * → Cho phép tùy chỉnh hành vi mà không sửa code gốc
     */

    // Apply function đến mảng
    int data[] = {1, 2, 3, 4, 5};
    int n = 5;

    printf("  Ban dau: ");
    in_mang(data, n);

    apply_to_array(data, n, gap_doi);
    printf("\n  Sau gap_doi: ");
    in_mang(data, n);

    apply_to_array(data, n, tang_mot);
    printf("\n  Sau tang_mot: ");
    in_mang(data, n);

    // Filter — lọc phần tử
    printf("\n\n  --- Filter ---\n");
    int mixed[] = {-3, 7, -1, 4, 0, 8, -2, 6, 3, -5};
    int mixed_n = 10;
    int result[10];

    printf("  Mang goc: ");
    in_mang(mixed, mixed_n);

    int count = filter(mixed, mixed_n, result, is_even);
    printf("\n  So chan:   ");
    in_mang(result, count);

    count = filter(mixed, mixed_n, result, is_positive);
    printf("\n  So duong:  ");
    in_mang(result, count);

    // ─────────────────────────────────────────────────────────────────────
    // 4. qsort() — SẮP XẾP VỚI CALLBACK
    // ─────────────────────────────────────────────────────────────────────
    printf("\n\n--- 4. qsort() VOI CALLBACK ---\n");

    /*
     * void qsort(void *base, size_t nmemb, size_t size,
     *            int (*compar)(const void*, const void*));
     *
     * - base:    con trỏ đến mảng
     * - nmemb:   số phần tử
     * - size:    kích thước mỗi phần tử
     * - compar:  hàm so sánh (callback)
     *            Trả < 0: a trước b
     *            Trả = 0: bằng nhau
     *            Trả > 0: a sau b
     */

    // Sắp xếp mảng int
    int nums[] = {42, 17, 93, 5, 28, 71, 36};
    int nums_n = sizeof(nums) / sizeof(nums[0]);

    printf("  Truoc: ");
    in_mang(nums, nums_n);

    qsort(nums, nums_n, sizeof(int), so_sanh_tang);
    printf("\n  Tang:  ");
    in_mang(nums, nums_n);

    qsort(nums, nums_n, sizeof(int), so_sanh_giam);
    printf("\n  Giam:  ");
    in_mang(nums, nums_n);

    // Sắp xếp mảng chuỗi
    const char *names[] = {"Eve", "Alice", "Charlie", "Bob", "Diana"};
    int names_n = 5;

    printf("\n\n  Chuoi truoc: ");
    for (int i = 0; i < names_n; i++) printf("%s ", names[i]);

    qsort(names, names_n, sizeof(char*), so_sanh_chuoi);

    printf("\n  Chuoi sau:   ");
    for (int i = 0; i < names_n; i++) printf("%s ", names[i]);

    // ─────────────────────────────────────────────────────────────────────
    // 5. TYPEDEF VỚI CON TRỎ HÀM
    // ─────────────────────────────────────────────────────────────────────
    printf("\n\n--- 5. TYPEDEF VOI CON TRO HAM ---\n");

    /*
     * typedef đơn giản hóa cú pháp con trỏ hàm:
     *
     * Trước: int (*operation)(int, int);
     * Sau:   typedef int (*Operation)(int, int);
     *        Operation op = cong;
     */

    typedef int (*Operation)(int, int);
    typedef double (*MathFunc)(double);

    // Dùng typedef
    Operation op = cong;
    printf("  typedef Operation: op(3, 4) = %d\n", op(3, 4));

    // Mảng dùng typedef
    MathFunc funcs[] = {binh_phuong, lap_phuong, can_bac_hai};
    const char *func_names[] = {"binh_phuong", "lap_phuong", "can_bac_hai"};

    double val = 4.0;
    for (int i = 0; i < 3; i++) {
        printf("  %s(%.0f) = %.2f\n", func_names[i], val, funcs[i](val));
    }

    printf("\n=== KET THUC BAI CON TRO HAM ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT:
 * =============================================================================
 *
 *  1. Con trỏ hàm: int (*fp)(int, int) — trỏ đến hàm
 *  2. Tên hàm ≡ con trỏ hàm (giống tên mảng ≡ con trỏ)
 *  3. Mảng con trỏ hàm: dispatch table, calculator, menu
 *  4. Callback: truyền hàm làm tham số → tùy chỉnh hành vi
 *  5. qsort(): sắp xếp bất kỳ kiểu nào nhờ callback so sánh
 *  6. typedef giúp đơn giản hóa cú pháp con trỏ hàm
 *
 * =============================================================================
 */
