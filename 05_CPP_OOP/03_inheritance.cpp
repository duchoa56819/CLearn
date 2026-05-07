/*
 * =============================================================================
 *  OOP C++ — INHERITANCE (KẾ THỪA) & POLYMORPHISM (ĐA HÌNH)
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 03_inheritance.cpp -o 03_inherit
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <memory>

using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// 1. KẾ THỪA CƠ BẢN
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Kế thừa: Tạo class mới (derived) từ class có sẵn (base)
 * Derived class thừa hưởng data + methods của base
 *
 * Cú pháp: class Derived : access_modifier Base { ... };
 *
 * Access khi kế thừa:
 * ┌────────────┬─────────────────────────────────────────┐
 * │ Kế thừa    │ Base members trong Derived              │
 * ├────────────┼─────────────────────────────────────────┤
 * │ public     │ public→public, protected→protected     │
 * │ protected  │ public→protected, protected→protected  │
 * │ private    │ public→private, protected→private      │
 * └────────────┴─────────────────────────────────────────┘
 * (private members của base KHÔNG BAO GIỜ truy cập trực tiếp)
 */

// ─── Base Class ──────────────────────────────────────────────────────────
class HinhHoc {
protected:  // Truy cập từ class con
    string ten;
    string mau;

public:
    HinhHoc(const string& t = "HinhHoc", const string& m = "khong mau")
        : ten(t), mau(m) {
        cout << "  [Base::Constructor] " << ten << endl;
    }

    virtual ~HinhHoc() {
        cout << "  [Base::Destructor] " << ten << endl;
    }

    // ─── Virtual Functions (Đa hình) ────────────────────────────────────
    /*
     * virtual: cho phép class con OVERRIDE (ghi đè)
     * Khi gọi qua con trỏ/tham chiếu base → chạy phiên bản của DERIVED
     * = Runtime Polymorphism (đa hình lúc chạy)
     *
     * Không có virtual → Early Binding (gọi phiên bản base)
     * Có virtual → Late Binding (gọi phiên bản đúng kiểu thực)
     */
    virtual double dienTich() const { return 0; }
    virtual double chuVi() const { return 0; }

    virtual void inThongTin() const {
        cout << "  " << ten << " [mau: " << mau
             << "] S=" << dienTich()
             << " C=" << chuVi() << endl;
    }

    string getTen() const { return ten; }
};

// ─── Derived Class: Hình Tròn ────────────────────────────────────────────
class HinhTron : public HinhHoc {
private:
    double ban_kinh;

public:
    HinhTron(double r, const string& m = "do")
        : HinhHoc("HinhTron", m), ban_kinh(r) {
        cout << "  [Derived::Constructor] HinhTron r=" << r << endl;
    }

    ~HinhTron() override {
        cout << "  [Derived::Destructor] HinhTron" << endl;
    }

    // Override virtual functions
    double dienTich() const override { return M_PI * ban_kinh * ban_kinh; }
    double chuVi() const override { return 2 * M_PI * ban_kinh; }
};

// ─── Derived Class: Hình Chữ Nhật ───────────────────────────────────────
class HinhChuNhat : public HinhHoc {
protected:
    double dai, rong;

public:
    HinhChuNhat(double d, double r, const string& m = "xanh")
        : HinhHoc("HinhChuNhat", m), dai(d), rong(r) {}

    double dienTich() const override { return dai * rong; }
    double chuVi() const override { return 2 * (dai + rong); }
};

// ─── Multilevel Inheritance: Hình Vuông kế thừa Hình Chữ Nhật ───────────
class HinhVuong : public HinhChuNhat {
public:
    HinhVuong(double canh, const string& m = "vang")
        : HinhChuNhat(canh, canh, m) {
        ten = "HinhVuong";  // Truy cập protected member từ base
    }
};

// ─── Derived Class: Tam Giác ─────────────────────────────────────────────
class TamGiac : public HinhHoc {
private:
    double a, b, c;  // 3 cạnh

public:
    TamGiac(double a, double b, double c, const string& m = "tim")
        : HinhHoc("TamGiac", m), a(a), b(b), c(c) {}

    double chuVi() const override { return a + b + c; }

    double dienTich() const override {
        double s = chuVi() / 2;  // Nửa chu vi
        return sqrt(s * (s-a) * (s-b) * (s-c));  // Heron's formula
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// 2. ABSTRACT CLASS (LỚP TRỪU TƯỢNG)
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Pure virtual function: virtual type func() = 0;
 * Class có ít nhất 1 pure virtual → Abstract class
 * KHÔNG THỂ tạo object từ abstract class
 * Class con PHẢI override tất cả pure virtual
 */

class DongVat {
protected:
    string ten;
    int tuoi;

public:
    DongVat(const string& t, int tu) : ten(t), tuoi(tu) {}
    virtual ~DongVat() = default;

    // Pure virtual — class con PHẢI implement
    virtual void keu() const = 0;
    virtual string loai() const = 0;

    // Virtual thường — class con CÓ THỂ override
    virtual void inThongTin() const {
        cout << "  " << loai() << ": " << ten
             << " (" << tuoi << " tuoi) — ";
        keu();
    }
};

class Cho : public DongVat {
public:
    Cho(const string& t, int tu) : DongVat(t, tu) {}
    void keu() const override { cout << "Gau gau!" << endl; }
    string loai() const override { return "Cho"; }
};

class Meo : public DongVat {
public:
    Meo(const string& t, int tu) : DongVat(t, tu) {}
    void keu() const override { cout << "Meo meo!" << endl; }
    string loai() const override { return "Meo"; }
};

class Chim : public DongVat {
public:
    Chim(const string& t, int tu) : DongVat(t, tu) {}
    void keu() const override { cout << "Chip chip!" << endl; }
    string loai() const override { return "Chim"; }
};

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main() {
    cout << "=== INHERITANCE & POLYMORPHISM ===" << endl << endl;

    // ─── 1. Tạo objects ──────────────────────────────────────────────────
    cout << "--- 1. KE THUA CO BAN ---" << endl;
    HinhTron ht(5, "do");
    HinhChuNhat hcn(6, 4, "xanh");
    HinhVuong hv(5, "vang");
    TamGiac tg(3, 4, 5, "tim");

    cout << endl;
    ht.inThongTin();
    hcn.inThongTin();
    hv.inThongTin();
    tg.inThongTin();

    // ─── 2. Đa hình (Polymorphism) ──────────────────────────────────────
    cout << endl << "--- 2. DA HINH ---" << endl;

    /*
     * ĐA HÌNH = cùng interface (base class pointer/reference)
     *           nhưng hành vi khác nhau tùy kiểu thực
     *
     * HinhHoc *p → gọi p->dienTich()
     *   → Nếu p trỏ đến HinhTron → gọi HinhTron::dienTich()
     *   → Nếu p trỏ đến HinhChuNhat → gọi HinhChuNhat::dienTich()
     */

    // Mảng con trỏ base class → chứa nhiều kiểu khác nhau!
    vector<unique_ptr<HinhHoc>> hinh_ve;
    hinh_ve.push_back(make_unique<HinhTron>(3, "do"));
    hinh_ve.push_back(make_unique<HinhChuNhat>(5, 3, "xanh"));
    hinh_ve.push_back(make_unique<HinhVuong>(4, "vang"));
    hinh_ve.push_back(make_unique<TamGiac>(5, 12, 13, "cam"));

    cout << "  Duyet mang da hinh:" << endl;
    double tong_dien_tich = 0;
    for (const auto& h : hinh_ve) {
        h->inThongTin();
        tong_dien_tich += h->dienTich();
    }
    cout << "  Tong dien tich: " << tong_dien_tich << endl;

    // ─── 3. Abstract Class ───────────────────────────────────────────────
    cout << endl << "--- 3. ABSTRACT CLASS ---" << endl;

    // DongVat dv("test", 1);  // ❌ LỖI! Không thể tạo object abstract

    vector<unique_ptr<DongVat>> trai;
    trai.push_back(make_unique<Cho>("Rex", 3));
    trai.push_back(make_unique<Meo>("Miu", 2));
    trai.push_back(make_unique<Chim>("Chichi", 1));
    trai.push_back(make_unique<Cho>("Buddy", 5));

    for (const auto& dv : trai) {
        dv->inThongTin();
    }

    // ─── 4. Dynamic Cast ─────────────────────────────────────────────────
    cout << endl << "--- 4. DYNAMIC CAST ---" << endl;

    DongVat *animal = new Cho("Max", 4);

    // Kiểm tra kiểu thực tại runtime
    Cho *cho = dynamic_cast<Cho*>(animal);
    if (cho) {
        cout << "  la Cho: ";
        cho->keu();
    }

    Meo *meo = dynamic_cast<Meo*>(animal);
    if (!meo) {
        cout << "  KHONG phai Meo" << endl;
    }

    delete animal;

    cout << endl << "--- DESTRUCTOR ---" << endl;
    return 0;
}

/*
 * =============================================================================
 *  📝 TÓM TẮT:
 *  1. Kế thừa: class Derived : public Base
 *  2. protected: truy cập từ class con
 *  3. virtual: cho phép override → đa hình runtime
 *  4. override: keyword C++11 — xác nhận ghi đè
 *  5. = 0: pure virtual → abstract class → KHÔNG tạo object được
 *  6. virtual ~Destructor: BẮT BUỘC khi dùng đa hình qua con trỏ!
 *  7. dynamic_cast: kiểm tra kiểu thực tại runtime
 *  8. unique_ptr: quản lý bộ nhớ tự động (sẽ học chi tiết ở bài sau)
 * =============================================================================
 */
