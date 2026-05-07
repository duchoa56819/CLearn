/*
 * =============================================================================
 *  BÀI 7: CHUỖI KÝ TỰ (STRINGS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Chuỗi trong C = mảng char kết thúc bằng '\0'
 *     - Nhập/xuất chuỗi: scanf, gets, fgets, puts
 *     - Thư viện <string.h>: strlen, strcpy, strcat, strcmp, ...
 *     - Xử lý chuỗi thủ công (không dùng thư viện)
 *     - Mảng chuỗi
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 07_strings.c -o 07_strings
 *
 * =============================================================================
 */

#include <stdio.h>
#include <string.h>  // strlen, strcpy, strcat, strcmp, ...
#include <ctype.h>   // toupper, tolower, isalpha, isdigit, ...

// Prototypes — hàm xử lý chuỗi tự viết
int my_strlen(const char *s);
void my_strcpy(char *dest, const char *src);
void my_strrev(char *s);
int my_strcmp(const char *s1, const char *s2);
int dem_tu(const char *s);
void in_hoa(char *s);

int main(void) {
    printf("=== BAI 7: CHUOI KY TU (STRINGS) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. CHUỖI TRONG C — KHÁI NIỆM CƠ BẢN
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. KHAI NIEM CO BAN ---\n");

    /*
     * Chuỗi trong C = mảng ký tự + ký tự kết thúc '\0' (NULL terminator)
     *
     * "Hello" trong bộ nhớ:
     * ┌───┬───┬───┬───┬───┬────┐
     * │ H │ e │ l │ l │ o │ \0 │
     * └───┴───┴───┴───┴───┴────┘
     *   0   1   2   3   4   5    ← chỉ số
     *
     * ⚠️ Cần n+1 ô nhớ để lưu chuỗi n ký tự (thêm '\0')
     */

    // Các cách khai báo chuỗi
    char s1[] = "Hello";          // Compiler tự thêm '\0', size = 6
    char s2[10] = "World";        // Dư chỗ: "World\0\0\0\0\0"
    char s3[] = {'H', 'i', '\0'}; // Khai báo thủ công — PHẢI có '\0'
    char *s4 = "Pointer string";  // Con trỏ đến chuỗi hằng (read-only!)

    printf("  s1 = \"%s\" (size: %zu, strlen: %zu)\n",
           s1, sizeof(s1), strlen(s1));
    printf("  s2 = \"%s\" (size: %zu, strlen: %zu)\n",
           s2, sizeof(s2), strlen(s2));
    printf("  s3 = \"%s\"\n", s3);
    printf("  s4 = \"%s\" (con tro den chuoi hang)\n\n", s4);

    // ⚠️ KHÁC BIỆT: sizeof vs strlen
    // sizeof = tổng bytes cấp phát (kể cả '\0')
    // strlen = số ký tự THỰC (không tính '\0')

    // ─────────────────────────────────────────────────────────────────────
    // 2. NHẬP CHUỖI
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. NHAP CHUOI ---\n");

    /*
     * scanf("%s", str)  — đọc đến khoảng trắng (KHÔNG đọc cả dòng!)
     * fgets(str, n, stdin) — đọc CẢ DÒNG (kể cả khoảng trắng)
     *                        Đọc tối đa n-1 ký tự, thêm '\0'
     *                        ⚠️ Giữ '\n' cuối dòng!
     *
     * gets() — ĐÃ BỊ LOẠI BỎ (C11+) vì không giới hạn → buffer overflow
     */

    char ten[50];
    printf("  Nhap ten cua ban (dung fgets): ");
    fgets(ten, sizeof(ten), stdin);

    // Xóa '\n' cuối (nếu có) — kỹ thuật phổ biến
    ten[strcspn(ten, "\n")] = '\0';

    printf("  Xin chao, %s!\n\n", ten);

    // ─────────────────────────────────────────────────────────────────────
    // 3. THƯ VIỆN <string.h>
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. THU VIEN <string.h> ---\n");

    // strlen — Độ dài chuỗi
    char str[] = "Hello, World!";
    printf("  strlen(\"%s\") = %zu\n", str, strlen(str));

    // strcpy — Sao chép chuỗi
    char dest[50];
    strcpy(dest, "Copied string");
    printf("  strcpy: dest = \"%s\"\n", dest);

    // strncpy — Sao chép n ký tự (an toàn hơn)
    char safe[10];
    strncpy(safe, "Very long string", sizeof(safe) - 1);
    safe[sizeof(safe) - 1] = '\0';  // Đảm bảo kết thúc '\0'
    printf("  strncpy (9 chars): \"%s\"\n", safe);

    // strcat — Nối chuỗi
    char greeting[50] = "Xin ";
    strcat(greeting, "chao ");
    strcat(greeting, "ban!");
    printf("  strcat: \"%s\"\n", greeting);

    // strncat — Nối n ký tự (an toàn hơn)
    char buf[20] = "Hello";
    strncat(buf, ", World!!!!!!", sizeof(buf) - strlen(buf) - 1);
    printf("  strncat: \"%s\"\n", buf);

    // strcmp — So sánh chuỗi
    /*
     * strcmp(s1, s2):
     *   = 0  nếu s1 == s2
     *   < 0  nếu s1 < s2 (theo thứ tự từ điển)
     *   > 0  nếu s1 > s2
     */
    printf("  strcmp(\"abc\", \"abc\") = %d (bang)\n", strcmp("abc", "abc"));
    printf("  strcmp(\"abc\", \"abd\") = %d (nho hon)\n", strcmp("abc", "abd"));
    printf("  strcmp(\"abd\", \"abc\") = %d (lon hon)\n", strcmp("abd", "abc"));

    // strstr — Tìm chuỗi con
    char haystack[] = "Hello World, Hello C!";
    char *found = strstr(haystack, "World");
    if (found) {
        printf("  strstr: Tim thay \"World\" tai vi tri %ld\n",
               found - haystack);
    }

    // strchr — Tìm ký tự đầu tiên
    char *ch = strchr(haystack, 'W');
    if (ch) {
        printf("  strchr: Tim 'W' tai vi tri %ld\n", ch - haystack);
    }

    // strtok — Tách chuỗi theo dấu phân cách
    printf("\n  strtok - Tach chuoi:\n");
    char csv[] = "Tuan,20,TP.HCM,IT";
    char *token = strtok(csv, ",");
    int field = 0;
    const char *fields[] = {"Ten", "Tuoi", "Thanh pho", "Nganh"};
    while (token != NULL) {
        printf("    %s: %s\n", fields[field++], token);
        token = strtok(NULL, ",");  // Gọi tiếp với NULL
    }

    // ─────────────────────────────────────────────────────────────────────
    // 4. THƯ VIỆN <ctype.h> — XỬ LÝ KÝ TỰ
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 4. THU VIEN <ctype.h> ---\n");

    char test_char = 'a';
    printf("  Ky tu '%c':\n", test_char);
    printf("    isalpha: %d (la chu cai?)\n", isalpha(test_char) != 0);
    printf("    isdigit: %d (la so?)\n", isdigit(test_char) != 0);
    printf("    islower: %d (la chu thuong?)\n", islower(test_char) != 0);
    printf("    isupper: %d (la chu hoa?)\n", isupper(test_char) != 0);
    printf("    toupper: '%c'\n", toupper(test_char));

    // ─────────────────────────────────────────────────────────────────────
    // 5. XỬ LÝ CHUỖI THỦ CÔNG (không dùng thư viện)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 5. XU LY CHUOI THU CONG ---\n");

    // Tự viết strlen
    char test[] = "Lap trinh C";
    printf("  my_strlen(\"%s\") = %d\n", test, my_strlen(test));

    // Tự viết strcpy
    char copy[50];
    my_strcpy(copy, test);
    printf("  my_strcpy: \"%s\"\n", copy);

    // Tự viết strcmp
    printf("  my_strcmp(\"abc\", \"abc\") = %d\n", my_strcmp("abc", "abc"));
    printf("  my_strcmp(\"abc\", \"abd\") = %d\n", my_strcmp("abc", "abd"));

    // Đảo ngược chuỗi
    char rev_str[] = "Hello World";
    printf("  Truoc dao nguoc: \"%s\"\n", rev_str);
    my_strrev(rev_str);
    printf("  Sau dao nguoc:   \"%s\"\n", rev_str);

    // Đếm từ
    char sentence[] = "  Hoc  lap  trinh  C  rat  vui  ";
    printf("  Dem tu trong \"%s\": %d tu\n", sentence, dem_tu(sentence));

    // Chuyển in hoa
    char lower[] = "hello world 123";
    printf("  Truoc in hoa: \"%s\"\n", lower);
    in_hoa(lower);
    printf("  Sau in hoa:   \"%s\"\n", lower);

    // ─────────────────────────────────────────────────────────────────────
    // 6. MẢNG CHUỖI (Array of Strings)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 6. MANG CHUOI ---\n");

    // Cách 1: Mảng 2D char
    char names[5][20] = {
        "Alice",
        "Bob",
        "Charlie",
        "Diana",
        "Eve"
    };

    printf("  Danh sach (mang 2D):\n");
    for (int i = 0; i < 5; i++) {
        printf("    %d. %s\n", i + 1, names[i]);
    }

    // Cách 2: Mảng con trỏ (tiết kiệm bộ nhớ hơn)
    const char *colors[] = {"Red", "Green", "Blue", "Yellow", "Purple"};
    int num_colors = sizeof(colors) / sizeof(colors[0]);

    printf("\n  Mau sac (mang con tro):\n");
    for (int i = 0; i < num_colors; i++) {
        printf("    %d. %s\n", i + 1, colors[i]);
    }

    // Sắp xếp mảng chuỗi (Bubble Sort trên chuỗi)
    char sort_names[5][20];
    for (int i = 0; i < 5; i++) {
        strcpy(sort_names[i], names[i]);
    }

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4 - i; j++) {
            if (strcmp(sort_names[j], sort_names[j + 1]) > 0) {
                char temp[20];
                strcpy(temp, sort_names[j]);
                strcpy(sort_names[j], sort_names[j + 1]);
                strcpy(sort_names[j + 1], temp);
            }
        }
    }

    printf("\n  Sau sap xep theo ABC:\n");
    for (int i = 0; i < 5; i++) {
        printf("    %d. %s\n", i + 1, sort_names[i]);
    }

    printf("\n=== KET THUC BAI 7 ===\n");
    return 0;
}

// ─────────────────────────────────────────────────────────────────────────────
// ĐỊNH NGHĨA CÁC HÀM
// ─────────────────────────────────────────────────────────────────────────────

// Tự viết strlen
int my_strlen(const char *s) {
    int len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

// Tự viết strcpy
void my_strcpy(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';  // Đừng quên '\0'!
}

// Tự viết strcmp
int my_strcmp(const char *s1, const char *s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

// Đảo ngược chuỗi
void my_strrev(char *s) {
    int len = my_strlen(s);
    for (int i = 0; i < len / 2; i++) {
        char temp = s[i];
        s[i] = s[len - 1 - i];
        s[len - 1 - i] = temp;
    }
}

// Đếm số từ trong chuỗi
int dem_tu(const char *s) {
    int count = 0;
    int in_word = 0;

    while (*s) {
        if (*s == ' ' || *s == '\t' || *s == '\n') {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            count++;
        }
        s++;
    }
    return count;
}

// Chuyển tất cả thành chữ hoa
void in_hoa(char *s) {
    while (*s) {
        if (*s >= 'a' && *s <= 'z') {
            *s = *s - 'a' + 'A';  // Hoặc dùng toupper(*s)
        }
        s++;
    }
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 7:
 * =============================================================================
 *
 *  1. Chuỗi C = mảng char + '\0' (NULL terminator)
 *  2. Dùng fgets() thay scanf() khi đọc cả dòng
 *  3. strlen, strcpy, strcat, strcmp, strstr, strtok — hàm chuỗi quan trọng
 *  4. strncpy, strncat — phiên bản an toàn (giới hạn ký tự)
 *  5. Mảng chuỗi: char arr[n][max_len] hoặc char *arr[]
 *  6. Luôn kiểm tra tràn bộ đệm (buffer overflow) khi xử lý chuỗi!
 *
 *  🏋️ BÀI TẬP:
 *  1. Kiểm tra chuỗi palindrome (đọc xuôi = đọc ngược)
 *  2. Đếm số lần xuất hiện của 1 ký tự trong chuỗi
 *  3. Tìm và thay thế chuỗi con (tự viết, không dùng thư viện)
 *  4. Viết hàm cắt khoảng trắng đầu/cuối chuỗi (trim)
 *
 * =============================================================================
 */
