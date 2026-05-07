/*
 * =============================================================================
 *  BÀI 1: CHƯƠNG TRÌNH C ĐẦU TIÊN — "Hello, World!"
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Hiểu cấu trúc cơ bản của một chương trình C
 *     - Biết cách dùng #include, hàm main(), printf()
 *     - Biết cách biên dịch và chạy chương trình
 *
 *  📦 Biên dịch:
 *     gcc -std=c11 -Wall -Wextra 01_hello.c -o 01_hello
 *     ./01_hello
 *
 * =============================================================================
 */

// ─────────────────────────────────────────────────────────────────────────────
// 1. THƯ VIỆN (HEADER FILES)
// ─────────────────────────────────────────────────────────────────────────────
/*
 * #include là chỉ thị tiền xử lý (preprocessor directive)
 * <stdio.h> = Standard Input/Output — chứa printf(), scanf(), ...
 * Dấu < > nghĩa là tìm file trong thư mục hệ thống
 * Dấu " " nghĩa là tìm file trong thư mục hiện tại (dùng cho file tự tạo)
 */
#include <stdio.h>

// ─────────────────────────────────────────────────────────────────────────────
// 2. HÀM MAIN — ĐIỂM BẮT ĐẦU CỦA MỌI CHƯƠNG TRÌNH C
// ─────────────────────────────────────────────────────────────────────────────
/*
 * Mọi chương trình C đều bắt đầu thực thi từ hàm main()
 *
 * int main(void)  — không nhận tham số
 * int main(int argc, char *argv[])  — nhận tham số dòng lệnh
 *
 * Giá trị trả về:
 *   return 0;  → chương trình kết thúc thành công
 *   return 1;  → chương trình có lỗi (quy ước)
 */
int main(void) {

    // ─── 2.1. In ra màn hình ─────────────────────────────────────────────
    /*
     * printf() = "print formatted" — hàm in dữ liệu ra console
     * \n = ký tự xuống dòng (newline)
     * \t = tab
     * \\ = in dấu \
     * \" = in dấu "
     */
    printf("=== CHAO MUNG BAN DEN VOI NGON NGU C! ===\n\n");

    // ─── 2.2. Các ký tự đặc biệt (Escape Characters) ────────────────────
    printf("Ky tu dac biet:\n");
    printf("  \\n  = Xuong dong\n");
    printf("  \\t  = Tab\t<-- day la tab\n");
    printf("  \\\\  = In dau \\\n");
    printf("  \\\"  = In dau \"\n");
    printf("  \\0  = Ky tu NULL (ket thuc chuoi)\n\n");

    // ─── 2.3. Printf với format specifiers ───────────────────────────────
    /*
     * Format specifiers — định dạng in dữ liệu:
     *   %d  = số nguyên (int)
     *   %f  = số thực (float/double)
     *   %c  = ký tự (char)
     *   %s  = chuỗi (string)
     *   %p  = địa chỉ con trỏ (pointer)
     *   %x  = số hex
     *   %o  = số bát phân
     *   %%  = in dấu %
     */
    printf("Format Specifiers:\n");
    printf("  So nguyen:  %d\n", 42);
    printf("  So thuc:    %f\n", 3.14159);
    printf("  So thuc (2 chu so thap phan): %.2f\n", 3.14159);
    printf("  Ky tu:      %c\n", 'A');
    printf("  Chuoi:      %s\n", "Xin chao!");
    printf("  Hex:        %x\n", 255);       // ff
    printf("  Bat phan:   %o\n", 8);         // 10
    printf("  Phan tram:  %%\n\n");

    // ─── 2.4. Căn chỉnh output ──────────────────────────────────────────
    /*
     * %10d  = căn phải, chiếm 10 ký tự
     * %-10d = căn trái, chiếm 10 ký tự
     * %05d  = đệm số 0 phía trước
     */
    printf("Can chinh output:\n");
    printf("  Can phai:  [%10d]\n", 42);
    printf("  Can trai:  [%-10d]\n", 42);
    printf("  Dem so 0:  [%05d]\n", 42);
    printf("  Can chuoi: [%-15s]\n\n", "Hello");

    // ─── 2.5. Nhiều giá trị trong 1 printf ──────────────────────────────
    int tuoi = 20;
    float diem = 8.5;
    printf("Tuoi: %d, Diem trung binh: %.1f\n\n", tuoi, diem);

    // ─── 2.6. puts() và putchar() ───────────────────────────────────────
    /*
     * puts()    = in chuỗi + tự động xuống dòng (đơn giản hơn printf)
     * putchar() = in 1 ký tự
     */
    puts("Day la puts() — tu dong xuong dong!");
    putchar('C');
    putchar('\n');

    printf("\n=== KET THUC BAI 1 ===\n");

    return 0;  // Trả về 0 = chương trình kết thúc thành công
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 1:
 * =============================================================================
 *
 *  1. Mọi chương trình C bắt đầu từ hàm main()
 *  2. #include <stdio.h> để sử dụng printf(), scanf(), puts()...
 *  3. printf() dùng format specifiers (%d, %f, %c, %s...) để in dữ liệu
 *  4. Escape characters (\n, \t, \\...) để in ký tự đặc biệt
 *  5. return 0 cho biết chương trình kết thúc thành công
 *
 *  🏋️ BÀI TẬP:
 *  1. Viết chương trình in tên, tuổi, quê quán của bạn
 *  2. Viết chương trình in bảng cửu chương số 5 dùng printf
 *  3. Thử in một hình chữ nhật bằng ký tự * với printf
 *
 * =============================================================================
 */
