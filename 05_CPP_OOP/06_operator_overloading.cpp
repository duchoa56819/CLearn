/*
 * =============================================================================
 *  OOP C++ — OPERATOR OVERLOADING
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 06_operator_overloading.cpp -o 06_op
 * =============================================================================
 */

#include <iostream>
#include <cmath>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// Vector2D — Minh họa operator overloading toàn diện
// ═══════════════════════════════════════════════════════════════════════════
class Vector2D {
private:
    double x, y;

public:
    Vector2D(double x = 0, double y = 0) : x(x), y(y) {}

    // Getters
    double getX() const { return x; }
    double getY() const { return y; }
    double length() const { return sqrt(x*x + y*y); }

    // ─── Toán tử số học ──────────────────────────────────────────────────
    Vector2D operator+(const Vector2D& v) const { return {x+v.x, y+v.y}; }
    Vector2D operator-(const Vector2D& v) const { return {x-v.x, y-v.y}; }
    Vector2D operator*(double scalar)     const { return {x*scalar, y*scalar}; }
    Vector2D operator/(double scalar)     const { return {x/scalar, y/scalar}; }
    Vector2D operator-()                  const { return {-x, -y}; }  // Unary minus

    // Dot product (tích vô hướng)
    double operator*(const Vector2D& v) const { return x*v.x + y*v.y; }

    // ─── Toán tử gán hợp ────────────────────────────────────────────────
    Vector2D& operator+=(const Vector2D& v) { x+=v.x; y+=v.y; return *this; }
    Vector2D& operator-=(const Vector2D& v) { x-=v.x; y-=v.y; return *this; }
    Vector2D& operator*=(double s) { x*=s; y*=s; return *this; }

    // ─── Toán tử so sánh ────────────────────────────────────────────────
    bool operator==(const Vector2D& v) const { return x==v.x && y==v.y; }
    bool operator!=(const Vector2D& v) const { return !(*this == v); }

    // ─── Toán tử [] — Truy cập index ────────────────────────────────────
    double& operator[](int idx) {
        if (idx == 0) return x;
        if (idx == 1) return y;
        throw out_of_range("Index phai la 0 hoac 1!");
    }

    const double& operator[](int idx) const {
        if (idx == 0) return x;
        if (idx == 1) return y;
        throw out_of_range("Index phai la 0 hoac 1!");
    }

    // ─── Toán tử () — Function call operator ────────────────────────────
    double operator()(int idx) const {
        return (*this)[idx];
    }

    // ─── Toán tử ++ -- ──────────────────────────────────────────────────
    Vector2D& operator++()   { ++x; ++y; return *this; }      // Prefix
    Vector2D  operator++(int){ Vector2D tmp=*this; ++(*this); return tmp; } // Postfix

    // ─── Friend: Toán tử << >> ───────────────────────────────────────────
    friend ostream& operator<<(ostream& os, const Vector2D& v) {
        os << "(" << v.x << ", " << v.y << ")";
        return os;
    }

    friend istream& operator>>(istream& is, Vector2D& v) {
        cout << "  Nhap x y: ";
        is >> v.x >> v.y;
        return is;
    }

    // Friend: scalar * vector (thứ tự ngược)
    friend Vector2D operator*(double s, const Vector2D& v) {
        return v * s;
    }
};

int main() {
    cout << "=== OPERATOR OVERLOADING ===" << endl << endl;

    Vector2D a(3, 4), b(1, 2);

    // Số học
    cout << "--- TOAN TU SO HOC ---" << endl;
    cout << "  a = " << a << ", b = " << b << endl;
    cout << "  a + b = " << (a + b) << endl;
    cout << "  a - b = " << (a - b) << endl;
    cout << "  a * 2 = " << (a * 2) << endl;
    cout << "  3 * b = " << (3 * b) << endl;
    cout << "  -a    = " << (-a) << endl;
    cout << "  a . b = " << (a * b) << " (dot product)" << endl;
    cout << "  |a|   = " << a.length() << endl;

    // So sánh
    cout << endl << "--- SO SANH ---" << endl;
    cout << "  a == b: " << (a == b ? "true" : "false") << endl;
    cout << "  a != b: " << (a != b ? "true" : "false") << endl;

    // Index
    cout << endl << "--- INDEX ---" << endl;
    cout << "  a[0] = " << a[0] << ", a[1] = " << a[1] << endl;
    a[0] = 10;
    cout << "  Sau a[0] = 10: a = " << a << endl;

    // Gán hợp
    cout << endl << "--- GAN HOP ---" << endl;
    Vector2D c(1, 1);
    c += Vector2D(5, 5);
    cout << "  c += (5,5): c = " << c << endl;
    c *= 2;
    cout << "  c *= 2:     c = " << c << endl;

    // Increment
    cout << endl << "--- INCREMENT ---" << endl;
    Vector2D d(1, 1);
    cout << "  d = " << d << endl;
    cout << "  ++d = " << (++d) << endl;
    cout << "  d++ = " << (d++) << " (gia tri cu)" << endl;
    cout << "  d   = " << d << " (da tang)" << endl;

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}

/*
 * ┌────────────────────────────────────────────────────────────────┐
 * │           TONG KET OPERATOR OVERLOADING                       │
 * ├─────────────────┬──────────────────────────────────────────────┤
 * │ Member function │ a + b → a.operator+(b)                      │
 * │ Friend function │ cout << a → operator<<(cout, a)             │
 * │ Không thể OL    │ :: . .* ?: sizeof typeid                    │
 * │ Prefix ++       │ operator++()     → trả &                   │
 * │ Postfix ++      │ operator++(int)  → trả copy                │
 * └─────────────────┴──────────────────────────────────────────────┘
 */
