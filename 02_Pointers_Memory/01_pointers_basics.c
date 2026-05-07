/*
 * =============================================================================
 *  BÀI 1: CON TRỎ CƠ BẢN (POINTER BASICS)
 * =============================================================================
 *
 *  🎯 Mục tiêu:
 *     - Hiểu con trỏ là gì, tại sao cần con trỏ
 *     - Toán tử & (address-of) và * (dereference)
 *     - Con trỏ NULL, void pointer
 *     - Con trỏ và mảng
 *     - Con trỏ đến con trỏ
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 01_pointers_basics.c -o 01_pointers
 *
 * =============================================================================
 */

#include <stdio.h>

int main(void) {
    printf("=== CON TRO CO BAN (POINTERS) ===\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 1. CON TRỎ LÀ GÌ?
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 1. CON TRO LA GI? ---\n");

    /*
     * CON TRỎ = biến lưu trữ ĐỊA CHỈ của biến khác
     *
     * Bộ nhớ máy tính giống như dãy phòng khách sạn:
     *
     *   Địa chỉ:  0x1000  0x1004  0x1008  0x100C
     *   Giá trị:  [  42  ] [  ?  ] [  ?  ] [  ?  ]
     *              ↑ biến x
     *
     *   Con trỏ p lưu 0x1000 (địa chỉ của x)
     *   Thông qua p, ta có thể truy cập và thay đổi x
     *
     * Tại sao cần con trỏ?
     *   1. Truyền tham chiếu cho hàm (thay đổi biến gốc)
     *   2. Cấp phát bộ nhớ động (malloc, calloc)
     *   3. Cấu trúc dữ liệu (linked list, tree, graph)
     *   4. Mảng và chuỗi (tên mảng = con trỏ)
     *   5. Hiệu suất (truyền con trỏ nhanh hơn copy struct lớn)
     */

    int x = 42;
    int *p = &x;    // p trỏ đến x

    printf("  Bien x:\n");
    printf("    Gia tri:  x  = %d\n", x);
    printf("    Dia chi:  &x = %p\n", (void*)&x);
    printf("  Con tro p:\n");
    printf("    Gia tri:  p  = %p (dia chi cua x)\n", (void*)p);
    printf("    Tro den:  *p = %d (gia tri tai dia chi p)\n", *p);
    printf("    Dia chi:  &p = %p (dia chi cua chinh p)\n", (void*)&p);
    printf("    Kich thuoc: sizeof(p) = %zu bytes\n\n", sizeof(p));

    // ─── Toán tử & và * ─────────────────────────────────────────────────
    /*
     * &  (Address-of)  : Lấy ĐỊA CHỈ của biến
     *                     &x → trả về địa chỉ bộ nhớ của x
     *
     * *  (Dereference)  : Lấy GIÁ TRỊ tại địa chỉ
     *                     *p → trả về giá trị tại địa chỉ p trỏ đến
     *
     * Cách nhớ: & = "ở đâu?", * = "có gì ở đó?"
     */

    // ─────────────────────────────────────────────────────────────────────
    // 2. KHAI BÁO CON TRỎ
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 2. KHAI BAO CON TRO ---\n");

    /*
     * Cú pháp: kieu *ten_con_tro;
     *
     * ⚠️ CHÚ Ý vị trí dấu *:
     *   int *p;   ← khuyến khích (C style)
     *   int* p;   ← C++ style
     *   int * p;  ← cũng OK
     *
     * ⚠️ Cẩn thận khai báo nhiều biến:
     *   int *p, q;   → p là con trỏ, q là int THƯỜNG!
     *   int *p, *q;  → cả hai đều là con trỏ
     */

    int a = 10, b = 20;
    int *pa = &a;        // Con trỏ đến a
    int *pb = &b;        // Con trỏ đến b

    printf("  a = %d, *pa = %d\n", a, *pa);
    printf("  b = %d, *pb = %d\n", b, *pb);

    // Thay đổi giá trị thông qua con trỏ
    *pa = 100;           // Thay đổi a thông qua pa
    printf("  Sau *pa = 100: a = %d\n", a);  // a = 100!

    // Thay đổi con trỏ trỏ đến biến khác
    pa = &b;             // Bây giờ pa trỏ đến b
    printf("  Sau pa = &b:   *pa = %d (gia tri cua b)\n\n", *pa);

    // ─────────────────────────────────────────────────────────────────────
    // 3. CON TRỎ NULL
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 3. CON TRO NULL ---\n");

    /*
     * NULL = con trỏ không trỏ đến đâu cả
     * Giá trị: 0 (hoặc (void*)0)
     *
     * ⚠️ LUÔN kiểm tra NULL trước khi dereference!
     * ⚠️ Dereference NULL → CRASH (Segmentation Fault)
     *
     * Quy tắc: Khởi tạo con trỏ = NULL nếu chưa có địa chỉ
     */

    int *null_ptr = NULL;
    printf("  null_ptr = %p\n", (void*)null_ptr);

    if (null_ptr != NULL) {
        printf("  *null_ptr = %d\n", *null_ptr);
    } else {
        printf("  Con tro NULL — khong the dereference!\n");
    }

    // Cách kiểm tra NULL phổ biến
    if (null_ptr) {
        printf("  Con tro hop le\n");
    } else {
        printf("  Con tro NULL (0 = false)\n");
    }
    printf("\n");

    // ─────────────────────────────────────────────────────────────────────
    // 4. CON TRỎ void (GENERIC POINTER)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 4. CON TRO void ---\n");

    /*
     * void* = con trỏ tổng quát, có thể trỏ đến BẤT KỲ kiểu nào
     * Không thể dereference trực tiếp — phải ép kiểu trước
     * Dùng nhiều trong: malloc(), qsort(), callback functions
     */

    int    num = 42;
    float  fnum = 3.14f;
    char   ch = 'A';

    void *vp;

    vp = &num;
    printf("  void* tro den int:   %d\n", *(int*)vp);

    vp = &fnum;
    printf("  void* tro den float: %.2f\n", *(float*)vp);

    vp = &ch;
    printf("  void* tro den char:  '%c'\n\n", *(char*)vp);

    // ─────────────────────────────────────────────────────────────────────
    // 5. CON TRỎ VÀ MẢNG
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 5. CON TRO VA MANG ---\n");

    /*
     * Tên mảng = con trỏ HẰNG đến phần tử đầu tiên
     * arr ≡ &arr[0]
     * arr[i] ≡ *(arr + i)
     *
     * ⚠️ KHÁC BIỆT:
     * - Con trỏ: có thể thay đổi (p = &other)
     * - Tên mảng: KHÔNG thể thay đổi (arr = &other → LỖI!)
     */

    int arr[] = {10, 20, 30, 40, 50};
    int *ptr = arr;   // ptr = &arr[0]

    printf("  arr    = %p\n", (void*)arr);
    printf("  &arr[0]= %p (giong nhau!)\n", (void*)&arr[0]);
    printf("  ptr    = %p\n\n", (void*)ptr);

    // 3 cách truy cập phần tử
    printf("  3 cach truy cap arr[2] = 30:\n");
    printf("    arr[2]     = %d (chi so)\n", arr[2]);
    printf("    *(arr + 2) = %d (con tro + offset)\n", *(arr + 2));
    printf("    *(ptr + 2) = %d (con tro)\n", *(ptr + 2));
    printf("    2[arr]     = %d (bi mat: a[b] = *(a+b) = *(b+a) = b[a])\n\n",
           2[arr]);

    // Duyệt mảng bằng con trỏ
    printf("  Duyet bang con tro: ");
    for (int *q = arr; q < arr + 5; q++) {
        printf("%d ", *q);
    }
    printf("\n\n");

    // ─────────────────────────────────────────────────────────────────────
    // 6. CON TRỎ ĐẾN CON TRỎ (Pointer to Pointer)
    // ─────────────────────────────────────────────────────────────────────
    printf("--- 6. CON TRO DEN CON TRO ---\n");

    /*
     * int **pp; → con trỏ đến con trỏ (2 cấp)
     *
     *   x   ← biến
     *   ↑
     *   p   ← con trỏ cấp 1 (trỏ đến x)
     *   ↑
     *   pp  ← con trỏ cấp 2 (trỏ đến p)
     */

    int val = 100;
    int *ptr1 = &val;
    int **ptr2 = &ptr1;

    printf("  val   = %d\n", val);
    printf("  *ptr1 = %d (truy cap qua cap 1)\n", *ptr1);
    printf("  **ptr2 = %d (truy cap qua cap 2)\n", **ptr2);

    // Thay đổi qua con trỏ cấp 2
    **ptr2 = 999;
    printf("  Sau **ptr2 = 999: val = %d\n\n", val);

    // Ứng dụng: Mảng chuỗi = mảng con trỏ = char**
    const char *langs[] = {"C", "C++", "Python", "Java"};
    const char **lang_ptr = langs;
    printf("  Ngon ngu:\n");
    for (int i = 0; i < 4; i++) {
        printf("    %d. %s\n", i + 1, lang_ptr[i]);
    }

    // ─────────────────────────────────────────────────────────────────────
    // 7. CON TRỎ HẰNG VÀ HẰNG CON TRỎ
    // ─────────────────────────────────────────────────────────────────────
    printf("\n--- 7. CONST VA CON TRO ---\n");

    /*
     * 4 trường hợp const với con trỏ:
     *
     * 1. const int *p     → Không thể thay đổi *p (giá trị)
     *    (pointer to const)  Có thể thay đổi p (trỏ đến khác)
     *
     * 2. int *const p     → Có thể thay đổi *p (giá trị)
     *    (const pointer)     Không thể thay đổi p (trỏ đến khác)
     *
     * 3. const int *const p → Không thể thay đổi cả *p lẫn p
     *    (cả hai đều const)
     *
     * 4. int *p           → Thay đổi được cả *p và p
     *    (không có const)
     *
     * Mẹo đọc: Đọc từ PHẢI sang TRÁI
     *   const int *p → p là con trỏ đến int hằng
     *   int *const p → p là con trỏ hằng đến int
     */

    int m1 = 10, m2 = 20;

    // 1. Pointer to const — bảo vệ dữ liệu
    const int *pc = &m1;
    printf("  const int *pc: *pc = %d\n", *pc);
    // *pc = 50;   // ❌ LỖI! Không thể thay đổi giá trị
    pc = &m2;      // ✅ OK — thay đổi con trỏ
    printf("  Sau pc = &m2:  *pc = %d\n", *pc);

    // 2. Const pointer — khóa con trỏ
    int *const cp = &m1;
    *cp = 50;      // ✅ OK — thay đổi giá trị
    // cp = &m2;   // ❌ LỖI! Không thể thay đổi con trỏ
    printf("  int *const cp: *cp = %d (m1 = %d)\n", *cp, m1);

    printf("\n=== KET THUC BAI VE CON TRO CO BAN ===\n");
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT:
 * =============================================================================
 *
 *  1. Con trỏ = biến lưu địa chỉ: int *p = &x;
 *  2. & = lấy địa chỉ, * = lấy giá trị tại địa chỉ
 *  3. NULL = con trỏ rỗng, LUÔN kiểm tra trước khi dùng
 *  4. void* = con trỏ tổng quát, phải ép kiểu khi dereference
 *  5. Tên mảng ≡ con trỏ hằng: arr[i] ≡ *(arr + i)
 *  6. Con trỏ đến con trỏ: int **pp — dùng cho mảng 2D, mảng chuỗi
 *  7. const int *p (bảo vệ giá trị) vs int *const p (khóa con trỏ)
 *
 * =============================================================================
 */
