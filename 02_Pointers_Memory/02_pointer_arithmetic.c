/*
 * =============================================================================
 *  BÀI 2: SỐ HỌC CON TRỎ (POINTER ARITHMETIC)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Cộng/trừ con trỏ
 *     - Hiệu con trỏ (pointer subtraction)
 *     - Con trỏ và mảng nhiều chiều
 *     - Truyền mảng 2D vào hàm
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 02_pointer_arithmetic.c -o 02_ptr_arith
 *
 * =============================================================================
 */

#include <stdio.h>

void in_mang_ptr(const int *arr, int n);
void in_matrix(int rows, int cols, int matrix[rows][cols]);

int main(void) {
    printf("=== SO HOC CON TRO (POINTER ARITHMETIC) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. CỘNG/TRỪ CON TRỎ
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. CONG/TRU CON TRO ---\n");

    /*
     * ptr + n → di chuyển n * sizeof(*ptr) bytes về PHÍA TRƯỚC
     * ptr - n → di chuyển n * sizeof(*ptr) bytes về PHÍA SAU
     *
     * Ví dụ: int *p (sizeof(int) = 4 bytes)
     *   p + 1 → nhảy 4 bytes
     *   p + 2 → nhảy 8 bytes
     *
     * Compiler tự nhân với sizeof(kiểu) → ta chỉ cần nghĩ theo "phần tử"
     */

    int arr[] = {10, 20, 30, 40, 50};
    int *p = arr;

    printf("  Mang: [10, 20, 30, 40, 50]\n\n");
    printf("  %-12s %-18s %s\n", "Bieu thuc", "Dia chi", "Gia tri");
    printf("  %-12s %-18p %d\n", "p",     (void*)p,       *p);
    printf("  %-12s %-18p %d\n", "p + 1", (void*)(p + 1), *(p + 1));
    printf("  %-12s %-18p %d\n", "p + 2", (void*)(p + 2), *(p + 2));
    printf("  %-12s %-18p %d\n", "p + 3", (void*)(p + 3), *(p + 3));
    printf("  %-12s %-18p %d\n", "p + 4", (void*)(p + 4), *(p + 4));

    printf("\n  Khoang cach giua cac phan tu: %zu bytes (= sizeof(int))\n",
           (char*)(p + 1) - (char*)p);

    // So sánh với các kiểu khác
    printf("\n  Buoc nhay theo kieu du lieu:\n");
    char c_arr[] = "ABC";
    double d_arr[] = {1.0, 2.0};
    char *cp = c_arr;
    double *dp = d_arr;

    printf("    char*:   (p+1) - p = %lld bytes\n",
           (long long)((char*)(cp + 1) - (char*)cp));
    printf("    int*:    (p+1) - p = %lld bytes\n",
           (long long)((char*)(p + 1) - (char*)p));
    printf("    double*: (p+1) - p = %lld bytes\n\n",
           (long long)((char*)(dp + 1) - (char*)dp));

    // ─────────────────────────────────────────────────────────────────────
    // 2. HIỆU CON TRỎ (Pointer Subtraction)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. HIEU CON TRO ---\n");

    /*
     * ptr2 - ptr1 = số phần tử giữa 2 con trỏ (KHÔNG phải bytes!)
     * Chỉ có nghĩa khi 2 con trỏ trỏ vào CÙNG 1 MẢNG
     */

    int *start = &arr[0];
    int *end   = &arr[4];

    printf("  arr[0] tai %p\n", (void*)start);
    printf("  arr[4] tai %p\n", (void*)end);
    printf("  end - start = %ld phan tu\n\n", end - start);

    // Ứng dụng: Tìm vị trí phần tử trong mảng
    int *found = NULL;
    for (int *q = arr; q < arr + 5; q++) {
        if (*q == 30) {
            found = q;
            break;
        }
    }
    if (found) {
        printf("  Tim thay 30 tai vi tri %ld\n\n", found - arr);
    }

    // ─────────────────────────────────────────────────────────────────────
    // 3. SO SÁNH CON TRỎ
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. SO SANH CON TRO ---\n");

    /*
     * Có thể dùng: ==, !=, <, >, <=, >=
     * Chỉ có nghĩa khi 2 con trỏ trỏ vào cùng 1 mảng
     */

    int *p1 = &arr[1];
    int *p2 = &arr[3];

    printf("  p1 (arr[1]) %s p2 (arr[3])\n",
           p1 < p2 ? "<" : p1 > p2 ? ">" : "==");

    // Duyệt mảng với so sánh con trỏ
    printf("  Duyet voi con tro: ");
    for (int *q = arr; q != arr + 5; q++) {
        printf("%d ", *q);
    }
    printf("\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 4. TĂNG/GIẢM CON TRỎ (++/--)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. TANG/GIAM CON TRO ---\n");

    int nums[] = {1, 2, 3, 4, 5};
    int *ptr = nums;

    printf("  *ptr   = %d\n", *ptr);     // 1
    ptr++;                                // Tiến 1 phần tử
    printf("  *ptr++ = %d\n", *ptr);      // 2
    ptr += 2;                             // Tiến 2 phần tử
    printf("  ptr+=2 : *ptr = %d\n", *ptr); // 4

    // ⚠️ CẨN THẬN: *ptr++ vs (*ptr)++ vs *(ptr++)
    int test[] = {100, 200, 300};
    int *tp = test;

    // *tp++ → lấy giá trị *tp TRƯỚC, rồi tăng tp (postfix)
    printf("\n  *tp++ = %d (lay gia tri 100, roi tp tien 1)\n", *tp++);
    printf("  *tp   = %d (tp da tien, tro den 200)\n", *tp);

    // (*tp)++ → tăng giá trị tại *tp (200 → 201)
    (*tp)++;
    printf("  (*tp)++ => test[1] = %d\n", test[1]);

    // ─────────────────────────────────────────────────────────────────────
    // 5. CON TRỎ VÀ MẢNG 2D
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 5. CON TRO VA MANG 2D ---\n");

    /*
     * int m[3][4];
     *
     * m      = con trỏ đến mảng 4 int (int (*)[4])
     * m[i]   = con trỏ đến phần tử đầu hàng i (int *)
     * m[i][j] = *(*(m + i) + j)
     *
     * Bố cục bộ nhớ (row-major):
     * m[0][0] m[0][1] m[0][2] m[0][3] m[1][0] m[1][1] ...
     */

    int matrix[3][4] = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12}
    };

    printf("  matrix[1][2] = %d\n", matrix[1][2]);
    printf("  *(*(matrix + 1) + 2) = %d (tuong duong)\n\n",
           *(*(matrix + 1) + 2));

    // Con trỏ đến mảng (pointer to array)
    int (*row_ptr)[4] = matrix;  // Con trỏ đến mảng 4 int

    printf("  Duyet ma tran bang con tro:\n");
    for (int i = 0; i < 3; i++) {
        printf("    Hang %d: ", i);
        for (int j = 0; j < 4; j++) {
            printf("%3d ", row_ptr[i][j]);
        }
        printf("\n");
    }

    // Truyền mảng 2D vào hàm (C99+ VLA)
    printf("\n  Truyen mang 2D vao ham:\n");
    in_matrix(3, 4, matrix);

    // ─────────────────────────────────────────────────────────────────────
    // 6. ỨNG DỤNG: ĐẢO NGƯỢC MẢNG BẰNG CON TRỎ
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 6. DAO NGUOC MANG BANG CON TRO ---\n");

    int data[] = {1, 2, 3, 4, 5, 6, 7};
    int n = sizeof(data) / sizeof(data[0]);

    printf("  Truoc: ");
    in_mang_ptr(data, n);

    // Dùng 2 con trỏ: đầu và cuối
    int *left = data;
    int *right = data + n - 1;

    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }

    printf("  Sau:   ");
    in_mang_ptr(data, n);

    printf("\n=== KET THUC BAI SO HOC CON TRO ===\n");
    return 0;
}

// In mảng dùng con trỏ
void in_mang_ptr(const int *arr, int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", *(arr + i));
        if (i < n - 1) printf(", ");
    }
    printf("]\n");
}

// In ma trận — dùng VLA (C99+)
void in_matrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        printf("    ");
        for (int j = 0; j < cols; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}
