/*
 * =============================================================================
 *  TEMPLATES — LẬP TRÌNH TỔNG QUÁT (GENERIC PROGRAMMING)
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 01_function_templates.cpp -o 01_tmpl
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <array>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// 1. FUNCTION TEMPLATES
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Template = viết code 1 lần, dùng cho NHIỀU kiểu dữ liệu
 * Compiler tự tạo phiên bản cụ thể cho mỗi kiểu (instantiation)
 *
 * Cú pháp: template<typename T> hoặc template<class T>
 * (typename và class tương đương nhau ở đây)
 */

// ─── Hàm template đơn giản ──────────────────────────────────────────────
template<typename T>
T maxOf(T a, T b) {
    return (a > b) ? a : b;
}

template<typename T>
T minOf(T a, T b) {
    return (a < b) ? a : b;
}

template<typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// ─── Template với nhiều tham số kiểu ────────────────────────────────────
template<typename T, typename U>
void printPair(const T& first, const U& second) {
    cout << "  (" << first << ", " << second << ")" << endl;
}

// ─── Template với non-type parameter ────────────────────────────────────
template<typename T, int N>
T arraySum(const T (&arr)[N]) {
    T sum = T{};  // Zero-initialize
    for (int i = 0; i < N; i++) {
        sum += arr[i];
    }
    return sum;
}

template<typename T, int N>
void printArray(const T (&arr)[N]) {
    cout << "  [";
    for (int i = 0; i < N; i++) {
        cout << arr[i];
        if (i < N - 1) cout << ", ";
    }
    cout << "]" << endl;
}

// ─── Template Specialization (Chuyên biệt hóa) ─────────────────────────
/*
 * Khi cần hành vi ĐẶC BIỆT cho một kiểu cụ thể
 * Ví dụ: so sánh C-string cần strcmp, không dùng > được
 */

// Phiên bản chung
template<typename T>
bool isEqual(const T& a, const T& b) {
    return a == b;
}

// Chuyên biệt hóa cho const char*
template<>
bool isEqual<const char*>(const char* const& a, const char* const& b) {
    return strcmp(a, b) == 0;
}

// ═══════════════════════════════════════════════════════════════════════════
// 2. CLASS TEMPLATES
// ═══════════════════════════════════════════════════════════════════════════

template<typename T>
class Stack {
private:
    static const int MAX = 100;
    T data[MAX];
    int top_idx;

public:
    Stack() : top_idx(-1) {}

    void push(const T& val) {
        if (top_idx >= MAX - 1) throw overflow_error("Stack overflow!");
        data[++top_idx] = val;
    }

    T pop() {
        if (empty()) throw underflow_error("Stack underflow!");
        return data[top_idx--];
    }

    const T& peek() const {
        if (empty()) throw underflow_error("Stack empty!");
        return data[top_idx];
    }

    bool empty() const { return top_idx == -1; }
    int size() const { return top_idx + 1; }

    void print() const {
        cout << "  Stack[";
        for (int i = top_idx; i >= 0; i--) {
            cout << data[i];
            if (i > 0) cout << ", ";
        }
        cout << "] (size=" << size() << ")" << endl;
    }
};

// ─── Pair template (giống std::pair) ─────────────────────────────────────
template<typename T1, typename T2>
struct Pair {
    T1 first;
    T2 second;

    Pair(const T1& f, const T2& s) : first(f), second(s) {}

    friend ostream& operator<<(ostream& os, const Pair& p) {
        os << "(" << p.first << ", " << p.second << ")";
        return os;
    }
};

// ─── Template với giá trị mặc định ──────────────────────────────────────
template<typename T = int, int Capacity = 10>
class FixedArray {
    T data[Capacity]{};
    int count = 0;

public:
    void add(const T& val) {
        if (count < Capacity) data[count++] = val;
    }

    T& operator[](int idx) { return data[idx]; }
    int size() const { return count; }
    int capacity() const { return Capacity; }

    void print() const {
        cout << "  FixedArray<" << typeid(T).name() << ", " << Capacity << ">: [";
        for (int i = 0; i < count; i++) {
            cout << data[i];
            if (i < count - 1) cout << ", ";
        }
        cout << "]" << endl;
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main() {
    cout << "=== TEMPLATES ===" << endl << endl;

    // ─── Function Templates ──────────────────────────────────────────────
    cout << "--- FUNCTION TEMPLATES ---" << endl;

    // Type deduction — compiler tự suy ra kiểu
    cout << "  max(3, 7) = " << maxOf(3, 7) << endl;
    cout << "  max(3.14, 2.72) = " << maxOf(3.14, 2.72) << endl;
    cout << "  max('A', 'Z') = " << maxOf('A', 'Z') << endl;
    cout << "  max(\"abc\", \"xyz\") = " << maxOf(string("abc"), string("xyz")) << endl;

    // Chỉ định kiểu rõ ràng
    cout << "  max<double>(3, 7.5) = " << maxOf<double>(3, 7.5) << endl;

    // Swap
    int a = 10, b = 20;
    cout << "\n  Truoc swap: a=" << a << " b=" << b << endl;
    swapValues(a, b);
    cout << "  Sau swap:   a=" << a << " b=" << b << endl;

    // Multi-type
    printPair(42, "Hello");
    printPair(3.14, true);

    // Non-type parameter
    int nums[] = {1, 2, 3, 4, 5};
    cout << "\n  Mang: "; printArray(nums);
    cout << "  Tong: " << arraySum(nums) << endl;

    // Specialization
    cout << "\n  isEqual(42, 42) = " << isEqual(42, 42) << endl;
    cout << "  isEqual(\"abc\", \"abc\") = " << isEqual("abc", "abc") << endl;

    // ─── Class Templates ─────────────────────────────────────────────────
    cout << endl << "--- CLASS TEMPLATES ---" << endl;

    // Stack<int>
    Stack<int> intStack;
    intStack.push(10);
    intStack.push(20);
    intStack.push(30);
    intStack.print();
    cout << "  Pop: " << intStack.pop() << endl;
    intStack.print();

    // Stack<string>
    Stack<string> strStack;
    strStack.push("Hello");
    strStack.push("World");
    strStack.push("C++");
    strStack.print();

    // Pair
    cout << "\n  " << Pair<string, int>("Alice", 25) << endl;
    cout << "  " << Pair<int, double>(42, 3.14) << endl;

    // FixedArray với default params
    FixedArray<> defaultArr;          // int, capacity=10
    defaultArr.add(1); defaultArr.add(2); defaultArr.add(3);
    defaultArr.print();

    FixedArray<string, 5> strArr;     // string, capacity=5
    strArr.add("C"); strArr.add("C++"); strArr.add("Rust");
    strArr.print();

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}
