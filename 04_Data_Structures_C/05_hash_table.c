/*
 * =============================================================================
 *  HASH TABLE — BẢNG BĂM
 * =============================================================================
 *
 *  Trung bình: O(1) cho insert, search, delete!
 *  Xử lý collision: Chaining (linked list)
 *
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 05_hash_table.c -o 05_hash
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 16

// ─── Node cho Chaining ──────────────────────────────────────────────────
typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *buckets[TABLE_SIZE];
    int count;
} HashTable;

// ─── Hash Function (djb2) ───────────────────────────────────────────────
unsigned int hash(const char *key) {
    unsigned int h = 5381;
    int c;
    while ((c = *key++)) {
        h = ((h << 5) + h) + c;  // h * 33 + c
    }
    return h % TABLE_SIZE;
}

// ─── Tạo bảng ───────────────────────────────────────────────────────────
HashTable* ht_create(void) {
    HashTable *ht = (HashTable*)calloc(1, sizeof(HashTable));
    return ht;
}

// ─── Chèn / Cập nhật: O(1) trung bình ──────────────────────────────────
void ht_set(HashTable *ht, const char *key, int value) {
    unsigned int idx = hash(key);

    // Tìm key đã tồn tại → cập nhật
    Entry *curr = ht->buckets[idx];
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            curr->value = value;  // Cập nhật
            return;
        }
        curr = curr->next;
    }

    // Chèn mới (đầu chain)
    Entry *entry = (Entry*)malloc(sizeof(Entry));
    entry->key = strdup(key);  // Copy chuỗi
    entry->value = value;
    entry->next = ht->buckets[idx];
    ht->buckets[idx] = entry;
    ht->count++;
}

// ─── Tìm kiếm: O(1) trung bình ─────────────────────────────────────────
int ht_get(HashTable *ht, const char *key, int *value) {
    unsigned int idx = hash(key);
    Entry *curr = ht->buckets[idx];
    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            *value = curr->value;
            return 1;  // Tìm thấy
        }
        curr = curr->next;
    }
    return 0;  // Không tìm thấy
}

// ─── Xóa: O(1) trung bình ──────────────────────────────────────────────
int ht_delete(HashTable *ht, const char *key) {
    unsigned int idx = hash(key);
    Entry *curr = ht->buckets[idx];
    Entry *prev = NULL;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            if (prev) prev->next = curr->next;
            else ht->buckets[idx] = curr->next;
            free(curr->key);
            free(curr);
            ht->count--;
            return 1;
        }
        prev = curr;
        curr = curr->next;
    }
    return 0;
}

// ─── In bảng ─────────────────────────────────────────────────────────────
void ht_print(HashTable *ht) {
    printf("  ┌──────┬──────────────────────────────┐\n");
    printf("  │ Slot │ Chain                        │\n");
    printf("  ├──────┼──────────────────────────────┤\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("  │ %4d │ ", i);
        Entry *curr = ht->buckets[i];
        if (!curr) {
            printf("(empty)                    ");
        } else {
            int first = 1;
            while (curr) {
                if (!first) printf(" -> ");
                printf("[%s:%d]", curr->key, curr->value);
                curr = curr->next;
                first = 0;
            }
        }
        printf("\n");
    }
    printf("  └──────┴──────────────────────────────┘\n");
    printf("  Total entries: %d\n", ht->count);
}

// ─── Giải phóng ─────────────────────────────────────────────────────────
void ht_free(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *curr = ht->buckets[i];
        while (curr) {
            Entry *next = curr->next;
            free(curr->key);
            free(curr);
            curr = next;
        }
    }
    free(ht);
}

int main(void) {
    printf("=== HASH TABLE ===\n\n");

    HashTable *ht = ht_create();

    // Chèn
    printf("--- CHEN ---\n");
    ht_set(ht, "apple", 5);
    ht_set(ht, "banana", 3);
    ht_set(ht, "cherry", 8);
    ht_set(ht, "date", 12);
    ht_set(ht, "elderberry", 2);
    ht_set(ht, "fig", 7);
    ht_set(ht, "grape", 15);

    ht_print(ht);

    // Tìm kiếm
    printf("\n--- TIM KIEM ---\n");
    int val;
    const char *keys[] = {"cherry", "mango", "apple"};
    for (int i = 0; i < 3; i++) {
        if (ht_get(ht, keys[i], &val)) {
            printf("  ht[\"%s\"] = %d\n", keys[i], val);
        } else {
            printf("  ht[\"%s\"] = NOT FOUND\n", keys[i]);
        }
    }

    // Cập nhật
    printf("\n--- CAP NHAT ---\n");
    ht_set(ht, "apple", 99);
    ht_get(ht, "apple", &val);
    printf("  apple cap nhat thanh: %d\n", val);

    // Xóa
    printf("\n--- XOA ---\n");
    ht_delete(ht, "banana");
    printf("  Da xoa 'banana'\n");
    printf("  Tim banana: %s\n",
           ht_get(ht, "banana", &val) ? "Tim thay" : "Khong thay");

    // Giải phóng
    ht_free(ht);
    printf("\n  Da giai phong hash table\n");

    printf("\n=== KET THUC ===\n");
    return 0;
}
