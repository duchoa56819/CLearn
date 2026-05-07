/*
 * =============================================================================
 *  BÀI 2: UNION, ENUM
 * =============================================================================
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 02_unions_enums.c -o 02_unions_enums
 * =============================================================================
 */

#include <stdio.h>
#include <string.h>

// ─── ENUM ────────────────────────────────────────────────────────────────
/*
 * Enum = tập hợp các hằng số nguyên có tên
 * Giúp code dễ đọc hơn: dùng tên thay vì số "magic"
 */
enum Mau { DO, CAM, VANG, LUC, LAM, CHAM, TIM };
//          0   1    2     3    4     5     6  (giá trị mặc định)

enum ThangNam {
    THANG_1 = 1, THANG_2, THANG_3, THANG_4,    // 1, 2, 3, 4
    THANG_5, THANG_6, THANG_7, THANG_8,         // 5, 6, 7, 8
    THANG_9, THANG_10, THANG_11, THANG_12       // 9, 10, 11, 12
};

enum HttpStatus {
    HTTP_OK = 200,
    HTTP_CREATED = 201,
    HTTP_BAD_REQUEST = 400,
    HTTP_NOT_FOUND = 404,
    HTTP_INTERNAL_ERROR = 500
};

// Enum + Struct: Tagged Union pattern
enum HinhDang { HINH_TRON, HINH_VUONG, HINH_CN };

// ─── UNION ───────────────────────────────────────────────────────────────
/*
 * Union = nhiều thành viên DÙNG CHUNG 1 vùng nhớ
 * Tại 1 thời điểm, chỉ 1 thành viên hợp lệ
 * Kích thước = kích thước thành viên LỚN NHẤT
 *
 * Struct vs Union:
 *   struct { int a; float b; char c; }  → 4+4+1 = ~12 bytes (có padding)
 *   union  { int a; float b; char c; }  → max(4,4,1) = 4 bytes
 */

union DuLieu {
    int    so_nguyen;
    float  so_thuc;
    char   ky_tu;
    char   chuoi[20];
};

// Tagged Union — kết hợp enum + union (rất phổ biến!)
struct HinhHoc {
    enum HinhDang loai;
    union {
        struct { double ban_kinh; } tron;
        struct { double canh; } vuong;
        struct { double dai, rong; } chu_nhat;
    } kich_thuoc;
};

double tinh_dien_tich(const struct HinhHoc *h) {
    switch (h->loai) {
        case HINH_TRON:
            return 3.14159 * h->kich_thuoc.tron.ban_kinh *
                   h->kich_thuoc.tron.ban_kinh;
        case HINH_VUONG:
            return h->kich_thuoc.vuong.canh * h->kich_thuoc.vuong.canh;
        case HINH_CN:
            return h->kich_thuoc.chu_nhat.dai * h->kich_thuoc.chu_nhat.rong;
        default:
            return 0;
    }
}

int main(void) {
    printf("=== UNION & ENUM ===\n\n");

    // ─── 1. ENUM ─────────────────────────────────────────────────────────
    printf("--- 1. ENUM ---\n");

    enum Mau mau_yeu_thich = LAM;
    printf("  mau_yeu_thich = %d (LAM)\n", mau_yeu_thich);

    const char *ten_mau[] = {"Do", "Cam", "Vang", "Luc", "Lam", "Cham", "Tim"};
    printf("  Ten: %s\n\n", ten_mau[mau_yeu_thich]);

    // Enum trong switch
    enum HttpStatus status = HTTP_NOT_FOUND;
    printf("  HTTP Status %d: ", status);
    switch (status) {
        case HTTP_OK:        printf("OK\n"); break;
        case HTTP_NOT_FOUND: printf("Not Found\n"); break;
        default:             printf("Other\n"); break;
    }

    // Enum flags với bitwise
    enum Quyen {
        DOC    = 1 << 0,  // 001 = 1
        GHI    = 1 << 1,  // 010 = 2
        THUC_THI = 1 << 2 // 100 = 4
    };

    int quyen = DOC | GHI;  // 011 = 3 — quyền đọc + ghi
    printf("\n  Quyen: %d (Doc=%d, Ghi=%d, ThucThi=%d)\n",
           quyen, !!(quyen & DOC), !!(quyen & GHI), !!(quyen & THUC_THI));

    // ─── 2. UNION ────────────────────────────────────────────────────────
    printf("\n--- 2. UNION ---\n");

    union DuLieu dl;

    printf("  sizeof(union DuLieu) = %zu bytes (= max member)\n\n", sizeof(dl));

    // Gán và đọc — CHỈ thành viên cuối cùng gán mới hợp lệ
    dl.so_nguyen = 42;
    printf("  dl.so_nguyen = %d\n", dl.so_nguyen);

    dl.so_thuc = 3.14f;
    printf("  dl.so_thuc   = %.2f\n", dl.so_thuc);
    printf("  dl.so_nguyen = %d (⚠️ GIA TRI SAI — bi ghi de!)\n\n", dl.so_nguyen);

    // Ghi đè bằng chuỗi
    strcpy(dl.chuoi, "Hello Union!");
    printf("  dl.chuoi = %s\n", dl.chuoi);

    // ─── 3. TAGGED UNION ─────────────────────────────────────────────────
    printf("\n--- 3. TAGGED UNION (PATTERN QUAN TRONG) ---\n");

    struct HinhHoc hinh1 = {
        .loai = HINH_TRON,
        .kich_thuoc.tron.ban_kinh = 5.0
    };

    struct HinhHoc hinh2 = {
        .loai = HINH_VUONG,
        .kich_thuoc.vuong.canh = 4.0
    };

    struct HinhHoc hinh3 = {
        .loai = HINH_CN,
        .kich_thuoc.chu_nhat = {.dai = 6.0, .rong = 3.0}
    };

    const char *ten_hinh[] = {"Hinh tron", "Hinh vuong", "Hinh chu nhat"};

    struct HinhHoc ds[] = {hinh1, hinh2, hinh3};
    for (int i = 0; i < 3; i++) {
        printf("  %s: S = %.2f\n", ten_hinh[ds[i].loai],
               tinh_dien_tich(&ds[i]));
    }

    // ─── 4. Union để xem biểu diễn bytes ────────────────────────────────
    printf("\n--- 4. XEM BYTES CUA SO ---\n");

    union {
        float f;
        unsigned char bytes[4];
    } inspector;

    inspector.f = 3.14f;
    printf("  float 3.14 trong bo nho: ");
    for (int i = 3; i >= 0; i--) {
        printf("%02X ", inspector.bytes[i]);
    }
    printf("\n");

    printf("\n=== KET THUC BAI UNION & ENUM ===\n");
    return 0;
}
