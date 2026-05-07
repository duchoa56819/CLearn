/*
 * =============================================================================
 *  BINARY SEARCH TREE (BST) — CÂY NHỊ PHÂN TÌM KIẾM
 * =============================================================================
 *
 *  Tính chất: Left < Root < Right
 *  Trung bình: O(log n) | Xấu nhất: O(n) (khi cây suy biến)
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 04_binary_tree.c -o 04_bst
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct BSTNode {
    int data;
    struct BSTNode *left, *right;
} BSTNode;

// --- Tạo node ---
BSTNode* bst_create(int data) {
    BSTNode *node = (BSTNode*)malloc(sizeof(BSTNode));
    if (!node) { printf("LOI malloc!\n"); exit(1); }
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

// --- Chèn: O(log n) trung bình ---
BSTNode* bst_insert(BSTNode *root, int data) {
    if (root == NULL) return bst_create(data);
    if (data < root->data)
        root->left = bst_insert(root->left, data);
    else if (data > root->data)
        root->right = bst_insert(root->right, data);
    // data == root->data → trùng, bỏ qua
    return root;
}

// --- Tìm kiếm: O(log n) ---
BSTNode* bst_search(BSTNode *root, int data) {
    if (root == NULL || root->data == data) return root;
    if (data < root->data) return bst_search(root->left, data);
    return bst_search(root->right, data);
}

// --- Tìm node nhỏ nhất ---
BSTNode* bst_min(BSTNode *root) {
    while (root && root->left) root = root->left;
    return root;
}

// --- Tìm node lớn nhất ---
BSTNode* bst_max(BSTNode *root) {
    while (root && root->right) root = root->right;
    return root;
}

// --- Xóa node: O(log n) ---
BSTNode* bst_delete(BSTNode *root, int data) {
    if (root == NULL) return NULL;

    if (data < root->data) {
        root->left = bst_delete(root->left, data);
    } else if (data > root->data) {
        root->right = bst_delete(root->right, data);
    } else {
        // Tìm thấy node cần xóa

        // Case 1 & 2: 0 hoặc 1 con
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        }
        if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }

        // Case 3: 2 con → thay bằng successor (nhỏ nhất bên phải)
        BSTNode *succ = bst_min(root->right);
        root->data = succ->data;
        root->right = bst_delete(root->right, succ->data);
    }
    return root;
}

// --- Duyệt cây ---
/*
 * Inorder   (LNR): Left → Node → Right → Kết quả SẮP XẾP!
 * Preorder  (NLR): Node → Left → Right → Copy cây
 * Postorder (LRN): Left → Right → Node → Giải phóng cây
 */
void bst_inorder(BSTNode *root) {
    if (root == NULL) return;
    bst_inorder(root->left);
    printf("%d ", root->data);
    bst_inorder(root->right);
}

void bst_preorder(BSTNode *root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    bst_preorder(root->left);
    bst_preorder(root->right);
}

void bst_postorder(BSTNode *root) {
    if (root == NULL) return;
    bst_postorder(root->left);
    bst_postorder(root->right);
    printf("%d ", root->data);
}

// --- Chiều cao cây ---
int bst_height(BSTNode *root) {
    if (root == NULL) return -1;
    int lh = bst_height(root->left);
    int rh = bst_height(root->right);
    return 1 + (lh > rh ? lh : rh);
}

// --- Đếm node ---
int bst_count(BSTNode *root) {
    if (root == NULL) return 0;
    return 1 + bst_count(root->left) + bst_count(root->right);
}

// --- In cây (dạng nằm ngang) ---
void bst_print(BSTNode *root, int space) {
    if (root == NULL) return;
    space += 6;
    bst_print(root->right, space);
    printf("\n");
    for (int i = 6; i < space; i++) printf(" ");
    printf("%d\n", root->data);
    bst_print(root->left, space);
}

// --- Giải phóng cây (postorder) ---
void bst_free(BSTNode *root) {
    if (root == NULL) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

int main(void) {
    printf("=== BINARY SEARCH TREE (BST) ===\n\n");

    BSTNode *root = NULL;

    // Chèn
    int vals[] = {50, 30, 70, 20, 40, 60, 80, 10, 35, 45};
    int n = sizeof(vals) / sizeof(vals[0]);

    printf("  Chen: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", vals[i]);
        root = bst_insert(root, vals[i]);
    }

    /*
     *          50
     *        /    \
     *      30      70
     *     /  \    /  \
     *   20   40  60   80
     *   /   / \
     * 10   35  45
     */

    printf("\n\n  Hinh cay:");
    bst_print(root, 0);

    // Duyệt
    printf("\n--- DUYET CAY ---\n");
    printf("  Inorder   (LNR): "); bst_inorder(root); printf("\n");
    printf("  Preorder  (NLR): "); bst_preorder(root); printf("\n");
    printf("  Postorder (LRN): "); bst_postorder(root); printf("\n");

    // Thông tin
    printf("\n--- THONG TIN ---\n");
    printf("  So node: %d\n", bst_count(root));
    printf("  Chieu cao: %d\n", bst_height(root));
    printf("  Min: %d\n", bst_min(root)->data);
    printf("  Max: %d\n", bst_max(root)->data);

    // Tìm kiếm
    printf("\n--- TIM KIEM ---\n");
    int targets[] = {40, 55};
    for (int i = 0; i < 2; i++) {
        BSTNode *f = bst_search(root, targets[i]);
        printf("  Tim %d: %s\n", targets[i], f ? "Tim thay!" : "Khong thay");
    }

    // Xóa
    printf("\n--- XOA ---\n");
    printf("  Xoa 20 (1 con)...\n");
    root = bst_delete(root, 20);
    printf("  Inorder: "); bst_inorder(root); printf("\n");

    printf("  Xoa 30 (2 con)...\n");
    root = bst_delete(root, 30);
    printf("  Inorder: "); bst_inorder(root); printf("\n");

    // Giải phóng
    bst_free(root);
    printf("\n  Da giai phong cay\n");

    printf("\n=== KET THUC ===\n");
    return 0;
}
