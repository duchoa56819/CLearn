/*
 * =============================================================================
 *  MOVE SEMANTICS & RVALUE REFERENCES (C++11)
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 03_move_semantics.cpp -o 03_move
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <cstring>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// MINH HỌA: Class với Move Semantics
// ═══════════════════════════════════════════════════════════════════════════
class MyString {
private:
    char* data;
    size_t len;

public:
    // Default constructor
    MyString() : data(nullptr), len(0) {
        cout << "  [Default Constructor]" << endl;
    }

    // Parameterized constructor
    MyString(const char* s) : len(strlen(s)) {
        cout << "  [Constructor] \"" << s << "\"" << endl;
        data = new char[len + 1];
        strcpy(data, s);
    }

    // ─── COPY Constructor: Deep copy (đắt!) ─────────────────────────────
    /*
     * Gọi khi: MyString b = a; hoặc truyền by value
     * Tạo BẢN SAO MỚI hoàn toàn
     */
    MyString(const MyString& other) : len(other.len) {
        cout << "  [COPY Constructor] \"" << (other.data ? other.data : "") << "\"" << endl;
        data = new char[len + 1];
        strcpy(data, other.data);
    }

    // ─── MOVE Constructor: Steal resources (rẻ!) ─────────────────────────
    /*
     * Gọi khi: MyString b = std::move(a); hoặc return temporary
     * "Ăn cắp" tài nguyên từ đối tượng tạm → O(1)!
     * noexcept: hứa không throw → STL container tối ưu hơn
     */
    MyString(MyString&& other) noexcept : data(other.data), len(other.len) {
        cout << "  [MOVE Constructor] \"" << (data ? data : "") << "\"" << endl;
        other.data = nullptr;  // "Cắt" source → tránh double free
        other.len = 0;
    }

    // ─── COPY Assignment ─────────────────────────────────────────────────
    MyString& operator=(const MyString& other) {
        cout << "  [COPY Assignment]" << endl;
        if (this != &other) {
            delete[] data;
            len = other.len;
            data = new char[len + 1];
            strcpy(data, other.data);
        }
        return *this;
    }

    // ─── MOVE Assignment ─────────────────────────────────────────────────
    MyString& operator=(MyString&& other) noexcept {
        cout << "  [MOVE Assignment]" << endl;
        if (this != &other) {
            delete[] data;       // Giải phóng tài nguyên cũ
            data = other.data;   // Steal
            len = other.len;
            other.data = nullptr; // Nullify source
            other.len = 0;
        }
        return *this;
    }

    // Destructor
    ~MyString() {
        if (data) {
            cout << "  [Destructor] \"" << data << "\"" << endl;
        }
        delete[] data;
    }

    // Getters
    const char* c_str() const { return data ? data : ""; }
    size_t size() const { return len; }
    bool empty() const { return len == 0; }

    friend ostream& operator<<(ostream& os, const MyString& s) {
        os << (s.data ? s.data : "(empty)");
        return os;
    }
};

// Hàm trả về đối tượng tạm (move tự động — RVO/NRVO)
MyString createGreeting(const char* name) {
    MyString result("Hello, ");
    // Compiler có thể tối ưu bằng RVO (Return Value Optimization)
    return result;
}

int main() {
    cout << "=== MOVE SEMANTICS ===" << endl << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 1. LVALUE vs RVALUE
    // ═══════════════════════════════════════════════════════════════════════
    cout << "--- 1. LVALUE vs RVALUE ---" << endl;
    /*
     * Lvalue = có tên, có địa chỉ, tồn tại lâu dài
     *   int x = 42;    // x là lvalue
     *   &x              // Lấy được địa chỉ
     *
     * Rvalue = giá trị tạm, không có tên, sắp bị hủy
     *   42              // Literal
     *   x + y           // Biểu thức tạm
     *   func()          // Giá trị trả về (tạm)
     *
     * & = Lvalue reference  (tham chiếu đến lvalue)
     * && = Rvalue reference (tham chiếu đến rvalue, C++11)
     */

    int x = 42;        // x: lvalue, 42: rvalue
    int& lr = x;       // Lvalue reference
    // int& lr2 = 42;  // ❌ LỖI! Không thể bind rvalue cho &
    int&& rr = 42;     // ✅ Rvalue reference
    const int& cr = 42; // ✅ const& có thể bind rvalue

    cout << "  x=" << x << " lr=" << lr << " rr=" << rr << " cr=" << cr << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 2. COPY vs MOVE
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 2. COPY vs MOVE ---" << endl;

    cout << "\n  >> Tao a:" << endl;
    MyString a("Hello");

    cout << "\n  >> Copy b = a (deep copy, dat!):" << endl;
    MyString b = a;  // COPY constructor

    cout << "\n  >> Move c = move(a) (steal, re!):" << endl;
    MyString c = move(a);  // MOVE constructor

    cout << "\n  a = " << a << " (da bi move — rong!)" << endl;
    cout << "  b = " << b << endl;
    cout << "  c = " << c << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 3. STD::MOVE
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 3. std::move ---" << endl;
    /*
     * std::move() KHÔNG di chuyển gì cả!
     * Nó chỉ CAST lvalue thành rvalue reference
     * → Cho phép gọi move constructor/assignment thay vì copy
     *
     * Sau move: đối tượng nguồn ở trạng thái "valid but unspecified"
     * → Chỉ nên hủy hoặc gán lại, KHÔNG nên đọc dữ liệu
     */

    cout << "  >> Move assignment:" << endl;
    MyString d("World");
    MyString e("!");
    cout << "  Truoc: d=" << d << " e=" << e << endl;
    d = move(e);  // MOVE assignment
    cout << "  Sau:   d=" << d << " e=" << e << " (e da bi move)" << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 4. MOVE VỚI STL
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 4. MOVE VOI STL ---" << endl;

    vector<string> names;

    string name = "Alice";
    cout << "  push_back (copy): name=\"" << name << "\"" << endl;
    names.push_back(name);      // Copy
    cout << "  name van con: \"" << name << "\"" << endl;

    cout << "  push_back (move):" << endl;
    names.push_back(move(name)); // Move — nhanh hơn!
    cout << "  name sau move: \"" << name << "\" (empty)" << endl;

    // emplace_back — construct in-place (tốt nhất!)
    names.emplace_back("Bob");   // Không copy, không move — tạo tại chỗ

    cout << "  names: ";
    for (const auto& n : names) cout << "\"" << n << "\" ";
    cout << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 5. PERFECT FORWARDING (std::forward)
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 5. RULE OF FIVE ---" << endl;
    /*
     * Rule of Five (C++11): Nếu bạn định nghĩa BẤT KỲ cái nào,
     * hãy định nghĩa TẤT CẢ 5:
     *
     * 1. Destructor
     * 2. Copy Constructor
     * 3. Copy Assignment Operator
     * 4. Move Constructor
     * 5. Move Assignment Operator
     *
     * Hoặc Rule of Zero: Không định nghĩa cái nào
     * (dùng smart pointers, STL containers — chúng tự quản lý!)
     */

    cout << "  Rule of Five: Destructor, Copy Ctor, Copy =, Move Ctor, Move =" << endl;
    cout << "  Rule of Zero: Dung smart pointers + STL containers!" << endl;

    cout << endl << "--- CLEANUP ---" << endl;
    return 0;
}
