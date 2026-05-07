/*
 * =============================================================================
 *  BÀI 3: TOÁN TỬ (OPERATORS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Nắm vững tất cả các loại toán tử trong C
 *     - Hiểu thứ tự ưu tiên toán tử (operator precedence)
 *     - Toán tử bitwise — thao tác bit
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 03_operators.c -o 03_operators
 *
 * =============================================================================
 */

#include <stdio.h>
#include <stdbool.h>

int main(void) {
    printf("=== BAI 3: TOAN TU (OPERATORS) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. TOÁN TỬ SỐ HỌC (Arithmetic Operators)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. TOAN TU SO HOC ---\n");

    int a = 17, b = 5;

    printf("  a = %d, b = %d\n", a, b);
    printf("  a + b  = %d    (Cong)\n", a + b);
    printf("  a - b  = %d   (Tru)\n", a - b);
    printf("  a * b  = %d   (Nhan)\n", a * b);
    printf("  a / b  = %d    (Chia nguyen — mat du!)\n", a / b);
    printf("  a %% b  = %d    (Chia lay du — modulo)\n", a % b);

    // ⚠️ Chia số thực vs chia số nguyên
    printf("\n  Chia so nguyen: 7/2 = %d\n", 7/2);       // 3
    printf("  Chia so thuc:   7.0/2 = %.1f\n", 7.0/2);   // 3.5
    printf("  Ep kieu:        (float)7/2 = %.1f\n\n", (float)7/2);

    // ─────────────────────────────────────────────────────────────────────
    // 2. TOÁN TỬ GÁN (Assignment Operators)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. TOAN TU GAN ---\n");

    int x = 10;
    printf("  x = %d\n", x);

    x += 5;    // x = x + 5
    printf("  x += 5  => x = %d\n", x);

    x -= 3;    // x = x - 3
    printf("  x -= 3  => x = %d\n", x);

    x *= 2;    // x = x * 2
    printf("  x *= 2  => x = %d\n", x);

    x /= 4;    // x = x / 4
    printf("  x /= 4  => x = %d\n", x);

    x %= 3;    // x = x % 3
    printf("  x %%= 3  => x = %d\n\n", x);

    // ─────────────────────────────────────────────────────────────────────
    // 3. TOÁN TỬ TĂNG/GIẢM (Increment/Decrement)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. TANG/GIAM (++/--) ---\n");

    int n = 5;
    printf("  n = %d\n", n);

    /*
     * TIỀN TỐ (prefix): ++n → tăng TRƯỚC, rồi dùng giá trị
     * HẬU TỐ (postfix): n++ → dùng giá trị TRƯỚC, rồi tăng
     */
    printf("  ++n = %d (tang truoc, roi dung)\n", ++n);  // n=6, in 6
    printf("  n++ = %d (dung truoc, roi tang)\n", n++);  // in 6, rồi n=7
    printf("  n hien tai = %d\n", n);                    // n=7

    printf("  --n = %d\n", --n);  // n=6
    printf("  n-- = %d\n", n--);  // in 6, rồi n=5
    printf("  n hien tai = %d\n\n", n);

    // ─────────────────────────────────────────────────────────────────────
    // 4. TOÁN TỬ SO SÁNH (Comparison/Relational Operators)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. TOAN TU SO SANH ---\n");

    int p = 10, q = 20;
    printf("  p = %d, q = %d\n", p, q);

    /*
     * Kết quả so sánh luôn là 0 (false) hoặc 1 (true)
     */
    printf("  p == q  => %d (bang nhau?)\n", p == q);
    printf("  p != q  => %d (khac nhau?)\n", p != q);
    printf("  p > q   => %d (lon hon?)\n", p > q);
    printf("  p < q   => %d (nho hon?)\n", p < q);
    printf("  p >= q  => %d (lon hon hoac bang?)\n", p >= q);
    printf("  p <= q  => %d (nho hon hoac bang?)\n\n", p <= q);

    // ─────────────────────────────────────────────────────────────────────
    // 5. TOÁN TỬ LOGIC (Logical Operators)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 5. TOAN TU LOGIC ---\n");

    /*
     * && = AND (và) — true khi CẢ HAI true
     * || = OR (hoặc) — true khi ÍT NHẤT MỘT true
     * !  = NOT (phủ định) — đảo ngược
     *
     * Bảng chân trị:
     * ┌───┬───┬───────┬───────┬────┐
     * │ A │ B │ A&&B  │ A||B  │ !A │
     * ├───┼───┼───────┼───────┼────┤
     * │ 0 │ 0 │   0   │   0   │  1 │
     * │ 0 │ 1 │   0   │   1   │  1 │
     * │ 1 │ 0 │   0   │   1   │  0 │
     * │ 1 │ 1 │   1   │   1   │  0 │
     * └───┴───┴───────┴───────┴────┘
     */

    bool t = true, f = false;
    printf("  true && true   = %d\n", t && t);
    printf("  true && false  = %d\n", t && f);
    printf("  true || false  = %d\n", t || f);
    printf("  false || false = %d\n", f || f);
    printf("  !true          = %d\n", !t);
    printf("  !false         = %d\n", !f);

    // Short-circuit evaluation (đánh giá lười)
    // && : Nếu vế trái false → KHÔNG kiểm tra vế phải
    // || : Nếu vế trái true → KHÔNG kiểm tra vế phải
    int val = 0;
    if (val != 0 && 10/val > 1) {
        // 10/val KHÔNG được thực thi vì val==0 (short-circuit)
        printf("  Khong bao gio vao day\n");
    }
    printf("  Short-circuit: Tranh chia cho 0 thanh cong!\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 6. TOÁN TỬ TERNARY (Conditional Operator)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 6. TOAN TU TERNARY ---\n");

    /*
     * Cú pháp: dieu_kien ? gia_tri_true : gia_tri_false
     * Viết gọn cho if-else đơn giản
     */
    int tuoi = 20;
    const char* ket_qua = (tuoi >= 18) ? "Nguoi lon" : "Tre em";
    printf("  Tuoi %d: %s\n", tuoi, ket_qua);

    int m = 10, m2 = 20;
    int max = (m > m2) ? m : m2;
    printf("  Max(%d, %d) = %d\n", m, m2, max);

    int so = -5;
    int tri_tuyet_doi = (so < 0) ? -so : so;
    printf("  |%d| = %d\n\n", so, tri_tuyet_doi);

    // ─────────────────────────────────────────────────────────────────────
    // 7. TOÁN TỬ BITWISE (Bit Manipulation)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 7. TOAN TU BITWISE ---\n");

    /*
     * Thao tác trực tiếp trên từng bit nhị phân
     *
     * &  = AND bit   |  = OR bit    ^ = XOR bit
     * ~  = NOT bit   << = Dịch trái  >> = Dịch phải
     *
     * Ví dụ: a = 5 (0101), b = 3 (0011)
     *   a & b  = 0001 (1)   — chỉ giữ bit cùng là 1
     *   a | b  = 0111 (7)   — giữ bit có ít nhất 1 cái là 1
     *   a ^ b  = 0110 (6)   — giữ bit khác nhau
     *   ~a     = ...1010    — đảo toàn bộ bit
     *   a << 1 = 1010 (10)  — nhân 2
     *   a >> 1 = 0010 (2)   — chia 2
     */

    unsigned int ba = 5, bb = 3;  // 0101, 0011
    printf("  a = %u (0101), b = %u (0011)\n", ba, bb);
    printf("  a & b  = %u  (AND bit)\n", ba & bb);     // 1
    printf("  a | b  = %u  (OR bit)\n", ba | bb);      // 7
    printf("  a ^ b  = %u  (XOR bit)\n", ba ^ bb);     // 6
    printf("  ~a     = %u  (NOT bit)\n", ~ba);          // Rất lớn (complement)
    printf("  a << 1 = %u  (Dich trai = nhan 2)\n", ba << 1); // 10
    printf("  a >> 1 = %u  (Dich phai = chia 2)\n\n", ba >> 1); // 2

    // Ứng dụng bitwise thực tế
    printf("  --- Ung dung Bitwise ---\n");

    // Kiểm tra số chẵn/lẻ (nhanh hơn modulo)
    int so2 = 7;
    printf("  %d la so %s (dung & 1)\n", so2, (so2 & 1) ? "le" : "chan");

    // Nhân/chia nhanh cho lũy thừa 2
    printf("  5 << 3 = %d (5 * 2^3 = 40)\n", 5 << 3);
    printf("  40 >> 2 = %d (40 / 2^2 = 10)\n", 40 >> 2);

    // Swap hai số không cần biến tạm (XOR swap)
    int s1 = 10, s2 = 20;
    printf("  Truoc swap: s1=%d, s2=%d\n", s1, s2);
    s1 ^= s2;  // s1 = s1 ^ s2
    s2 ^= s1;  // s2 = s2 ^ (s1^s2) = s1
    s1 ^= s2;  // s1 = (s1^s2) ^ s1 = s2
    printf("  Sau swap:   s1=%d, s2=%d\n", s1, s2);

    // Set/Clear/Toggle bit thứ k
    unsigned int flags = 0;
    int k = 3;
    flags |= (1 << k);   // Set bit thứ 3 → flags = 0000 1000 = 8
    printf("\n  Set bit %d:    flags = %u\n", k, flags);
    flags |= (1 << 1);   // Set thêm bit 1 → flags = 0000 1010 = 10
    printf("  Set bit 1:    flags = %u\n", flags);
    flags &= ~(1 << k);  // Clear bit thứ 3 → flags = 0000 0010 = 2
    printf("  Clear bit %d:  flags = %u\n", k, flags);
    flags ^= (1 << 1);   // Toggle bit 1 → flags = 0000 0000 = 0
    printf("  Toggle bit 1: flags = %u\n\n", flags);

    // ─────────────────────────────────────────────────────────────────────
    // 8. THỨ TỰ ƯU TIÊN TOÁN TỬ (Operator Precedence)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 8. THU TU UU TIEN ---\n");

    /*
     * Thứ tự ưu tiên (từ CAO đến THẤP):
     * ┌──────┬─────────────────────────────┬──────────┐
     * │ Rank │ Operators                   │ Hướng    │
     * ├──────┼─────────────────────────────┼──────────┤
     * │  1   │ () [] -> .                  │ Trái→Phải│
     * │  2   │ ++ -- ! ~ (type) * & sizeof │ Phải→Trái│
     * │  3   │ * / %                       │ Trái→Phải│
     * │  4   │ + -                         │ Trái→Phải│
     * │  5   │ << >>                       │ Trái→Phải│
     * │  6   │ < <= > >=                   │ Trái→Phải│
     * │  7   │ == !=                       │ Trái→Phải│
     * │  8   │ &                           │ Trái→Phải│
     * │  9   │ ^                           │ Trái→Phải│
     * │ 10   │ |                           │ Trái→Phải│
     * │ 11   │ &&                          │ Trái→Phải│
     * │ 12   │ ||                          │ Trái→Phải│
     * │ 13   │ ?:                          │ Phải→Trái│
     * │ 14   │ = += -= *= /= etc.          │ Phải→Trái│
     * │ 15   │ ,                           │ Trái→Phải│
     * └──────┴─────────────────────────────┴──────────┘
     */

    // Ví dụ minh họa
    int r = 2 + 3 * 4;      // 3*4 trước → 2+12 = 14
    printf("  2 + 3 * 4 = %d (nhan truoc cong)\n", r);

    r = (2 + 3) * 4;        // Ngoặc trước → 5*4 = 20
    printf("  (2 + 3) * 4 = %d (ngoac uu tien cao nhat)\n", r);

    // ⚠️ Luôn dùng ngoặc khi không chắc thứ tự ưu tiên!
    int c1 = 5;
    printf("  5 > 3 && 2 < 4 = %d (so sanh truoc, logic sau)\n",
           c1 > 3 && 2 < 4);

    printf("\n=== KET THUC BAI 3 ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 3:
 * =============================================================================
 *
 *  1. Toán tử số học: +, -, *, /, % (chú ý chia nguyên!)
 *  2. Toán tử gán: =, +=, -=, *=, /=, %=
 *  3. Tăng/giảm: ++n (prefix) vs n++ (postfix) — khác nhau quan trọng!
 *  4. So sánh: ==, !=, <, >, <=, >= → trả về 0 hoặc 1
 *  5. Logic: &&, ||, ! — có short-circuit evaluation
 *  6. Ternary: condition ? true_val : false_val
 *  7. Bitwise: &, |, ^, ~, <<, >> — thao tác từng bit
 *  8. Luôn dùng ngoặc () khi không chắc thứ tự ưu tiên
 *
 *  🏋️ BÀI TẬP:
 *  1. Viết chương trình đổi giá trị 2 biến (3 cách: biến tạm, +/-, XOR)
 *  2. Viết hàm kiểm tra bit thứ k của số n có bật hay không
 *  3. Cho n, đếm số bit 1 trong biểu diễn nhị phân của n
 *
 * =============================================================================
 */
