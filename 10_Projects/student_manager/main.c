/*
 * =============================================================================
 *  DỰ ÁN: QUẢN LÝ SINH VIÊN (Student Manager)
 * =============================================================================
 *
 *  Tổng hợp kiến thức: struct, mảng, file I/O, menu, con trỏ,
 *  cấp phát động, sắp xếp, tìm kiếm
 *
 *  Chức năng:
 *    1. Thêm sinh viên
 *    2. Hiển thị danh sách
 *    3. Tìm kiếm (theo tên / MSSV)
 *    4. Sắp xếp (theo tên / điểm)
 *    5. Xóa sinh viên
 *    6. Thống kê
 *    7. Lưu/Đọc file
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra main.c -o student_manager
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ═══════════════════════════════════════════════════════════════════════════
// CẤU TRÚC DỮ LIỆU
// ═══════════════════════════════════════════════════════════════════════════

#define MAX_SV     100
#define MAX_TEN    50
#define MAX_LOP    20
#define FILE_NAME  "sinhvien.dat"

typedef struct {
    int  mssv;
    char ho_ten[MAX_TEN];
    char lop[MAX_LOP];
    float diem_toan;
    float diem_ly;
    float diem_hoa;
    float diem_tb;
} SinhVien;

typedef struct {
    SinhVien ds[MAX_SV];
    int count;
} Database;

// ═══════════════════════════════════════════════════════════════════════════
// FUNCTION PROTOTYPES
// ═══════════════════════════════════════════════════════════════════════════

void menu(void);
void them_sv(Database *db);
void hien_thi(const Database *db);
void tim_kiem(const Database *db);
void sap_xep(Database *db);
void xoa_sv(Database *db);
void thong_ke(const Database *db);
void luu_file(const Database *db);
void doc_file(Database *db);
void in_sv(const SinhVien *sv, int stt);
void in_header(void);
void in_separator(void);
float tinh_dtb(const SinhVien *sv);
const char* xep_loai(float dtb);
void clear_input(void);

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════

int main(void) {
    Database db = {.count = 0};

    // Tự động đọc file khi khởi động
    doc_file(&db);

    int choice;
    do {
        menu();
        printf("  Lua chon: ");
        if (scanf("%d", &choice) != 1) {
            clear_input();
            choice = -1;
        }
        clear_input();

        printf("\n");
        switch (choice) {
            case 1: them_sv(&db);    break;
            case 2: hien_thi(&db);   break;
            case 3: tim_kiem(&db);   break;
            case 4: sap_xep(&db);   break;
            case 5: xoa_sv(&db);    break;
            case 6: thong_ke(&db);  break;
            case 7: luu_file(&db);  break;
            case 8: doc_file(&db);  break;
            case 0:
                luu_file(&db);
                printf("  Da luu du lieu. Tam biet!\n");
                break;
            default:
                printf("  Lua chon khong hop le!\n");
        }
        printf("\n");
    } while (choice != 0);

    return 0;
}

// ═══════════════════════════════════════════════════════════════════════════
// HIỂN THỊ MENU
// ═══════════════════════════════════════════════════════════════════════════

void menu(void) {
    printf("  ╔══════════════════════════════════════╗\n");
    printf("  ║     QUAN LY SINH VIEN v1.0          ║\n");
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║  1. Them sinh vien                   ║\n");
    printf("  ║  2. Hien thi danh sach               ║\n");
    printf("  ║  3. Tim kiem                          ║\n");
    printf("  ║  4. Sap xep                           ║\n");
    printf("  ║  5. Xoa sinh vien                    ║\n");
    printf("  ║  6. Thong ke                          ║\n");
    printf("  ║  7. Luu file                          ║\n");
    printf("  ║  8. Doc file                          ║\n");
    printf("  ║  0. Thoat                             ║\n");
    printf("  ╚══════════════════════════════════════╝\n");
}

// ═══════════════════════════════════════════════════════════════════════════
// THÊM SINH VIÊN
// ═══════════════════════════════════════════════════════════════════════════

void them_sv(Database *db) {
    if (db->count >= MAX_SV) {
        printf("  Danh sach da day (%d/%d)!\n", db->count, MAX_SV);
        return;
    }

    SinhVien *sv = &db->ds[db->count];

    printf("  --- THEM SINH VIEN ---\n");
    printf("  MSSV: ");
    scanf("%d", &sv->mssv);
    clear_input();

    // Kiểm tra trùng MSSV
    for (int i = 0; i < db->count; i++) {
        if (db->ds[i].mssv == sv->mssv) {
            printf("  LOI: MSSV %d da ton tai!\n", sv->mssv);
            return;
        }
    }

    printf("  Ho ten: ");
    fgets(sv->ho_ten, MAX_TEN, stdin);
    sv->ho_ten[strcspn(sv->ho_ten, "\n")] = '\0';

    printf("  Lop: ");
    fgets(sv->lop, MAX_LOP, stdin);
    sv->lop[strcspn(sv->lop, "\n")] = '\0';

    printf("  Diem Toan: "); scanf("%f", &sv->diem_toan);
    printf("  Diem Ly:   "); scanf("%f", &sv->diem_ly);
    printf("  Diem Hoa:  "); scanf("%f", &sv->diem_hoa);

    sv->diem_tb = tinh_dtb(sv);
    db->count++;

    printf("  => Da them: %s (DTB: %.2f - %s)\n",
           sv->ho_ten, sv->diem_tb, xep_loai(sv->diem_tb));
}

// ═══════════════════════════════════════════════════════════════════════════
// HIỂN THỊ
// ═══════════════════════════════════════════════════════════════════════════

void in_header(void) {
    printf("  %-4s %-8s %-20s %-10s %-6s %-6s %-6s %-6s %-10s\n",
           "STT", "MSSV", "Ho ten", "Lop", "Toan", "Ly", "Hoa", "DTB", "Xep loai");
    in_separator();
}

void in_separator(void) {
    printf("  ");
    for (int i = 0; i < 80; i++) printf("-");
    printf("\n");
}

void in_sv(const SinhVien *sv, int stt) {
    printf("  %-4d %-8d %-20s %-10s %-6.1f %-6.1f %-6.1f %-6.2f %-10s\n",
           stt, sv->mssv, sv->ho_ten, sv->lop,
           sv->diem_toan, sv->diem_ly, sv->diem_hoa,
           sv->diem_tb, xep_loai(sv->diem_tb));
}

void hien_thi(const Database *db) {
    if (db->count == 0) {
        printf("  Danh sach rong!\n");
        return;
    }
    printf("  --- DANH SACH SINH VIEN (%d) ---\n", db->count);
    in_header();
    for (int i = 0; i < db->count; i++) {
        in_sv(&db->ds[i], i + 1);
    }
    in_separator();
}

// ═══════════════════════════════════════════════════════════════════════════
// TÌM KIẾM
// ═══════════════════════════════════════════════════════════════════════════

void tim_kiem(const Database *db) {
    printf("  Tim theo: 1) MSSV  2) Ten\n  Chon: ");
    int opt; scanf("%d", &opt); clear_input();

    int found = 0;

    if (opt == 1) {
        int mssv;
        printf("  Nhap MSSV: "); scanf("%d", &mssv);
        for (int i = 0; i < db->count; i++) {
            if (db->ds[i].mssv == mssv) {
                if (!found) in_header();
                in_sv(&db->ds[i], i + 1);
                found++;
            }
        }
    } else {
        char keyword[MAX_TEN];
        printf("  Nhap tu khoa: "); fgets(keyword, MAX_TEN, stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        // Tìm kiếm không phân biệt hoa/thường
        for (int i = 0; i < db->count; i++) {
            char ten_lower[MAX_TEN], key_lower[MAX_TEN];
            strcpy(ten_lower, db->ds[i].ho_ten);
            strcpy(key_lower, keyword);
            for (int j = 0; ten_lower[j]; j++) ten_lower[j] = tolower(ten_lower[j]);
            for (int j = 0; key_lower[j]; j++) key_lower[j] = tolower(key_lower[j]);

            if (strstr(ten_lower, key_lower)) {
                if (!found) in_header();
                in_sv(&db->ds[i], i + 1);
                found++;
            }
        }
    }

    if (!found) printf("  Khong tim thay!\n");
    else printf("  Tim thay %d ket qua\n", found);
}

// ═══════════════════════════════════════════════════════════════════════════
// SẮP XẾP
// ═══════════════════════════════════════════════════════════════════════════

void sap_xep(Database *db) {
    if (db->count < 2) { printf("  Khong du du lieu de sap xep!\n"); return; }

    printf("  Sap xep theo: 1) Ten  2) Diem TB (giam)  3) MSSV\n  Chon: ");
    int opt; scanf("%d", &opt);

    for (int i = 0; i < db->count - 1; i++) {
        for (int j = 0; j < db->count - 1 - i; j++) {
            int swap = 0;
            switch (opt) {
                case 1: swap = strcmp(db->ds[j].ho_ten, db->ds[j+1].ho_ten) > 0; break;
                case 2: swap = db->ds[j].diem_tb < db->ds[j+1].diem_tb; break;
                case 3: swap = db->ds[j].mssv > db->ds[j+1].mssv; break;
            }
            if (swap) {
                SinhVien temp = db->ds[j];
                db->ds[j] = db->ds[j+1];
                db->ds[j+1] = temp;
            }
        }
    }

    printf("  Da sap xep!\n");
    hien_thi(db);
}

// ═══════════════════════════════════════════════════════════════════════════
// XÓA
// ═══════════════════════════════════════════════════════════════════════════

void xoa_sv(Database *db) {
    int mssv;
    printf("  Nhap MSSV can xoa: "); scanf("%d", &mssv);

    for (int i = 0; i < db->count; i++) {
        if (db->ds[i].mssv == mssv) {
            printf("  Xoa: %s (MSSV: %d)? (y/n): ", db->ds[i].ho_ten, mssv);
            clear_input();
            char confirm;
            scanf("%c", &confirm);
            if (confirm == 'y' || confirm == 'Y') {
                for (int j = i; j < db->count - 1; j++) {
                    db->ds[j] = db->ds[j+1];
                }
                db->count--;
                printf("  Da xoa!\n");
            } else {
                printf("  Huy xoa.\n");
            }
            return;
        }
    }
    printf("  Khong tim thay MSSV %d!\n", mssv);
}

// ═══════════════════════════════════════════════════════════════════════════
// THỐNG KÊ
// ═══════════════════════════════════════════════════════════════════════════

void thong_ke(const Database *db) {
    if (db->count == 0) { printf("  Khong co du lieu!\n"); return; }

    int xuat_sac = 0, gioi = 0, kha = 0, tb = 0, yeu = 0;
    float tong = 0, max_diem = 0, min_diem = 10;
    int max_idx = 0, min_idx = 0;

    for (int i = 0; i < db->count; i++) {
        float d = db->ds[i].diem_tb;
        tong += d;
        if (d > max_diem) { max_diem = d; max_idx = i; }
        if (d < min_diem) { min_diem = d; min_idx = i; }
        if (d >= 9.0) xuat_sac++;
        else if (d >= 8.0) gioi++;
        else if (d >= 7.0) kha++;
        else if (d >= 5.0) tb++;
        else yeu++;
    }

    printf("  ╔══════════════ THONG KE ══════════════╗\n");
    printf("  ║ Tong sinh vien:  %-20d ║\n", db->count);
    printf("  ║ Diem TB lop:     %-20.2f ║\n", tong / db->count);
    printf("  ║ Cao nhat: %-12s %-8.2f ║\n", db->ds[max_idx].ho_ten, max_diem);
    printf("  ║ Thap nhat: %-11s %-8.2f ║\n", db->ds[min_idx].ho_ten, min_diem);
    printf("  ╠══════════════════════════════════════╣\n");
    printf("  ║ Xuat sac (>=9.0):  %-4d (%5.1f%%)    ║\n", xuat_sac, xuat_sac*100.0/db->count);
    printf("  ║ Gioi     (>=8.0):  %-4d (%5.1f%%)    ║\n", gioi, gioi*100.0/db->count);
    printf("  ║ Kha      (>=7.0):  %-4d (%5.1f%%)    ║\n", kha, kha*100.0/db->count);
    printf("  ║ TB       (>=5.0):  %-4d (%5.1f%%)    ║\n", tb, tb*100.0/db->count);
    printf("  ║ Yeu      (<5.0):   %-4d (%5.1f%%)    ║\n", yeu, yeu*100.0/db->count);
    printf("  ╚══════════════════════════════════════╝\n");
}

// ═══════════════════════════════════════════════════════════════════════════
// LƯU/ĐỌC FILE
// ═══════════════════════════════════════════════════════════════════════════

void luu_file(const Database *db) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) { perror("  Loi luu file"); return; }
    fwrite(&db->count, sizeof(int), 1, fp);
    fwrite(db->ds, sizeof(SinhVien), db->count, fp);
    fclose(fp);
    printf("  Da luu %d sinh vien vao '%s'\n", db->count, FILE_NAME);
}

void doc_file(Database *db) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) { printf("  Chua co file du lieu.\n"); return; }
    fread(&db->count, sizeof(int), 1, fp);
    fread(db->ds, sizeof(SinhVien), db->count, fp);
    fclose(fp);
    printf("  Da doc %d sinh vien tu '%s'\n", db->count, FILE_NAME);
}

// ═══════════════════════════════════════════════════════════════════════════
// HELPER FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════════

float tinh_dtb(const SinhVien *sv) {
    return (sv->diem_toan + sv->diem_ly + sv->diem_hoa) / 3.0f;
}

const char* xep_loai(float dtb) {
    if (dtb >= 9.0) return "Xuat sac";
    if (dtb >= 8.0) return "Gioi";
    if (dtb >= 7.0) return "Kha";
    if (dtb >= 5.0) return "TB";
    return "Yeu";
}

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
