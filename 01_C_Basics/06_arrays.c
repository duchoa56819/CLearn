/*
 * =============================================================================
 *  BÀI 6: MẢNG (ARRAYS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Mảng 1 chiều và 2 chiều
 *     - Khởi tạo, truy cập, duyệt mảng
 *     - Mối quan hệ giữa mảng và con trỏ
 *     - Truyền mảng vào hàm
 *     - Các thuật toán cơ bản trên mảng
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 06_arrays.c -o 06_arrays
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>  // rand(), srand()
#include <time.h>    // time()

// Prototypes
void in_mang(const int arr[], int n);
void bubble_sort(int arr[], int n);
int tim_kiem_tuyen_tinh(const int arr[], int n, int target);
int tim_kiem_nhi_phan(const int arr[], int n, int target);

int main(void) {
    printf("=== BAI 6: MANG (ARRAYS) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. KHAI BÁO VÀ KHỞI TẠO MẢNG 1 CHIỀU
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. MANG 1 CHIEU ---\n");

    /*
     * Cú pháp: kieu ten[kich_thuoc];
     *
     * ⚠️ CHÚ Ý:
     * - Chỉ số bắt đầu từ 0 (KHÔNG phải 1!)
     * - Kích thước phải là hằng số (C99+ cho phép VLA)
     * - Truy cập ngoài phạm vi → UNDEFINED BEHAVIOR!
     */

    // Cách 1: Khai báo rồi gán từng phần tử
    int a[5];
    a[0] = 10; a[1] = 20; a[2] = 30; a[3] = 40; a[4] = 50;

    // Cách 2: Khởi tạo khi khai báo
    int b[5] = {10, 20, 30, 40, 50};

    // Cách 3: Khởi tạo một phần (phần còn lại = 0)
    int c[5] = {10, 20};  // c = {10, 20, 0, 0, 0}

    // Cách 4: Compiler tự tính kích thước
    int d[] = {1, 2, 3, 4, 5, 6};  // size = 6

    // Cách 5: Khởi tạo tất cả = 0
    int e[10] = {0};

    // Tính kích thước mảng
    int size_d = sizeof(d) / sizeof(d[0]);
    printf("  Mang d co %d phan tu: ", size_d);
    in_mang(d, size_d);

    printf("  Mang a: "); in_mang(a, 5);
    printf("  Mang b: "); in_mang(b, 5);
    printf("  Mang c: "); in_mang(c, 5);

    // Truy cập phần tử
    printf("  b[0]=%d, b[2]=%d, b[4]=%d\n", b[0], b[2], b[4]);

    // ─────────────────────────────────────────────────────────────────────
    // 2. DUYỆT VÀ THAO TÁC MẢNG
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 2. DUYET & THAO TAC ---\n");

    int arr[] = {5, 3, 8, 1, 9, 2, 7, 4, 6, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("  Mang ban dau: ");
    in_mang(arr, n);

    // Tính tổng và trung bình
    int tong = 0;
    for (int i = 0; i < n; i++) {
        tong += arr[i];
    }
    printf("  Tong = %d, Trung binh = %.2f\n", tong, (float)tong / n);

    // Tìm min, max
    int min = arr[0], max = arr[0];
    int min_idx = 0, max_idx = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i] < min) { min = arr[i]; min_idx = i; }
        if (arr[i] > max) { max = arr[i]; max_idx = i; }
    }
    printf("  Min = %d (vi tri %d)\n", min, min_idx);
    printf("  Max = %d (vi tri %d)\n", max, max_idx);

    // Đảo ngược mảng
    int rev[10];
    for (int i = 0; i < n; i++) {
        rev[i] = arr[n - 1 - i];
    }
    printf("  Dao nguoc: ");
    in_mang(rev, n);

    // ─────────────────────────────────────────────────────────────────────
    // 3. THUẬT TOÁN SẮP XẾP — BUBBLE SORT
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 3. SAP XEP (BUBBLE SORT) ---\n");

    int sort_arr[] = {64, 34, 25, 12, 22, 11, 90};
    int sort_n = sizeof(sort_arr) / sizeof(sort_arr[0]);

    printf("  Truoc sap xep: ");
    in_mang(sort_arr, sort_n);

    bubble_sort(sort_arr, sort_n);

    printf("  Sau sap xep:   ");
    in_mang(sort_arr, sort_n);

    // ─────────────────────────────────────────────────────────────────────
    // 4. TÌM KIẾM
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 4. TIM KIEM ---\n");

    // Tìm kiếm tuyến tính — O(n)
    int target = 22;
    int pos = tim_kiem_tuyen_tinh(sort_arr, sort_n, target);
    printf("  Tim tuyen tinh %d: %s (vi tri %d)\n",
           target, pos >= 0 ? "Tim thay" : "Khong thay", pos);

    // Tìm kiếm nhị phân — O(log n) — YÊU CẦU MẢNG ĐÃ SẮP XẾP
    pos = tim_kiem_nhi_phan(sort_arr, sort_n, target);
    printf("  Tim nhi phan %d:   %s (vi tri %d)\n",
           target, pos >= 0 ? "Tim thay" : "Khong thay", pos);

    // ─────────────────────────────────────────────────────────────────────
    // 5. MẢNG 2 CHIỀU (Ma trận)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 5. MANG 2 CHIEU (MA TRAN) ---\n");

    /*
     * Cú pháp: kieu ten[hang][cot];
     * Bố cục trong bộ nhớ: liên tục (row-major order)
     *
     *   int m[2][3] = { {1, 2, 3},
     *                    {4, 5, 6} };
     *
     *   Bộ nhớ: [1][2][3][4][5][6]
     */

    // Khởi tạo
    int matrix[3][4] = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12}
    };

    // In ma trận
    printf("  Ma tran 3x4:\n");
    for (int i = 0; i < 3; i++) {
        printf("    ");
        for (int j = 0; j < 4; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Tổng mỗi hàng
    printf("\n  Tong moi hang:\n");
    for (int i = 0; i < 3; i++) {
        int row_sum = 0;
        for (int j = 0; j < 4; j++) {
            row_sum += matrix[i][j];
        }
        printf("    Hang %d: tong = %d\n", i, row_sum);
    }

    // Chuyển vị ma trận (transpose)
    printf("\n  Chuyen vi (transpose) 4x3:\n");
    for (int j = 0; j < 4; j++) {
        printf("    ");
        for (int i = 0; i < 3; i++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }

    // ─────────────────────────────────────────────────────────────────────
    // 6. MẢNG VÀ CON TRỎ (Mối quan hệ)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 6. MANG & CON TRO ---\n");

    /*
     * Tên mảng = con trỏ đến phần tử đầu tiên
     * arr ≡ &arr[0]
     * arr[i] ≡ *(arr + i)
     */

    int nums[] = {100, 200, 300, 400, 500};
    printf("  nums       = %p (dia chi mang)\n", (void*)nums);
    printf("  &nums[0]   = %p (dia chi phan tu 0)\n", (void*)&nums[0]);
    printf("  nums[2]    = %d\n", nums[2]);
    printf("  *(nums+2)  = %d (tuong duong nums[2])\n", *(nums + 2));

    // Duyệt bằng con trỏ
    printf("  Duyet bang con tro: ");
    int *ptr = nums;
    for (int i = 0; i < 5; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");

    // ─────────────────────────────────────────────────────────────────────
    // 7. MẢNG NGẪU NHIÊN
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 7. MANG NGAU NHIEN ---\n");

    srand((unsigned int)time(NULL));  // Khởi tạo seed cho random

    int random_arr[10];
    for (int i = 0; i < 10; i++) {
        random_arr[i] = rand() % 100;  // Số ngẫu nhiên 0-99
    }
    printf("  Mang ngau nhien: ");
    in_mang(random_arr, 10);

    bubble_sort(random_arr, 10);
    printf("  Sau sap xep:     ");
    in_mang(random_arr, 10);

    printf("\n=== KET THUC BAI 6 ===\n");
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// ĐỊNH NGHĨA CÁC HÀM
// ─────────────────────────────────────────────────────────────────────────────

// In mảng đẹp
void in_mang(const int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

// Bubble Sort — O(n²)
void bubble_sort(int arr[], int n) {
    /*
     * So sánh từng cặp phần tử liền kề
     * Nếu sai thứ tự → đổi chỗ
     * Lặp cho đến khi không còn đổi chỗ
     */
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;  // Tối ưu: nếu không swap → đã sắp xếp
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;  // Mảng đã sắp xếp
    }
}

// Tìm kiếm tuyến tính — O(n)
int tim_kiem_tuyen_tinh(const int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) return i;  // Tìm thấy
    }
    return -1;  // Không tìm thấy
}

// Tìm kiếm nhị phân — O(log n) — Mảng phải đã sắp xếp!
int tim_kiem_nhi_phan(const int arr[], int n, int target) {
    int left = 0, right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;  // Tránh overflow

        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 6:
 * =============================================================================
 *
 *  1. Mảng: tập hợp phần tử CÙNG KIỂU, chỉ số từ 0
 *  2. sizeof(arr)/sizeof(arr[0]) = số phần tử mảng
 *  3. Tên mảng ≡ con trỏ đến phần tử đầu: arr[i] ≡ *(arr+i)
 *  4. Mảng 2D: int m[rows][cols] — row-major order
 *  5. Bubble Sort: O(n²) — đơn giản nhưng chậm
 *  6. Tìm tuyến tính: O(n) | Nhị phân: O(log n) — cần sắp xếp
 *  7. Truyền mảng vào hàm = truyền con trỏ
 *
 *  🏋️ BÀI TẬP:
 *  1. Viết Selection Sort và Insertion Sort
 *  2. Xoá phần tử tại vị trí k trong mảng
 *  3. Tìm phần tử xuất hiện nhiều nhất
 *  4. Nhân 2 ma trận 3x3
 *
 * =============================================================================
 */
