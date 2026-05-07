/*
 * =============================================================================
 *  BÀI 4: LUỒNG ĐIỀU KHIỂN (CONTROL FLOW)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Câu lệnh rẽ nhánh: if, else if, else, switch
 *     - Vòng lặp: for, while, do-while
 *     - break, continue, goto
 *     - Vòng lặp lồng nhau
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 04_control_flow.c -o 04_control_flow
 *
 * =============================================================================
 */

#include <stdio.h>

int main(void) {
    printf("=== BAI 4: LUONG DIEU KHIEN ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. IF / ELSE IF / ELSE
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. IF / ELSE IF / ELSE ---\n");

    /*
     * Cú pháp:
     *   if (điều_kiện_1) {
     *       // thực hiện khi điều kiện 1 đúng
     *   } else if (điều_kiện_2) {
     *       // thực hiện khi điều kiện 2 đúng
     *   } else {
     *       // thực hiện khi tất cả sai
     *   }
     *
     * ⚠️ Trong C: 0 = false, khác 0 = true
     */

    int diem = 75;
    printf("  Diem: %d -> Xep loai: ", diem);

    if (diem >= 90) {
        printf("Xuat sac (A)\n");
    } else if (diem >= 80) {
        printf("Gioi (B)\n");
    } else if (diem >= 70) {
        printf("Kha (C)\n");
    } else if (diem >= 60) {
        printf("Trung binh (D)\n");
    } else {
        printf("Yeu (F)\n");
    }

    // If lồng nhau
    int tuoi = 25;
    int co_bang_lai = 1;  // 1 = true, 0 = false

    if (tuoi >= 18) {
        if (co_bang_lai) {
            printf("  Duoc phep lai xe\n");
        } else {
            printf("  Du tuoi nhung chua co bang lai\n");
        }
    } else {
        printf("  Chua du tuoi lai xe\n");
    }

    // ─────────────────────────────────────────────────────────────────────
    // 2. SWITCH - CASE
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 2. SWITCH - CASE ---\n");

    /*
     * Dùng khi so sánh 1 biến với NHIỀU giá trị cố định
     * ⚠️ PHẢI có break; sau mỗi case (trừ khi cố ý fall-through)
     * ⚠️ Chỉ dùng với int, char (KHÔNG dùng với float, string)
     */

    int thang = 5;
    printf("  Thang %d: ", thang);

    switch (thang) {
        case 1:  printf("Thang Mot\n"); break;
        case 2:  printf("Thang Hai\n"); break;
        case 3:  printf("Thang Ba\n"); break;
        case 4:  printf("Thang Tu\n"); break;
        case 5:  printf("Thang Nam\n"); break;
        case 6:  printf("Thang Sau\n"); break;
        case 7:  printf("Thang Bay\n"); break;
        case 8:  printf("Thang Tam\n"); break;
        case 9:  printf("Thang Chin\n"); break;
        case 10: printf("Thang Muoi\n"); break;
        case 11: printf("Thang Muoi Mot\n"); break;
        case 12: printf("Thang Muoi Hai\n"); break;
        default: printf("Thang khong hop le!\n"); break;
    }

    // Fall-through có chủ đích — nhóm nhiều case
    printf("  Thang %d co: ", thang);
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            printf("31 ngay\n");
            break;
        case 4: case 6: case 9: case 11:
            printf("30 ngay\n");
            break;
        case 2:
            printf("28 hoac 29 ngay\n");
            break;
        default:
            printf("Khong hop le\n");
            break;
    }

    // ─────────────────────────────────────────────────────────────────────
    // 3. VÒNG LẶP FOR
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 3. VONG LAP FOR ---\n");

    /*
     * Cú pháp:
     *   for (khoi_tao; dieu_kien; buoc_nhay) {
     *       // thân vòng lặp
     *   }
     *
     * Luồng thực thi:
     *   1. khoi_tao (chạy 1 lần)
     *   2. Kiểm tra dieu_kien → false → THOÁT
     *   3. Thực hiện thân vòng lặp
     *   4. buoc_nhay
     *   5. Quay lại bước 2
     */

    // Đếm từ 1 đến 5
    printf("  Dem 1-5: ");
    for (int i = 1; i <= 5; i++) {
        printf("%d ", i);
    }
    printf("\n");

    // Đếm ngược
    printf("  Dem nguoc: ");
    for (int i = 5; i >= 1; i--) {
        printf("%d ", i);
    }
    printf("\n");

    // Bước nhảy 2
    printf("  So chan 2-10: ");
    for (int i = 2; i <= 10; i += 2) {
        printf("%d ", i);
    }
    printf("\n");

    // Tính tổng 1+2+...+100
    int tong = 0;
    for (int i = 1; i <= 100; i++) {
        tong += i;
    }
    printf("  Tong 1+2+...+100 = %d\n", tong);

    // Tính giai thừa n!
    int n = 5;
    long long giai_thua = 1;
    for (int i = 1; i <= n; i++) {
        giai_thua *= i;
    }
    printf("  %d! = %lld\n", n, giai_thua);

    // ─────────────────────────────────────────────────────────────────────
    // 4. VÒNG LẶP WHILE
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 4. VONG LAP WHILE ---\n");

    /*
     * Cú pháp:
     *   while (dieu_kien) {
     *       // thân vòng lặp
     *   }
     * → Kiểm tra điều kiện TRƯỚC khi chạy
     * → Nếu điều kiện sai ngay → KHÔNG chạy lần nào
     */

    // Tìm chữ số đầu tiên >= 5
    int so = 123456789;
    int temp = so;
    printf("  Cac chu so cua %d: ", so);
    while (temp > 0) {
        printf("%d ", temp % 10);  // Lấy chữ số cuối
        temp /= 10;               // Bỏ chữ số cuối
    }
    printf("(nguoc)\n");

    // Đếm chữ số
    temp = so;
    int dem = 0;
    while (temp > 0) {
        dem++;
        temp /= 10;
    }
    printf("  %d co %d chu so\n", so, dem);

    // ─────────────────────────────────────────────────────────────────────
    // 5. VÒNG LẶP DO-WHILE
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 5. VONG LAP DO-WHILE ---\n");

    /*
     * Cú pháp:
     *   do {
     *       // thân vòng lặp
     *   } while (dieu_kien);
     *
     * → Chạy thân vòng lặp ÍT NHẤT 1 LẦN rồi mới kiểm tra điều kiện
     * → Hữu ích cho menu, nhập liệu có validation
     */

    // Minh họa: do-while chạy ít nhất 1 lần
    int count = 0;
    do {
        printf("  do-while chay lan %d\n", count + 1);
        count++;
    } while (count < 3);

    // So sánh: while vs do-while khi điều kiện sai ngay
    printf("\n  So sanh khi dieu kien SAI ngay:\n");

    int v = 10;
    printf("  while (10 < 5): ");
    while (v < 5) {
        printf("CHAY ");  // KHÔNG bao giờ in
        v++;
    }
    printf("(khong chay lan nao)\n");

    v = 10;
    printf("  do-while (10 < 5): ");
    do {
        printf("CHAY ");  // In 1 lần!
        v++;
    } while (v < 5);
    printf("(chay 1 lan)\n");

    // ─────────────────────────────────────────────────────────────────────
    // 6. BREAK VÀ CONTINUE
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 6. BREAK & CONTINUE ---\n");

    /*
     * break;    → THOÁT khỏi vòng lặp ngay lập tức
     * continue; → BỎ QUA phần còn lại, nhảy đến lần lặp TIẾP THEO
     */

    // break — Tìm số đầu tiên chia hết cho 7
    printf("  break - Tim so dau tien chia het 7 (tu 50): ");
    for (int i = 50; i <= 100; i++) {
        if (i % 7 == 0) {
            printf("%d\n", i);
            break;  // Thoát ngay khi tìm thấy
        }
    }

    // continue — In số lẻ, bỏ qua số chẵn
    printf("  continue - So le tu 1-10: ");
    for (int i = 1; i <= 10; i++) {
        if (i % 2 == 0) {
            continue;  // Bỏ qua số chẵn
        }
        printf("%d ", i);
    }
    printf("\n");

    // ─────────────────────────────────────────────────────────────────────
    // 7. VÒNG LẶP LỒNG NHAU (Nested Loops)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 7. VONG LAP LONG NHAU ---\n");

    // Bảng cửu chương (2-5)
    printf("  Bang cuu chuong:\n");
    for (int i = 2; i <= 5; i++) {
        printf("  %d: ", i);
        for (int j = 1; j <= 10; j++) {
            printf("%3d", i * j);
        }
        printf("\n");
    }

    // In tam giác sao
    printf("\n  Tam giac sao:\n");
    for (int i = 1; i <= 5; i++) {
        printf("  ");
        for (int j = 1; j <= i; j++) {
            printf("* ");
        }
        printf("\n");
    }

    // In tam giác ngược
    printf("\n  Tam giac nguoc:\n");
    for (int i = 5; i >= 1; i--) {
        printf("  ");
        // Khoảng trắng
        for (int j = 0; j < 5 - i; j++) {
            printf("  ");
        }
        // Sao
        for (int j = 0; j < i; j++) {
            printf("* ");
        }
        printf("\n");
    }

    // ─────────────────────────────────────────────────────────────────────
    // 8. GOTO (Tránh dùng nếu có thể!)
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 8. GOTO (tranh dung!) ---\n");

    /*
     * goto nhảy đến một nhãn (label) trong hàm
     * ⚠️ Làm code khó đọc, khó debug — TRÁNH DÙNG!
     * ✅ Trường hợp hợp lý duy nhất: thoát nhiều vòng lặp lồng nhau
     */

    // Thoát vòng lặp lồng nhau với goto
    printf("  Tim cap (i,j) sao cho i*j == 12:\n");
    for (int i = 1; i <= 10; i++) {
        for (int j = 1; j <= 10; j++) {
            if (i * j == 12 && i != j) {
                printf("  Tim thay: i=%d, j=%d\n", i, j);
                goto found;  // Thoát cả 2 vòng lặp
            }
        }
    }
    found:
    printf("  Da thoat khoi 2 vong lap!\n");

    printf("\n=== KET THUC BAI 4 ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT BÀI 4:
 * =============================================================================
 *
 *  1. if/else if/else — rẽ nhánh theo điều kiện
 *  2. switch/case — so sánh 1 biến với nhiều giá trị (int/char)
 *  3. for — khi biết trước số lần lặp
 *  4. while — kiểm tra điều kiện TRƯỚC, có thể không chạy
 *  5. do-while — chạy ÍT NHẤT 1 LẦN rồi mới kiểm tra
 *  6. break — thoát vòng lặp ngay lập tức
 *  7. continue — bỏ qua phần còn lại, nhảy đến lần lặp tiếp theo
 *  8. goto — TRÁNH DÙNG (trừ thoát nested loops)
 *
 *  🏋️ BÀI TẬP:
 *  1. In tam giác kim tự tháp (pyramid) với n tầng
 *  2. Kiểm tra số nguyên tố
 *  3. In dãy Fibonacci: 0, 1, 1, 2, 3, 5, 8, 13, ...
 *  4. Viết menu calculator đơn giản dùng do-while + switch
 *
 * =============================================================================
 */
