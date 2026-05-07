/*
 * =============================================================================
 *  BÀI 3: CẤP PHÁT BỘ NHỚ ĐỘNG (DYNAMIC MEMORY ALLOCATION)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - malloc, calloc, realloc, free
 *     - Mảng động 1D và 2D
 *     - Memory leak và cách phòng tránh
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 03_dynamic_memory.c -o 03_dynamic
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>  // malloc, calloc, realloc, free
#include <string.h>  // memset

int main(void) {
    printf("=== CAP PHAT BO NHO DONG ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. TẠI SAO CẦN CẤP PHÁT ĐỘNG?
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. TAI SAO CAN CAP PHAT DONG? ---\n");

    /*
     * BỘ NHỚ TĨNH (Stack):
     *   int arr[100];
     *   - Kích thước cố định, biết lúc biên dịch
     *   - Tự động giải phóng khi hàm kết thúc
     *   - Kích thước hạn chế (~1-8 MB)
     *
     * BỘ NHỚ ĐỘNG (Heap):
     *   int *arr = malloc(n * sizeof(int));
     *   - Kích thước linh hoạt, quyết định lúc CHẠY
     *   - PHẢI giải phóng thủ công (free)
     *   - Kích thước lớn hơn nhiều (GB+)
     *
     * ┌─────────────┐ ← Địa chỉ cao
     * │    Stack     │ ← Biến cục bộ, tham số hàm
     * │     ↓        │
     * │   (trống)    │
     * │     ↑        │
     * │    Heap      │ ← malloc, calloc
     * │  BSS/Data    │ ← Biến toàn cục, static
     * │    Code      │ ← Mã chương trình
     * └─────────────┘ ← Địa chỉ thấp
     */

    printf("  Stack: int arr[10] — co dinh, tu dong giai phong\n");
    printf("  Heap:  malloc(n)   — linh hoat, PHAI free()\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 2. malloc() — Memory Allocation
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. malloc() ---\n");

    /*
     * void *malloc(size_t size);
     *
     * - Cấp phát 'size' bytes trên heap
     * - Trả về con trỏ void* đến vùng nhớ
     * - Trả về NULL nếu thất bại (hết bộ nhớ)
     * - ⚠️ KHÔNG khởi tạo — chứa giá trị RACS (garbage)!
     * - ⚠️ PHẢI kiểm tra NULL sau khi gọi!
     */

    // Cấp phát mảng 5 int
    int n = 5;
    int *arr = (int*)malloc(n * sizeof(int));

    // LUÔN kiểm tra NULL!
    if (arr == NULL) {
        printf("  LOI: Khong the cap phat bo nho!\n");
        return 1;
    }

    // Gán giá trị
    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 10;
    }

    // In mảng
    printf("  malloc(%d * %zu) = %zu bytes\n", n, sizeof(int), n * sizeof(int));
    printf("  Mang: [");
    for (int i = 0; i < n; i++) {
        printf("%d%s", arr[i], i < n - 1 ? ", " : "");
    }
    printf("]\n");

    // GIẢI PHÓNG BỘ NHỚ
    free(arr);
    arr = NULL;  // Best practice: set NULL sau free
    printf("  Da free() va set NULL\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 3. calloc() — Contiguous Allocation
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. calloc() ---\n");

    /*
     * void *calloc(size_t count, size_t size);
     *
     * - Cấp phát count * size bytes
     * - ✅ TỰ ĐỘNG khởi tạo TẤT CẢ = 0 (khác malloc!)
     * - Trả về NULL nếu thất bại
     */

    int *zeros = (int*)calloc(5, sizeof(int));
    if (zeros == NULL) {
        printf("  LOI: calloc that bai!\n");
        return 1;
    }

    printf("  calloc(5, %zu) — tu dong = 0:\n  [", sizeof(int));
    for (int i = 0; i < 5; i++) {
        printf("%d%s", zeros[i], i < 4 ? ", " : "");
    }
    printf("] (tat ca = 0)\n");

    free(zeros);
    zeros = NULL;
    printf("  Da free()\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 4. realloc() — Thay đổi kích thước
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. realloc() ---\n");

    /*
     * void *realloc(void *ptr, size_t new_size);
     *
     * - Thay đổi kích thước vùng nhớ đã cấp phát
     * - Giữ nguyên dữ liệu cũ (copy nếu cần di chuyển)
     * - Phần mới thêm KHÔNG được khởi tạo
     * - Trả về NULL nếu thất bại (dữ liệu cũ VẪN CÒN!)
     *
     * ⚠️ KHÔNG dùng: ptr = realloc(ptr, new_size);
     * → Nếu thất bại, ptr = NULL → MẤT dữ liệu cũ (memory leak!)
     * ✅ DÙNG: temp = realloc(ptr, new_size); rồi kiểm tra
     */

    // Bắt đầu với 3 phần tử
    int *data = (int*)malloc(3 * sizeof(int));
    if (!data) return 1;

    data[0] = 100;
    data[1] = 200;
    data[2] = 300;

    printf("  Ban dau (3 phan tu): [%d, %d, %d]\n",
           data[0], data[1], data[2]);

    // Mở rộng lên 6 phần tử
    int *temp = (int*)realloc(data, 6 * sizeof(int));
    if (temp == NULL) {
        printf("  LOI: realloc that bai!\n");
        free(data);  // Vẫn phải free dữ liệu cũ
        return 1;
    }
    data = temp;  // Cập nhật con trỏ

    // Gán giá trị mới cho phần mở rộng
    data[3] = 400;
    data[4] = 500;
    data[5] = 600;

    printf("  Sau realloc (6 phan tu): [");
    for (int i = 0; i < 6; i++) {
        printf("%d%s", data[i], i < 5 ? ", " : "");
    }
    printf("]\n");

    // Thu nhỏ xuống 2 phần tử
    temp = (int*)realloc(data, 2 * sizeof(int));
    if (temp) {
        data = temp;
        printf("  Sau thu nho (2 phan tu): [%d, %d]\n", data[0], data[1]);
    }

    free(data);
    data = NULL;
    printf("  Da free()\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 5. MẢNG ĐỘNG 2D
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 5. MANG DONG 2D ---\n");

    /*
     * Cách tạo mảng 2D động: Mảng con trỏ trỏ đến mảng
     *
     *   int **matrix;
     *   matrix → [ptr0] → [1, 2, 3]
     *            [ptr1] → [4, 5, 6]
     *            [ptr2] → [7, 8, 9]
     */

    int rows = 3, cols = 4;

    // Bước 1: Cấp phát mảng con trỏ (mảng hàng)
    int **matrix = (int**)malloc(rows * sizeof(int*));
    if (!matrix) return 1;

    // Bước 2: Cấp phát từng hàng
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int*)malloc(cols * sizeof(int));
        if (!matrix[i]) {
            // Giải phóng những gì đã cấp phát
            for (int j = 0; j < i; j++) free(matrix[j]);
            free(matrix);
            return 1;
        }
    }

    // Gán giá trị
    int val = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = val++;
        }
    }

    // In ma trận
    printf("  Ma tran %dx%d:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        printf("    ");
        for (int j = 0; j < cols; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Giải phóng — NGƯỢC THỨ TỰ cấp phát!
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);   // Free từng hàng trước
    }
    free(matrix);          // Free mảng con trỏ sau
    matrix = NULL;
    printf("  Da free() ma tran\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 6. MẢNG ĐỘNG — CHUỖI (Dynamic String)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 6. CHUOI DONG ---\n");

    // Cấp phát chuỗi động
    const char *original = "Hello, Dynamic World!";
    size_t len = strlen(original);

    char *dynamic_str = (char*)malloc(len + 1);  // +1 cho '\0'
    if (!dynamic_str) return 1;

    strcpy(dynamic_str, original);
    printf("  Chuoi dong: \"%s\" (len=%zu)\n", dynamic_str, len);

    // Nối thêm chuỗi
    const char *extra = " Welcome to C!";
    size_t new_len = len + strlen(extra);
    char *temp_str = (char*)realloc(dynamic_str, new_len + 1);
    if (temp_str) {
        dynamic_str = temp_str;
        strcat(dynamic_str, extra);
        printf("  Sau noi them: \"%s\"\n", dynamic_str);
    }

    free(dynamic_str);
    dynamic_str = NULL;

    // ─────────────────────────────────────────────────────────────────────
    // 7. TÓM TẮT SO SÁNH
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 7. SO SANH ---\n");
    printf("  ┌──────────┬────────────┬─────────────┬──────────────┐\n");
    printf("  │ Ham      │ Khoi tao?  │ Tham so     │ Ghi chu      │\n");
    printf("  ├──────────┼────────────┼─────────────┼──────────────┤\n");
    printf("  │ malloc   │ Khong      │ (bytes)     │ Nhanh nhat   │\n");
    printf("  │ calloc   │ = 0        │ (n, size)   │ An toan hon  │\n");
    printf("  │ realloc  │ Giu cu     │ (ptr, size) │ Doi kich thuoc│\n");
    printf("  │ free     │ -          │ (ptr)       │ PHAI goi!    │\n");
    printf("  └──────────┴────────────┴─────────────┴──────────────┘\n");

    printf("\n=== KET THUC BAI CAP PHAT BO NHO DONG ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 QUY TẮC VÀNG VỀ BỘ NHỚ ĐỘNG:
 * =============================================================================
 *
 *  1. LUÔN kiểm tra NULL sau malloc/calloc/realloc
 *  2. LUÔN free() khi không cần nữa
 *  3. LUÔN set con trỏ = NULL sau free()
 *  4. KHÔNG free() 2 lần (double free)
 *  5. KHÔNG dùng con trỏ sau free() (use-after-free)
 *  6. realloc: dùng biến temp, KHÔNG ghi đè trực tiếp
 *  7. Giải phóng theo THỨ TỰ NGƯỢC với cấp phát
 *
 * =============================================================================
 */
