/*
 * =============================================================================
 *  BÀI 3: TYPEDEF, BIT FIELDS
 *  BÀI 4: FILE I/O
 *  BÀI 5: PREPROCESSOR
 *  (Gộp chung vì nội dung ngắn gọn)
 * =============================================================================
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 03_typedef_bitfields.c -o 03_typedef
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ═══════════════════════════════════════════════════════════════════════════
// TYPEDEF — Đặt tên mới cho kiểu dữ liệu
// ═══════════════════════════════════════════════════════════════════════════
/*
 * typedef giúp:
 *   1. Tên ngắn gọn hơn (struct SinhVien → SinhVien)
 *   2. Code dễ đọc (size_t thay unsigned long)
 *   3. Portable (uint32_t — luôn 32 bit trên mọi hệ thống)
 */

// Typedef cho kiểu cơ bản
typedef unsigned int  uint;
typedef unsigned char byte;
typedef const char*   string;

// Typedef cho struct (PHỔBIẾN NHẤT!)
typedef struct {
    char ten[50];
    int  tuoi;
    float diem;
} SinhVien;    // Giờ dùng SinhVien thay vì struct SinhVien

// Typedef cho con trỏ hàm
typedef int (*Comparator)(const void*, const void*);

// Typedef cho mảng
typedef int Vector3D[3];

// ═══════════════════════════════════════════════════════════════════════════
// BIT FIELDS — Tiết kiệm bộ nhớ
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Bit field = chỉ định SỐ BIT cho mỗi thành viên struct
 * Tiết kiệm bộ nhớ khi chỉ cần lưu vài bit
 * Dùng trong: hardware registers, protocol headers, flags
 */

typedef struct {
    unsigned int is_active : 1;    // 1 bit: 0 hoặc 1
    unsigned int priority  : 3;    // 3 bit: 0-7
    unsigned int category  : 4;    // 4 bit: 0-15
    unsigned int id        : 8;    // 8 bit: 0-255
} TaskFlags;

// So sánh với struct thường
typedef struct {
    int is_active;    // 4 bytes!
    int priority;     // 4 bytes!
    int category;     // 4 bytes!
    int id;           // 4 bytes!
} TaskNormal;         // Tổng: 16 bytes

int main(void) {
    printf("=== TYPEDEF & BIT FIELDS ===\n\n");

    // ─── Typedef ─────────────────────────────────────────────────────────
    printf("--- TYPEDEF ---\n");

    SinhVien sv = {"Nguyen Van A", 20, 8.5};
    printf("  SinhVien: %s, %d tuoi, diem %.1f\n\n", sv.ten, sv.tuoi, sv.diem);

    uint so = 42;
    byte b = 255;
    string msg = "Hello typedef!";
    printf("  uint so = %u, byte b = %u, string = %s\n\n", so, b, msg);

    Vector3D v = {1, 2, 3};
    printf("  Vector3D: (%d, %d, %d)\n\n", v[0], v[1], v[2]);

    // ─── Bit Fields ──────────────────────────────────────────────────────
    printf("--- BIT FIELDS ---\n");

    TaskFlags task = {
        .is_active = 1,
        .priority = 5,
        .category = 12,
        .id = 42
    };

    printf("  TaskFlags:  active=%u, priority=%u, category=%u, id=%u\n",
           task.is_active, task.priority, task.category, task.id);
    printf("  sizeof(TaskFlags)  = %zu bytes (tiet kiem!)\n", sizeof(TaskFlags));
    printf("  sizeof(TaskNormal) = %zu bytes (lang phi!)\n\n", sizeof(TaskNormal));

    // ⚠️ Giới hạn bit field
    // task.priority = 10;  // ⚠️ 10 > 7 (3 bit max) → bị cắt!

    printf("=== KET THUC ===\n");
    return 0;
}
