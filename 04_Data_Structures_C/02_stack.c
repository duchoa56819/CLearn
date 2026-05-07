/*
 * =============================================================================
 *  STACK & QUEUE
 * =============================================================================
 *  📦 Biên dịch: gcc -std=c11 -Wall -Wextra 02_stack.c -o 02_stack
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ═══════════════════════════════════════════════════════════════════════════
// STACK — NGĂN XẾP (LIFO: Last In, First Out)
// ═══════════════════════════════════════════════════════════════════════════
/*
 *  Push: Thêm vào đỉnh     Pop: Lấy từ đỉnh
 *
 *  ┌─────┐ ← top
 *  │  30 │ ← push/pop ở đây
 *  │  20 │
 *  │  10 │
 *  └─────┘
 *
 *  Ứng dụng: undo/redo, brackets matching, DFS, expression evaluation
 */

#define STACK_MAX 100

typedef struct {
    int data[STACK_MAX];
    int top;  // Chỉ số đỉnh stack (-1 = rỗng)
} Stack;

void stack_init(Stack *s)       { s->top = -1; }
int  stack_empty(const Stack *s){ return s->top == -1; }
int  stack_full(const Stack *s) { return s->top == STACK_MAX - 1; }
int  stack_size(const Stack *s) { return s->top + 1; }

void stack_push(Stack *s, int val) {
    if (stack_full(s)) { printf("Stack OVERFLOW!\n"); return; }
    s->data[++(s->top)] = val;
}

int stack_pop(Stack *s) {
    if (stack_empty(s)) { printf("Stack UNDERFLOW!\n"); return -1; }
    return s->data[(s->top)--];
}

int stack_peek(const Stack *s) {
    if (stack_empty(s)) { printf("Stack rong!\n"); return -1; }
    return s->data[s->top];
}

void stack_print(const Stack *s) {
    printf("  Stack (top->bottom): ");
    for (int i = s->top; i >= 0; i--) {
        printf("%d ", s->data[i]);
    }
    printf("\n");
}

// ═══════════════════════════════════════════════════════════════════════════
// ỨNG DỤNG: Kiểm tra ngoặc hợp lệ
// ═══════════════════════════════════════════════════════════════════════════
int kiem_tra_ngoac(const char *expr) {
    Stack s;
    stack_init(&s);

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            stack_push(&s, ch);
        } else if (ch == ')' || ch == ']' || ch == '}') {
            if (stack_empty(&s)) return 0;
            char open = stack_pop(&s);
            if ((ch == ')' && open != '(') ||
                (ch == ']' && open != '[') ||
                (ch == '}' && open != '{')) {
                return 0;
            }
        }
    }
    return stack_empty(&s);
}

// ═══════════════════════════════════════════════════════════════════════════
// QUEUE — HÀNG ĐỢI (FIFO: First In, First Out)
// ═══════════════════════════════════════════════════════════════════════════
/*
 *  Enqueue: Thêm cuối     Dequeue: Lấy đầu
 *
 *  front                          rear
 *    ↓                              ↓
 *  ┌────┬────┬────┬────┬────┐
 *  │ 10 │ 20 │ 30 │ 40 │ 50 │
 *  └────┴────┴────┴────┴────┘
 *  ← dequeue              enqueue →
 *
 *  Ứng dụng: BFS, task scheduling, print queue, buffer
 */

#define QUEUE_MAX 100

typedef struct {
    int data[QUEUE_MAX];
    int front, rear, size;
} Queue;

void queue_init(Queue *q)       { q->front = 0; q->rear = -1; q->size = 0; }
int  queue_empty(const Queue *q){ return q->size == 0; }
int  queue_full(const Queue *q) { return q->size == QUEUE_MAX; }

// Circular Queue — tận dụng tối đa mảng
void queue_enqueue(Queue *q, int val) {
    if (queue_full(q)) { printf("Queue FULL!\n"); return; }
    q->rear = (q->rear + 1) % QUEUE_MAX;  // Xoay vòng
    q->data[q->rear] = val;
    q->size++;
}

int queue_dequeue(Queue *q) {
    if (queue_empty(q)) { printf("Queue EMPTY!\n"); return -1; }
    int val = q->data[q->front];
    q->front = (q->front + 1) % QUEUE_MAX;
    q->size--;
    return val;
}

int queue_peek(const Queue *q) {
    if (queue_empty(q)) return -1;
    return q->data[q->front];
}

void queue_print(const Queue *q) {
    printf("  Queue (front->rear): ");
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->data[(q->front + i) % QUEUE_MAX]);
    }
    printf("\n");
}

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main(void) {
    printf("=== STACK & QUEUE ===\n\n");

    // ─── Stack Demo ──────────────────────────────────────────────────────
    printf("--- STACK (LIFO) ---\n");
    Stack s;
    stack_init(&s);

    stack_push(&s, 10);
    stack_push(&s, 20);
    stack_push(&s, 30);
    stack_push(&s, 40);
    stack_print(&s);
    printf("  Peek: %d, Size: %d\n", stack_peek(&s), stack_size(&s));

    printf("  Pop: %d\n", stack_pop(&s));
    printf("  Pop: %d\n", stack_pop(&s));
    stack_print(&s);

    // Ứng dụng: Kiểm tra ngoặc
    printf("\n--- KIEM TRA NGOAC ---\n");
    const char *tests[] = {
        "((1+2)*[3-4])",
        "{[()]}",
        "((())",
        "([)]",
        ""
    };
    for (int i = 0; i < 5; i++) {
        printf("  \"%s\" -> %s\n", tests[i],
               kiem_tra_ngoac(tests[i]) ? "HOP LE" : "KHONG HOP LE");
    }

    // ─── Queue Demo ──────────────────────────────────────────────────────
    printf("\n--- QUEUE (FIFO) ---\n");
    Queue q;
    queue_init(&q);

    printf("  Enqueue: 10, 20, 30, 40, 50\n");
    for (int i = 1; i <= 5; i++) queue_enqueue(&q, i * 10);
    queue_print(&q);
    printf("  Front: %d, Size: %d\n", queue_peek(&q), q.size);

    printf("  Dequeue: %d\n", queue_dequeue(&q));
    printf("  Dequeue: %d\n", queue_dequeue(&q));
    queue_print(&q);

    // Thêm sau khi dequeue (circular)
    queue_enqueue(&q, 60);
    queue_enqueue(&q, 70);
    printf("  Sau enqueue 60, 70:\n");
    queue_print(&q);

    printf("\n=== KET THUC ===\n");
    return 0;
}
