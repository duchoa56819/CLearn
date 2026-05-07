/*
 * =============================================================================
 *  OOP C++ — CLASSES & ENCAPSULATION
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 01_classes.cpp -o 01_classes
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// 1. CLASS CƠ BẢN
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Class = blueprint (bản thiết kế) để tạo đối tượng
 * Object = thực thể cụ thể được tạo từ class
 *
 * 4 trụ cột OOP:
 *   1. Encapsulation  (Đóng gói)     — gom data + method, ẩn chi tiết
 *   2. Inheritance    (Kế thừa)       — tạo class mới từ class có sẵn
 *   3. Polymorphism   (Đa hình)       — cùng interface, hành vi khác nhau
 *   4. Abstraction    (Trừu tượng)    — ẩn implementation, chỉ lộ interface
 */

// ─── Class vs Struct ─────────────────────────────────────────────────────
/*
 * struct: mặc định public  (giống C struct + thêm methods)
 * class:  mặc định private (OOP chính thống)
 *
 * Quy ước: Dùng struct cho data đơn giản, class cho OOP
 */

class HinhTron {
// ─── Access Modifiers ────────────────────────────────────────────────────
/*
 * private:   Chỉ truy cập từ trong class (mặc định)
 * protected: Truy cập từ class và class con (kế thừa)
 * public:    Truy cập từ bất kỳ đâu
 */
private:
    double ban_kinh;   // Dữ liệu ẩn (encapsulation)
    string mau_sac;

public:
    // ─── Constructor (Hàm khởi tạo) ─────────────────────────────────────
    HinhTron() : ban_kinh(1.0), mau_sac("do") {
        cout << "  [Constructor] HinhTron mac dinh (r=1.0)" << endl;
    }

    HinhTron(double r, const string& mau = "xanh")
        : ban_kinh(r), mau_sac(mau) {
        cout << "  [Constructor] HinhTron(r=" << r << ", mau=" << mau << ")" << endl;
    }

    // ─── Destructor (Hàm hủy) ───────────────────────────────────────────
    ~HinhTron() {
        cout << "  [Destructor] HinhTron(r=" << ban_kinh << ") bi huy" << endl;
    }

    // ─── Getter/Setter (Encapsulation) ──────────────────────────────────
    double getBanKinh() const { return ban_kinh; }  // const = không sửa đổi

    void setBanKinh(double r) {
        if (r > 0) ban_kinh = r;  // Validation!
        else cout << "  Loi: Ban kinh phai > 0!" << endl;
    }

    string getMauSac() const { return mau_sac; }
    void setMauSac(const string& m) { mau_sac = m; }

    // ─── Methods ─────────────────────────────────────────────────────────
    double dienTich() const {
        return M_PI * ban_kinh * ban_kinh;
    }

    double chuVi() const {
        return 2 * M_PI * ban_kinh;
    }

    // ─── this pointer ────────────────────────────────────────────────────
    /*
     * this = con trỏ đến object hiện tại
     * Dùng khi tham số trùng tên với member
     */
    HinhTron& phongTo(double he_so) {
        this->ban_kinh *= he_so;
        return *this;  // Trả về chính object → method chaining
    }

    // ─── Friend function (truy cập private) ─────────────────────────────
    friend ostream& operator<<(ostream& os, const HinhTron& ht);

    // ─── In thông tin ────────────────────────────────────────────────────
    void inThongTin() const {
        cout << "  HinhTron[r=" << ban_kinh
             << ", mau=" << mau_sac
             << ", S=" << dienTich()
             << ", C=" << chuVi() << "]" << endl;
    }
};

// Friend function — truy cập private từ bên ngoài
ostream& operator<<(ostream& os, const HinhTron& ht) {
    os << "HinhTron(r=" << ht.ban_kinh << ", mau=" << ht.mau_sac << ")";
    return os;
}

// ═══════════════════════════════════════════════════════════════════════════
// 2. CLASS VỚI STATIC MEMBERS
// ═══════════════════════════════════════════════════════════════════════════
class SinhVien {
private:
    string ho_ten;
    int    mssv;
    float  diem;

    static int tong_sv;  // Đếm tổng số SV được tạo

public:
    SinhVien(const string& ten, int ms, float d)
        : ho_ten(ten), mssv(ms), diem(d) {
        tong_sv++;
    }

    ~SinhVien() { tong_sv--; }

    // Static method — gọi không cần object
    static int getTongSV() { return tong_sv; }

    // Getters
    string getHoTen() const { return ho_ten; }
    int getMSSV() const { return mssv; }
    float getDiem() const { return diem; }

    string xepLoai() const {
        if (diem >= 9.0) return "Xuat sac";
        if (diem >= 8.0) return "Gioi";
        if (diem >= 7.0) return "Kha";
        if (diem >= 5.0) return "Trung binh";
        return "Yeu";
    }

    void in() const {
        cout << "  [" << mssv << "] " << ho_ten
             << " | Diem: " << diem
             << " | " << xepLoai() << endl;
    }
};

// Khởi tạo static member NGOÀI class
int SinhVien::tong_sv = 0;

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main() {
    cout << "=== OOP C++: CLASSES ===" << endl << endl;

    // ─── 1. Tạo object ──────────────────────────────────────────────────
    cout << "--- 1. TAO OBJECT ---" << endl;

    HinhTron ht1;                        // Default constructor
    HinhTron ht2(5.0, "xanh");           // Parameterized
    HinhTron ht3(3.0);                   // Partial params

    cout << endl;
    ht1.inThongTin();
    ht2.inThongTin();
    ht3.inThongTin();

    // ─── 2. Getter/Setter ────────────────────────────────────────────────
    cout << endl << "--- 2. GETTER/SETTER ---" << endl;
    ht1.setBanKinh(7.0);
    ht1.setMauSac("vang");
    cout << "  ht1 sau thay doi: " << ht1 << endl;

    ht1.setBanKinh(-5);  // Validation!

    // ─── 3. Method chaining ──────────────────────────────────────────────
    cout << endl << "--- 3. METHOD CHAINING ---" << endl;
    ht3.phongTo(2).phongTo(3);  // r = 3 * 2 * 3 = 18
    cout << "  ht3 sau phong to: " << ht3 << endl;

    // ─── 4. Static members ───────────────────────────────────────────────
    cout << endl << "--- 4. STATIC MEMBERS ---" << endl;

    cout << "  Tong SV truoc: " << SinhVien::getTongSV() << endl;

    SinhVien sv1("Nguyen Van A", 1001, 8.5);
    SinhVien sv2("Tran Thi B", 1002, 9.2);
    SinhVien sv3("Le Van C", 1003, 6.0);

    cout << "  Tong SV sau: " << SinhVien::getTongSV() << endl;

    sv1.in();
    sv2.in();
    sv3.in();

    // ─── 5. Dynamic object ──────────────────────────────────────────────
    cout << endl << "--- 5. DYNAMIC OBJECT ---" << endl;

    HinhTron *ptr = new HinhTron(10.0, "tim");
    ptr->inThongTin();
    cout << "  Dien tich: " << ptr->dienTich() << endl;
    delete ptr;  // Gọi destructor

    cout << endl << "--- DESTRUCTOR SE DUOC GOI ---" << endl;
    return 0;
    // Destructor của ht1, ht2, ht3 sẽ được gọi tự động ở đây
}

/*
 * =============================================================================
 *  📝 TÓM TẮT:
 *  1. class: mặc định private, struct: mặc định public
 *  2. Encapsulation: private data + public getter/setter
 *  3. Constructor khởi tạo, Destructor dọn dẹp
 *  4. this: con trỏ đến object hiện tại
 *  5. static member: thuộc class, không thuộc object
 *  6. friend: cho phép truy cập private từ ngoài
 *  7. new/delete: cấp phát dynamic object trên heap
 * =============================================================================
 */
