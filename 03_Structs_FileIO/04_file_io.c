/*
 * =============================================================================
 *  BÀI 4: FILE I/O (ĐỌC/GHI FILE)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - fopen/fclose, mode mở file
 *     - Đọc/ghi text: fprintf, fscanf, fgets, fputs
 *     - Đọc/ghi binary: fread, fwrite
 *     - fseek, ftell, rewind
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 04_file_io.c -o 04_file_io
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char ten[50];
    int  tuoi;
    float diem;
} SinhVien;

int main(void) {
    printf("=== FILE I/O ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. MỞ/ĐÓNG FILE
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. MO/DONG FILE ---\n");

    /*
     * FILE *fopen(const char *filename, const char *mode);
     *
     * Các mode mở file:
     * ┌──────┬─────────────────────────────────────────────┐
     * │ Mode │ Mô tả                                       │
     * ├──────┼─────────────────────────────────────────────┤
     * │ "r"  │ Đọc (file phải tồn tại)                     │
     * │ "w"  │ Ghi (tạo mới / XÓA file cũ!)                │
     * │ "a"  │ Ghi thêm cuối file (append)                  │
     * │ "r+" │ Đọc + Ghi (file phải tồn tại)               │
     * │ "w+" │ Đọc + Ghi (tạo mới / xóa cũ)               │
     * │ "a+" │ Đọc + Ghi thêm cuối                         │
     * │ "rb" │ Đọc binary                                   │
     * │ "wb" │ Ghi binary                                   │
     * └──────┴─────────────────────────────────────────────┘
     *
     * Trả về NULL nếu mở thất bại
     * LUÔN fclose() khi xong!
     */

    // ─────────────────────────────────────────────────────────────────────
    // 2. GHI FILE TEXT
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. GHI FILE TEXT ---\n");

    FILE *fp = fopen("test_output.txt", "w");
    if (fp == NULL) {
        printf("  LOI: Khong the tao file!\n");
        return 1;
    }

    // fprintf — giống printf nhưng ghi vào file
    fprintf(fp, "=== DANH SACH SINH VIEN ===\n\n");
    fprintf(fp, "%-4s %-20s %-6s %-6s\n", "STT", "Ho ten", "Tuoi", "Diem");
    fprintf(fp, "────────────────────────────────────\n");

    SinhVien ds[] = {
        {"Nguyen Van A", 20, 8.5},
        {"Tran Thi B", 21, 9.2},
        {"Le Van C", 19, 7.8},
        {"Pham Thi D", 22, 8.8},
        {"Hoang Van E", 20, 6.5}
    };
    int n = sizeof(ds) / sizeof(ds[0]);

    for (int i = 0; i < n; i++) {
        fprintf(fp, "%-4d %-20s %-6d %-6.1f\n",
                i + 1, ds[i].ten, ds[i].tuoi, ds[i].diem);
    }

    // fputs — ghi chuỗi (không format)
    fputs("\nKet thuc danh sach.\n", fp);

    fclose(fp);
    printf("  Da ghi 'test_output.txt'\n");

    // ─────────────────────────────────────────────────────────────────────
    // 3. ĐỌC FILE TEXT
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 3. DOC FILE TEXT ---\n");

    fp = fopen("test_output.txt", "r");
    if (fp == NULL) {
        printf("  LOI: Khong the mo file!\n");
        return 1;
    }

    // Cách 1: fgets — đọc từng dòng (AN TOÀN, phổ biến nhất)
    printf("  Noi dung file:\n");
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("    %s", line);  // fgets giữ \n cuối
    }

    fclose(fp);

    // Cách 2: fscanf — đọc theo format
    printf("\n  Doc bang fscanf:\n");
    fp = fopen("test_output.txt", "r");
    if (!fp) return 1;

    // Bỏ qua 4 dòng header
    for (int i = 0; i < 4; i++) {
        fgets(line, sizeof(line), fp);
    }

    // Đọc dữ liệu
    int stt, tuoi;
    char ten[50];
    float diem;
    int count = 0;
    while (fscanf(fp, "%d %49[^\n] %d %f", &stt, ten, &tuoi, &diem) == 4
            || (count < n && fgets(line, sizeof(line), fp))) {
        // Phân tích dòng
        count++;
        if (count > n) break;
    }
    // Đọc lại từ đầu
    rewind(fp);  // Quay lại đầu file

    // fgetc — đọc từng ký tự
    int ch;
    int chars = 0, lines = 0;
    while ((ch = fgetc(fp)) != EOF) {
        chars++;
        if (ch == '\n') lines++;
    }
    printf("    File co %d ky tu, %d dong\n", chars, lines);

    fclose(fp);

    // ─────────────────────────────────────────────────────────────────────
    // 4. APPEND — Ghi thêm cuối file
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 4. APPEND ---\n");

    fp = fopen("test_output.txt", "a");  // Append mode
    if (fp) {
        fprintf(fp, "\n--- Ghi them ---\n");
        fprintf(fp, "Dong nay duoc append!\n");
        fclose(fp);
        printf("  Da append vao file\n");
    }

    // ─────────────────────────────────────────────────────────────────────
    // 5. FILE BINARY
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 5. FILE BINARY ---\n");

    /*
     * fwrite(data, size, count, fp) — ghi binary
     * fread(data, size, count, fp)  — đọc binary
     *
     * Binary nhanh hơn text, giữ chính xác dữ liệu
     * Nhưng không đọc được bằng text editor
     */

    // Ghi struct vào binary file
    fp = fopen("students.bin", "wb");
    if (fp) {
        fwrite(ds, sizeof(SinhVien), n, fp);
        fclose(fp);
        printf("  Da ghi %d sinh vien vao 'students.bin'\n", n);
        printf("  Kich thuoc: %zu bytes\n", sizeof(SinhVien) * n);
    }

    // Đọc struct từ binary file
    fp = fopen("students.bin", "rb");
    if (fp) {
        SinhVien doc[5];
        int so_doc = fread(doc, sizeof(SinhVien), 5, fp);
        fclose(fp);

        printf("  Doc lai %d sinh vien:\n", so_doc);
        for (int i = 0; i < so_doc; i++) {
            printf("    %d. %s, %d tuoi, diem %.1f\n",
                   i + 1, doc[i].ten, doc[i].tuoi, doc[i].diem);
        }
    }

    // ─────────────────────────────────────────────────────────────────────
    // 6. FSEEK, FTELL — Điều khiển vị trí đọc/ghi
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 6. FSEEK & FTELL ---\n");

    /*
     * fseek(fp, offset, origin)
     *   SEEK_SET = từ đầu file
     *   SEEK_CUR = từ vị trí hiện tại
     *   SEEK_END = từ cuối file
     *
     * ftell(fp) → vị trí hiện tại (bytes từ đầu file)
     * rewind(fp) → quay về đầu file
     */

    fp = fopen("students.bin", "rb");
    if (fp) {
        // Đọc sinh viên thứ 3 (index 2)
        fseek(fp, 2 * sizeof(SinhVien), SEEK_SET);
        printf("  Vi tri hien tai: %ld bytes\n", ftell(fp));

        SinhVien sv3;
        fread(&sv3, sizeof(SinhVien), 1, fp);
        printf("  SV thu 3: %s, diem %.1f\n", sv3.ten, sv3.diem);

        // Tính kích thước file
        fseek(fp, 0, SEEK_END);
        long file_size = ftell(fp);
        printf("  Kich thuoc file: %ld bytes\n", file_size);
        printf("  So records: %ld\n", file_size / (long)sizeof(SinhVien));

        fclose(fp);
    }

    // ─── 7. Kiểm tra lỗi ────────────────────────────────────────────────
    printf("\n--- 7. KIEM TRA LOI ---\n");

    fp = fopen("khong_ton_tai.txt", "r");
    if (fp == NULL) {
        perror("  fopen");  // In lỗi hệ thống
        // perror output: "fopen: No such file or directory"
    }

    // Dọn dẹp file tạm
    remove("test_output.txt");
    remove("students.bin");
    printf("  Da xoa file tam\n");

    printf("\n=== KET THUC BAI FILE I/O ===\n");
    return 0;
}
