/*
 * =============================================================================
 *  LINKED LIST — DANH SÁCH LIÊN KẾT
 * =============================================================================
 *
 *  🎯 Singly & Doubly Linked List — CRUD đầy đủ
 *
 *  Tại sao dùng Linked List?
 *    - Thêm/xóa ở đầu/giữa: O(1) (mảng: O(n))
 *    - Kích thước linh hoạt (không cần realloc)
 *    - Nhược điểm: truy cập ngẫu nhiên O(n), tốn thêm bộ nhớ cho con trỏ
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 01_linked_list.c -o 01_linked_list
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

// ═══════════════════════════════════════════════════════════════════════════
// SINGLY LINKED LIST
// ═══════════════════════════════════════════════════════════════════════════

/*
 * Mỗi node chứa: dữ liệu + con trỏ đến node tiếp theo
 *
 *   [data|next] → [data|next] → [data|next] → NULL
 *       ↑
 *      head
 */

typedef struct Node {
    int data;
    struct Node *next;  // Con trỏ đến node tiếp theo
} Node;

// --- Tạo node mới ---
Node* tao_node(int data) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (!node) {
        printf("LOI: Khong the cap phat bo nho!\n");
        exit(1);
    }
    node->data = data;
    node->next = NULL;
    return node;
}

// --- Thêm vào đầu: O(1) ---
void them_dau(Node **head, int data) {
    Node *node = tao_node(data);
    node->next = *head;  // Node mới trỏ đến head cũ
    *head = node;        // Cập nhật head
}

// --- Thêm vào cuối: O(n) ---
void them_cuoi(Node **head, int data) {
    Node *node = tao_node(data);
    if (*head == NULL) {
        *head = node;
        return;
    }
    Node *curr = *head;
    while (curr->next != NULL) {
        curr = curr->next;
    }
    curr->next = node;
}

// --- Thêm vào vị trí: O(n) ---
void them_vi_tri(Node **head, int data, int pos) {
    if (pos <= 0) { them_dau(head, data); return; }

    Node *curr = *head;
    for (int i = 0; i < pos - 1 && curr != NULL; i++) {
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    Node *node = tao_node(data);
    node->next = curr->next;
    curr->next = node;
}

// --- Xóa đầu: O(1) ---
int xoa_dau(Node **head) {
    if (*head == NULL) {
        printf("Danh sach rong!\n");
        return -1;
    }
    Node *temp = *head;
    int data = temp->data;
    *head = temp->next;
    free(temp);
    return data;
}

// --- Xóa cuối: O(n) ---
int xoa_cuoi(Node **head) {
    if (*head == NULL) return -1;
    if ((*head)->next == NULL) {
        int data = (*head)->data;
        free(*head);
        *head = NULL;
        return data;
    }
    Node *curr = *head;
    while (curr->next->next != NULL) {
        curr = curr->next;
    }
    int data = curr->next->data;
    free(curr->next);
    curr->next = NULL;
    return data;
}

// --- Xóa theo giá trị: O(n) ---
int xoa_gia_tri(Node **head, int data) {
    if (*head == NULL) return 0;
    if ((*head)->data == data) {
        xoa_dau(head);
        return 1;
    }
    Node *curr = *head;
    while (curr->next != NULL && curr->next->data != data) {
        curr = curr->next;
    }
    if (curr->next == NULL) return 0;  // Không tìm thấy
    Node *temp = curr->next;
    curr->next = temp->next;
    free(temp);
    return 1;
}

// --- Tìm kiếm: O(n) ---
Node* tim_kiem(Node *head, int data) {
    while (head != NULL) {
        if (head->data == data) return head;
        head = head->next;
    }
    return NULL;
}

// --- Đếm phần tử ---
int dem(Node *head) {
    int count = 0;
    while (head != NULL) {
        count++;
        head = head->next;
    }
    return count;
}

// --- Đảo ngược: O(n) ---
void dao_nguoc(Node **head) {
    Node *prev = NULL, *curr = *head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;   // Lưu node tiếp theo
        curr->next = prev;   // Đảo ngược liên kết
        prev = curr;         // Tiến prev
        curr = next;         // Tiến curr
    }
    *head = prev;
}

// --- In danh sách ---
void in_ds(Node *head) {
    printf("  ");
    while (head != NULL) {
        printf("[%d]", head->data);
        if (head->next) printf(" -> ");
        head = head->next;
    }
    printf(" -> NULL\n");
}

// --- Giải phóng toàn bộ ---
void giai_phong(Node **head) {
    while (*head != NULL) {
        Node *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

int main(void) {
    printf("=== LINKED LIST ===\n\n");

    Node *head = NULL;

    // Thêm phần tử
    printf("--- THEM PHAN TU ---\n");
    them_cuoi(&head, 10);
    them_cuoi(&head, 20);
    them_cuoi(&head, 30);
    them_dau(&head, 5);
    them_vi_tri(&head, 15, 2);

    printf("  Danh sach:\n");
    in_ds(head);
    printf("  So phan tu: %d\n", dem(head));

    // Tìm kiếm
    printf("\n--- TIM KIEM ---\n");
    Node *found = tim_kiem(head, 20);
    printf("  Tim 20: %s\n", found ? "Tim thay!" : "Khong thay");
    found = tim_kiem(head, 99);
    printf("  Tim 99: %s\n", found ? "Tim thay!" : "Khong thay");

    // Xóa
    printf("\n--- XOA ---\n");
    printf("  Xoa dau: %d\n", xoa_dau(&head));
    in_ds(head);

    printf("  Xoa cuoi: %d\n", xoa_cuoi(&head));
    in_ds(head);

    xoa_gia_tri(&head, 15);
    printf("  Xoa gia tri 15:\n");
    in_ds(head);

    // Đảo ngược
    printf("\n--- DAO NGUOC ---\n");
    them_cuoi(&head, 40);
    them_cuoi(&head, 50);
    printf("  Truoc: "); in_ds(head);
    dao_nguoc(&head);
    printf("  Sau:   "); in_ds(head);

    // Giải phóng
    giai_phong(&head);
    printf("\n  Da giai phong toan bo danh sach\n");

    printf("\n=== KET THUC ===\n");
    return 0;
}
