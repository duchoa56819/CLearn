/*
 * =============================================================================
 *  BÀI 1: STRUCT (CẤU TRÚC)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Khai báo và sử dụng struct
 *     - Nested struct, mảng struct
 *     - Con trỏ đến struct, toán tử ->
 *     - Truyền struct vào hàm
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 01_structs.c -o 01_structs
 *
 * =============================================================================
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ─────────────────────────────────────────────────────────────────────────────
// 1. KHAI BÁO STRUCT
// ─────────────────────────────────────────────────────────────────────────────
/*
 * Struct = kiểu dữ liệu TỰ ĐỊNH NGHĨA
 * Gom nhiều biến KHÁC KIỂU vào 1 nhóm
 * Giống "bản ghi" (record) trong cơ sở dữ liệu
 */

// Khai báo struct
struct SinhVien {
    char ho_ten[50];
    int  mssv;
    float diem_tb;
    char lop[20];
};

// Struct lồng nhau (nested struct)
struct DiaChi {
    char duong[100];
    char thanh_pho[50];
    int  ma_buu_dien;
};

struct NhanVien {
    char        ho_ten[50];
    int         tuoi;
    double      luong;
    struct DiaChi dia_chi;  // Nested struct
};

// ─── Prototypes ──────────────────────────────────────────────────────────
void in_sv(const struct SinhVien *sv);
void in_nv(const struct NhanVien *nv);
struct SinhVien tao_sv(const char *ten, int mssv, float diem, const char *lop);
void sap_xep_sv(struct SinhVien arr[], int n);

// ─────────────────────────────────────────────────────────────────────────────
int main(void) {
    printf("=== STRUCT (CAU TRUC) ===\n\n");

    // ─── 1. Tạo và khởi tạo struct ──────────────────────────────────────
    printf("--- 1. TAO VA KHOI TAO ---\n");

    // Cách 1: Khai báo rồi gán từng field
    struct SinhVien sv1;
    strcpy(sv1.ho_ten, "Nguyen Van A");
    sv1.mssv = 20210001;
    sv1.diem_tb = 8.5;
    strcpy(sv1.lop, "CNTT-K66");

    // Cách 2: Khởi tạo khi khai báo
    struct SinhVien sv2 = {"Tran Thi B", 20210002, 9.2, "CNTT-K66"};

    // Cách 3: Designated initializers (C99+)
    struct SinhVien sv3 = {
        .ho_ten = "Le Van C",
        .mssv = 20210003,
        .diem_tb = 7.8,
        .lop = "DTVT-K66"
    };

    printf("  SV1: "); in_sv(&sv1);
    printf("  SV2: "); in_sv(&sv2);
    printf("  SV3: "); in_sv(&sv3);

    // ─── 2. Truy cập thành viên ─────────────────────────────────────────
    printf("\n--- 2. TRUY CAP THANH VIEN ---\n");

    /*
     * Toán tử . (dot): truy cập qua biến struct
     *   sv1.ho_ten
     *
     * Toán tử -> (arrow): truy cập qua CON TRỎ struct
     *   ptr->ho_ten  ≡  (*ptr).ho_ten
     */

    printf("  sv1.ho_ten  = %s\n", sv1.ho_ten);
    printf("  sv1.diem_tb = %.1f\n", sv1.diem_tb);

    // Con trỏ đến struct
    struct SinhVien *ptr = &sv2;
    printf("  ptr->ho_ten = %s (dung ->)\n", ptr->ho_ten);
    printf("  (*ptr).mssv = %d (tuong duong)\n", (*ptr).mssv);

    // ─── 3. Nested Struct ────────────────────────────────────────────────
    printf("\n--- 3. NESTED STRUCT ---\n");

    struct NhanVien nv = {
        .ho_ten = "Pham Van D",
        .tuoi = 30,
        .luong = 15000000,
        .dia_chi = {
            .duong = "123 Nguyen Hue",
            .thanh_pho = "TP.HCM",
            .ma_buu_dien = 70000
        }
    };

    in_nv(&nv);

    // Truy cập nested struct
    printf("  Thanh pho: %s\n", nv.dia_chi.thanh_pho);

    // Qua con trỏ
    struct NhanVien *nv_ptr = &nv;
    printf("  Duong (qua ptr): %s\n", nv_ptr->dia_chi.duong);

    // ─── 4. Mảng struct ─────────────────────────────────────────────────
    printf("\n--- 4. MANG STRUCT ---\n");

    struct SinhVien ds[] = {
        {"Nguyen Van A", 1001, 8.5, "CNTT"},
        {"Tran Thi B",   1002, 9.2, "CNTT"},
        {"Le Van C",     1003, 7.0, "DTVT"},
        {"Pham Thi D",   1004, 8.8, "CNTT"},
        {"Hoang Van E",  1005, 6.5, "DTVT"},
    };
    int n = sizeof(ds) / sizeof(ds[0]);

    printf("  Danh sach sinh vien:\n");
    printf("  %-4s %-20s %-8s %-8s %s\n",
           "STT", "Ho ten", "MSSV", "Diem TB", "Lop");
    printf("  ────────────────────────────────────────────────\n");
    for (int i = 0; i < n; i++) {
        printf("  %-4d %-20s %-8d %-8.1f %s\n",
               i + 1, ds[i].ho_ten, ds[i].mssv, ds[i].diem_tb, ds[i].lop);
    }

    // Tính điểm trung bình lớp
    float tong = 0;
    for (int i = 0; i < n; i++) tong += ds[i].diem_tb;
    printf("\n  Diem TB lop: %.2f\n", tong / n);

    // Tìm SV có điểm cao nhất
    int max_idx = 0;
    for (int i = 1; i < n; i++) {
        if (ds[i].diem_tb > ds[max_idx].diem_tb) max_idx = i;
    }
    printf("  SV diem cao nhat: %s (%.1f)\n",
           ds[max_idx].ho_ten, ds[max_idx].diem_tb);

    // ─── 5. Sắp xếp mảng struct ────────────────────────────────────────
    printf("\n--- 5. SAP XEP MANG STRUCT ---\n");

    sap_xep_sv(ds, n);

    printf("  Sau sap xep theo diem (giam dan):\n");
    for (int i = 0; i < n; i++) {
        printf("    %d. %s — %.1f\n", i + 1, ds[i].ho_ten, ds[i].diem_tb);
    }

    // ─── 6. Cấp phát struct động ────────────────────────────────────────
    printf("\n--- 6. STRUCT DONG ---\n");

    struct SinhVien *sv_heap = (struct SinhVien*)malloc(sizeof(struct SinhVien));
    if (sv_heap) {
        strcpy(sv_heap->ho_ten, "Malloc Student");
        sv_heap->mssv = 9999;
        sv_heap->diem_tb = 10.0;
        strcpy(sv_heap->lop, "VIP");

        printf("  SV dong: ");
        in_sv(sv_heap);

        free(sv_heap);
        sv_heap = NULL;
    }

    // Mảng struct động
    int num = 3;
    struct SinhVien *ds_dong = (struct SinhVien*)calloc(num, sizeof(struct SinhVien));
    if (ds_dong) {
        for (int i = 0; i < num; i++) {
            snprintf(ds_dong[i].ho_ten, 50, "SV Dong %d", i + 1);
            ds_dong[i].mssv = 2000 + i;
            ds_dong[i].diem_tb = 7.0 + i;
            strcpy(ds_dong[i].lop, "DYN");
        }

        printf("\n  Mang struct dong:\n");
        for (int i = 0; i < num; i++) {
            printf("    "); in_sv(&ds_dong[i]);
        }

        free(ds_dong);
        ds_dong = NULL;
    }

    // ─── 7. Hàm trả về struct ──────────────────────────────────────────
    printf("\n--- 7. HAM TRA VE STRUCT ---\n");

    struct SinhVien sv_new = tao_sv("Factory Student", 7777, 9.9, "FAC");
    printf("  Struct tu ham: ");
    in_sv(&sv_new);

    printf("\n=== KET THUC BAI STRUCT ===\n");
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// ĐỊNH NGHĨA HÀM
// ─────────────────────────────────────────────────────────────────────────────

void in_sv(const struct SinhVien *sv) {
    printf("%s (MSSV: %d, Diem: %.1f, Lop: %s)\n",
           sv->ho_ten, sv->mssv, sv->diem_tb, sv->lop);
}

void in_nv(const struct NhanVien *nv) {
    printf("  NV: %s, %d tuoi, Luong: %.0f\n",
           nv->ho_ten, nv->tuoi, nv->luong);
    printf("  Dia chi: %s, %s (%d)\n",
           nv->dia_chi.duong, nv->dia_chi.thanh_pho,
           nv->dia_chi.ma_buu_dien);
}

struct SinhVien tao_sv(const char *ten, int mssv, float diem, const char *lop) {
    struct SinhVien sv;
    strncpy(sv.ho_ten, ten, sizeof(sv.ho_ten) - 1);
    sv.ho_ten[sizeof(sv.ho_ten) - 1] = '\0';
    sv.mssv = mssv;
    sv.diem_tb = diem;
    strncpy(sv.lop, lop, sizeof(sv.lop) - 1);
    sv.lop[sizeof(sv.lop) - 1] = '\0';
    return sv;  // Trả về bản sao (copy)
}

void sap_xep_sv(struct SinhVien arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j].diem_tb < arr[j + 1].diem_tb) {
                struct SinhVien temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
