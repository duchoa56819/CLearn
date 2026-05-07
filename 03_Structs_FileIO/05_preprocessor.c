/*
 * =============================================================================
 *  BÀI 5: PREPROCESSOR (TIỀN XỬ LÝ)
 * =============================================================================
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 05_preprocessor.c -o 05_preprocessor
 * =============================================================================
 */

#include <stdio.h>

// ─────────────────────────────────────────────────────────────────────────────
// 1. #define — MACRO HẰNG SỐ
// ─────────────────────────────────────────────────────────────────────────────
#define PI            3.14159265358979
#define MAX_STUDENTS  100
#define APP_NAME      "C Tutorial"
#define APP_VERSION   "1.0.0"
#define DEBUG_MODE    1         // 1 = bật, 0 = tắt

// ─────────────────────────────────────────────────────────────────────────────
// 2. MACRO HÀM (Function-like Macros)
// ─────────────────────────────────────────────────────────────────────────────
/*
 * ⚠️ Luôn đặt ngoặc quanh tham số và cả biểu thức!
 *
 * ❌ SAI:  #define SQUARE(x)  x * x
 *          SQUARE(3+1) → 3+1 * 3+1 = 3+3+1 = 7  (SAI!)
 *
 * ✅ ĐÚNG: #define SQUARE(x) ((x) * (x))
 *          SQUARE(3+1) → ((3+1) * (3+1)) = 16   (ĐÚNG!)
 */
#define SQUARE(x)    ((x) * (x))
#define MAX(a, b)    ((a) > (b) ? (a) : (b))
#define MIN(a, b)    ((a) < (b) ? (a) : (b))
#define ABS(x)       ((x) < 0 ? -(x) : (x))
#define SWAP(a, b)   do { typeof(a) _t = (a); (a) = (b); (b) = _t; } while(0)

// Macro nhiều dòng
#define PRINT_VAR(var) \
    printf("  " #var " = %d (tai dong %d)\n", (var), __LINE__)

// Macro nối token
#define MAKE_FUNC(name) void func_##name(void) { \
    printf("  Goi ham: func_" #name "()\n"); \
}

MAKE_FUNC(hello)   // Tạo hàm func_hello()
MAKE_FUNC(world)   // Tạo hàm func_world()

// ─── Macro debug ─────────────────────────────────────────────────────────
#if DEBUG_MODE
    #define LOG(fmt, ...) \
        printf("[DEBUG %s:%d] " fmt "\n", __FILE__, __LINE__, ##__VA_ARGS__)
#else
    #define LOG(fmt, ...) ((void)0)  // Không làm gì
#endif

// ─────────────────────────────────────────────────────────────────────────────
// 3. INCLUDE GUARDS
// ─────────────────────────────────────────────────────────────────────────────
/*
 * Trong file .h (header), dùng include guards để tránh include trùng:
 *
 * Cách 1: #ifndef (truyền thống)
 *   #ifndef MY_HEADER_H
 *   #define MY_HEADER_H
 *   // ... nội dung header ...
 *   #endif
 *
 * Cách 2: #pragma once (hiện đại, ngắn gọn)
 *   #pragma once
 *   // ... nội dung header ...
 */

// ─────────────────────────────────────────────────────────────────────────────
// 4. BIÊN DỊCH CÓ ĐIỀU KIỆN
// ─────────────────────────────────────────────────────────────────────────────

// Định nghĩa cho các platform
#ifdef _WIN32
    #define OS_NAME "Windows"
#elif defined(__linux__)
    #define OS_NAME "Linux"
#elif defined(__APPLE__)
    #define OS_NAME "macOS"
#else
    #define OS_NAME "Unknown"
#endif

int main(void) {
    printf("=== PREPROCESSOR ===\n\n");

    // ─── Macro hằng số ───────────────────────────────────────────────────
    printf("--- MACRO HANG SO ---\n");
    printf("  %s v%s\n", APP_NAME, APP_VERSION);
    printf("  PI = %.10f\n", PI);
    printf("  MAX_STUDENTS = %d\n", MAX_STUDENTS);
    printf("  OS: %s\n\n", OS_NAME);

    // ─── Macro hàm ──────────────────────────────────────────────────────
    printf("--- MACRO HAM ---\n");
    printf("  SQUARE(5) = %d\n", SQUARE(5));
    printf("  SQUARE(3+1) = %d (dung ngoac!)\n", SQUARE(3+1));
    printf("  MAX(10, 20) = %d\n", MAX(10, 20));
    printf("  MIN(10, 20) = %d\n", MIN(10, 20));
    printf("  ABS(-42) = %d\n\n", ABS(-42));

    // Swap macro
    int a = 10, b = 20;
    printf("  Truoc swap: a=%d, b=%d\n", a, b);
    SWAP(a, b);
    printf("  Sau swap:   a=%d, b=%d\n\n", a, b);

    // ─── Toán tử # và ## ────────────────────────────────────────────────
    printf("--- TOAN TU # VA ## ---\n");
    /*
     * # (Stringify): Chuyển tham số thành chuỗi
     *   #var → "var"
     *
     * ## (Token paste): Nối 2 token
     *   func_##name → func_hello
     */
    int x = 42;
    PRINT_VAR(x);  // In: "x = 42 (tai dong XX)"

    func_hello();  // Hàm được tạo bởi macro MAKE_FUNC
    func_world();

    // ─── Debug logging ───────────────────────────────────────────────────
    printf("\n--- DEBUG LOGGING ---\n");
    LOG("Gia tri x = %d", x);
    LOG("Chuong trinh dang chay...");

    // ─── Macro có sẵn ────────────────────────────────────────────────────
    printf("\n--- MACRO CO SAN ---\n");
    printf("  __FILE__    = %s\n", __FILE__);
    printf("  __LINE__    = %d\n", __LINE__);
    printf("  __DATE__    = %s\n", __DATE__);
    printf("  __TIME__    = %s\n", __TIME__);
    printf("  __func__    = %s\n", __func__);
    #ifdef __STDC_VERSION__
    printf("  __STDC_VERSION__ = %ldL\n", __STDC_VERSION__);
    #endif

    // ─── Kích thước mảng an toàn ─────────────────────────────────────────
    #define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

    int nums[] = {1, 2, 3, 4, 5, 6, 7};
    printf("\n  ARRAY_SIZE(nums) = %zu\n", ARRAY_SIZE(nums));

    // ─── Static Assert (C11) ─────────────────────────────────────────────
    _Static_assert(sizeof(int) >= 4, "int phai it nhat 4 bytes!");

    printf("\n=== KET THUC BAI PREPROCESSOR ===\n");
    return 0;
}
