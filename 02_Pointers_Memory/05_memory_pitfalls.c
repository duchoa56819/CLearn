/*
 * =============================================================================
 *  BÀI 5: CÁC LỖI BỘ NHỚ PHỔ BIẾN (MEMORY PITFALLS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Nhận diện và phòng tránh các lỗi bộ nhớ nguy hiểm
 *     - Memory leak, dangling pointer, buffer overflow
 *     - Use-after-free, double free
 *     - Best practices quản lý bộ nhớ
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 05_memory_pitfalls.c -o 05_pitfalls
 *
 *  ⚠️ Một số code bị comment vì SẼ CRASH! Chỉ uncomment để thử nghiệm.
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ─── Hàm minh họa ──────────────────────────────────────────────────────

// ĐÚNG: Trả về con trỏ heap (người gọi phải free)
int* tao_mang_dung(int n) {
    int *arr = (int*)malloc(n * sizeof(int));
    if (!arr) return NULL;
    for (int i = 0; i < n; i++) arr[i] = i * 10;
    return arr;  // ✅ Heap memory — tồn tại sau khi hàm kết thúc
}

// ─────────────────────────────────────────────────────────────────────────

int main(void) {
    printf("=== CAC LOI BO NHO PHO BIEN ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. MEMORY LEAK — Quên giải phóng bộ nhớ
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. MEMORY LEAK ---\n");

    /*
     * Memory Leak = cấp phát bộ nhớ nhưng QUÊN free()
     * → Bộ nhớ bị "rò rỉ", không thể tái sử dụng
     * → Chạy lâu → hết RAM → crash!
     *
     * Các nguyên nhân phổ biến:
     *   1. Quên gọi free()
     *   2. Ghi đè con trỏ trước khi free()
     *   3. Return sớm mà không free()
     *   4. Exception/error path không free()
     */

    // ❌ SAI: Memory leak — ghi đè con trỏ
    // int *p = malloc(100 * sizeof(int));
    // p = malloc(200 * sizeof(int));  // 100 int đầu tiên bị LEAK!
    // free(p);  // Chỉ free 200 int, 100 int đầu MẤT

    // ✅ ĐÚNG:
    int *p1 = (int*)malloc(100 * sizeof(int));
    if (p1) {
        // Dùng p1...
        free(p1);  // Free trước khi gán lại
        p1 = NULL;
    }
    int *p2 = (int*)malloc(200 * sizeof(int));
    if (p2) {
        // Dùng p2...
        free(p2);
        p2 = NULL;
    }
    printf("  ✅ Da free() dung cach, khong leak\n");

    // ❌ SAI: Return sớm gây leak
    // void process() {
    //     int *data = malloc(1000);
    //     if (error_condition) return;  // ← LEAK! Quên free(data)
    //     free(data);
    // }

    // ✅ ĐÚNG: Dùng goto cleanup pattern
    printf("  ✅ Dung 'goto cleanup' de dam bao free()\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 2. DANGLING POINTER — Con trỏ treo
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. DANGLING POINTER ---\n");

    /*
     * Dangling Pointer = con trỏ trỏ đến vùng nhớ đã bị giải phóng
     * → Dereference → UNDEFINED BEHAVIOR (crash, dữ liệu sai, ...)
     *
     * Nguyên nhân:
     *   1. free() nhưng vẫn dùng con trỏ
     *   2. Trả về con trỏ đến biến cục bộ
     *   3. Con trỏ đến biến đã ra khỏi scope
     */

    // ❌ SAI: Dùng sau free()
    int *dp = (int*)malloc(sizeof(int));
    *dp = 42;
    printf("  Truoc free: *dp = %d\n", *dp);
    free(dp);
    // printf("  Sau free: *dp = %d\n", *dp);  // ❌ DANGLING! UB!

    // ✅ ĐÚNG: Set NULL sau free()
    dp = NULL;
    if (dp != NULL) {
        printf("  *dp = %d\n", *dp);
    } else {
        printf("  ✅ dp = NULL, an toan!\n");
    }

    // ❌ SAI: Trả về con trỏ đến biến cục bộ
    // int* sai() {
    //     int local = 42;
    //     return &local;  // ❌ local bị hủy khi hàm kết thúc!
    // }

    // ✅ ĐÚNG: Dùng heap memory
    int *arr = tao_mang_dung(5);
    if (arr) {
        printf("  ✅ Mang tao tu heap: [%d, %d, %d, %d, %d]\n",
               arr[0], arr[1], arr[2], arr[3], arr[4]);
        free(arr);
        arr = NULL;
    }
    printf("\n");

    // ─────────────────────────────────────────────────────────────────────
    // 3. BUFFER OVERFLOW — Tràn bộ đệm
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. BUFFER OVERFLOW ---\n");

    /*
     * Buffer Overflow = ghi/đọc NGOÀI phạm vi bộ đệm
     * → Ghi đè dữ liệu khác, crash, lỗ hổng bảo mật!
     * → Đây là lỗ hổng bảo mật phổ biến nhất trong C!
     *
     * Phòng tránh:
     *   1. Luôn kiểm tra chỉ số mảng
     *   2. Dùng strncpy thay strcpy
     *   3. Dùng fgets thay gets (gets đã bị xóa!)
     *   4. Dùng snprintf thay sprintf
     */

    // ❌ SAI: Tràn mảng
    // int small[5];
    // for (int i = 0; i <= 5; i++) {  // i=5 → TRÀ N!
    //     small[i] = i;
    // }

    // ✅ ĐÚNG: Kiểm tra giới hạn
    int small[5];
    for (int i = 0; i < 5; i++) {  // < 5, không phải <= 5
        small[i] = i;
    }
    printf("  ✅ Vong lap dung: i < 5 (khong phai <= 5)\n");

    // ❌ SAI: strcpy không kiểm tra kích thước
    // char buf[5];
    // strcpy(buf, "Very long string");  // ❌ TRAN!

    // ✅ ĐÚNG: Dùng strncpy
    char buf[10];
    strncpy(buf, "Very long string", sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    printf("  ✅ strncpy an toan: \"%s\"\n", buf);

    // ✅ ĐÚNG: Dùng snprintf thay sprintf
    char msg[20];
    snprintf(msg, sizeof(msg), "Gia tri: %d", 123456789);
    printf("  ✅ snprintf an toan: \"%s\"\n\n", msg);

    // ─────────────────────────────────────────────────────────────────────
    // 4. DOUBLE FREE — Giải phóng 2 lần
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. DOUBLE FREE ---\n");

    /*
     * Double Free = gọi free() 2 lần trên cùng 1 vùng nhớ
     * → UNDEFINED BEHAVIOR — thường crash!
     * → Heap corruption, security vulnerability
     *
     * Giải pháp: Set con trỏ = NULL sau free()
     * (free(NULL) là an toàn, không làm gì)
     */

    // ❌ SAI:
    // int *df = malloc(sizeof(int));
    // free(df);
    // free(df);  // ❌ DOUBLE FREE! CRASH!

    // ✅ ĐÚNG:
    int *df = (int*)malloc(sizeof(int));
    *df = 42;
    free(df);
    df = NULL;    // Set NULL!
    free(df);     // ✅ free(NULL) — an toàn, không làm gì
    printf("  ✅ free(NULL) la an toan\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 5. UNINITIALIZED POINTER — Con trỏ chưa khởi tạo
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 5. UNINITIALIZED POINTER ---\n");

    /*
     * Con trỏ chưa khởi tạo trỏ đến địa chỉ NGẪU NHIÊN
     * → Dereference → CRASH hoặc hành vi bất định
     */

    // ❌ SAI:
    // int *wild;      // Con trỏ "hoang" — trỏ đến đâu?
    // *wild = 42;     // ❌ CRASH! Ghi vào vùng nhớ ngẫu nhiên

    // ✅ ĐÚNG:
    int *safe = NULL;  // Khởi tạo = NULL
    printf("  ✅ Luon khoi tao con tro = NULL\n\n");
    (void)safe;

    // ─────────────────────────────────────────────────────────────────────
    // 6. BEST PRACTICES — QUY TẮC VÀNG
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 6. BEST PRACTICES ---\n\n");

    printf("  ╔══════════════════════════════════════════════════════╗\n");
    printf("  ║           QUY TAC VANG QUAN LY BO NHO              ║\n");
    printf("  ╠══════════════════════════════════════════════════════╣\n");
    printf("  ║ 1. LUON khoi tao con tro = NULL                    ║\n");
    printf("  ║ 2. LUON kiem tra NULL sau malloc/calloc/realloc     ║\n");
    printf("  ║ 3. LUON free() khi khong can                       ║\n");
    printf("  ║ 4. LUON set NULL sau free()                        ║\n");
    printf("  ║ 5. KHONG dung con tro sau free() (use-after-free)  ║\n");
    printf("  ║ 6. KHONG free() 2 lan (double free)                ║\n");
    printf("  ║ 7. KHONG return con tro den bien cuc bo            ║\n");
    printf("  ║ 8. Dung strncpy, snprintf, fgets (an toan)         ║\n");
    printf("  ║ 9. Dung Valgrind/ASan de phat hien loi bo nho      ║\n");
    printf("  ║ 10. Giai phong NGUOC thu tu cap phat               ║\n");
    printf("  ╚══════════════════════════════════════════════════════╝\n");

    // ─────────────────────────────────────────────────────────────────────
    // 7. GOTO CLEANUP PATTERN
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 7. GOTO CLEANUP PATTERN ---\n");

    /*
     * Pattern an toàn để đảm bảo free() trong mọi trường hợp:
     */

    int *resource1 = NULL, *resource2 = NULL, *resource3 = NULL;
    int success = 0;

    resource1 = (int*)malloc(100 * sizeof(int));
    if (!resource1) goto cleanup;

    resource2 = (int*)malloc(200 * sizeof(int));
    if (!resource2) goto cleanup;

    resource3 = (int*)malloc(300 * sizeof(int));
    if (!resource3) goto cleanup;

    // Làm việc với resources...
    resource1[0] = 1;
    resource2[0] = 2;
    resource3[0] = 3;
    success = 1;
    printf("  ✅ Tat ca resources duoc cap phat thanh cong\n");

cleanup:
    // Luôn được thực thi — giải phóng an toàn
    free(resource3);  // free(NULL) an toàn nếu chưa cấp phát
    free(resource2);
    free(resource1);

    if (success) {
        printf("  ✅ Cleanup thanh cong — khong memory leak!\n");
    } else {
        printf("  ❌ Co loi — nhung van cleanup dung!\n");
    }

    printf("\n=== KET THUC BAI LOI BO NHO ===\n");
    return 0;
}
