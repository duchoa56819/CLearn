/*
 * =============================================================================
 *  SMART POINTERS — QUẢN LÝ BỘ NHỚ TỰ ĐỘNG (C++11)
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 02_smart_pointers.cpp -o 02_smart
 * =============================================================================
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Resource {
    string name;
public:
    Resource(const string& n) : name(n) {
        cout << "  [+] Resource \"" << name << "\" created" << endl;
    }
    ~Resource() {
        cout << "  [-] Resource \"" << name << "\" destroyed" << endl;
    }
    void use() const { cout << "  Using \"" << name << "\"" << endl; }
    string getName() const { return name; }
};

int main() {
    cout << "=== SMART POINTERS ===" << endl << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 1. unique_ptr — SỞ HỮU ĐỘC QUYỀN
    // ═══════════════════════════════════════════════════════════════════════
    cout << "--- 1. unique_ptr ---" << endl;
    /*
     * unique_ptr = CHỈ 1 owner duy nhất
     * Tự động delete khi ra khỏi scope
     * KHÔNG THỂ copy, CHỈ CÓ THỂ move
     * Dùng khi: ownership rõ ràng, 1 chủ sở hữu
     */

    {
        // Cách tạo (ưu tiên make_unique)
        auto res1 = make_unique<Resource>("File");
        res1->use();

        // unique_ptr<Resource> res2 = res1;  // ❌ LỖI! Không copy được!
        unique_ptr<Resource> res2 = move(res1);  // ✅ Transfer ownership
        res2->use();

        if (!res1) {
            cout << "  res1 = nullptr (da move)" << endl;
        }
    } // res2 tự động delete ở đây
    cout << "  (Ra khoi scope — tu dong giai phong)" << endl;

    // unique_ptr với mảng
    auto arr = make_unique<int[]>(5);
    for (int i = 0; i < 5; i++) arr[i] = i * 10;
    cout << "  unique_ptr<int[]>: ";
    for (int i = 0; i < 5; i++) cout << arr[i] << " ";
    cout << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 2. shared_ptr — SỞ HỮU CHIA SẺ
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 2. shared_ptr ---" << endl;
    /*
     * shared_ptr = NHIỀU owner cùng sở hữu
     * Dùng reference counting — đếm số owner
     * Tự delete khi count = 0 (owner cuối cùng hủy)
     * CÓ THỂ copy (tăng ref count)
     */

    {
        auto sp1 = make_shared<Resource>("Database");
        cout << "  ref_count = " << sp1.use_count() << endl;  // 1

        {
            shared_ptr<Resource> sp2 = sp1;  // Copy → ref_count++
            cout << "  ref_count = " << sp1.use_count() << endl;  // 2

            shared_ptr<Resource> sp3 = sp1;
            cout << "  ref_count = " << sp1.use_count() << endl;  // 3

            sp2->use();
        } // sp2, sp3 bị hủy → ref_count giảm

        cout << "  ref_count = " << sp1.use_count() << endl;  // 1
    } // sp1 bị hủy → ref_count = 0 → delete!

    // ═══════════════════════════════════════════════════════════════════════
    // 3. weak_ptr — THAM CHIẾU YẾU (Tránh circular reference)
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 3. weak_ptr ---" << endl;
    /*
     * weak_ptr = tham chiếu KHÔNG tăng ref count
     * Dùng để tránh circular reference (memory leak!)
     * Phải convert sang shared_ptr (lock()) trước khi dùng
     */

    weak_ptr<Resource> weak;
    {
        auto shared = make_shared<Resource>("Cache");
        weak = shared;  // Không tăng ref count!
        cout << "  ref_count = " << shared.use_count() << endl;  // Vẫn 1

        // Dùng weak_ptr
        if (auto locked = weak.lock()) {  // Convert thành shared_ptr
            locked->use();
            cout << "  ref_count (locked) = " << locked.use_count() << endl;
        }
    } // shared bị hủy → Resource deleted

    // weak_ptr giờ expired
    if (weak.expired()) {
        cout << "  weak_ptr expired! (resource da bi huy)" << endl;
    }

    // ═══════════════════════════════════════════════════════════════════════
    // 4. ỨNG DỤNG THỰC TẾ — Polymorphism với Smart Pointers
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 4. UNG DUNG ---" << endl;

    // Vector of unique_ptr → polymorphism an toàn
    vector<unique_ptr<Resource>> resources;
    resources.push_back(make_unique<Resource>("Config"));
    resources.push_back(make_unique<Resource>("Logger"));
    resources.push_back(make_unique<Resource>("Network"));

    cout << "  Duyet resources:" << endl;
    for (const auto& r : resources) {
        cout << "    "; r->use();
    }

    cout << endl << "  Giai phong tu dong..." << endl;
    resources.clear();  // Tất cả unique_ptr tự delete

    // ═══════════════════════════════════════════════════════════════════════
    // SO SÁNH
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl;
    cout << "  ┌──────────────┬───────────┬──────────┬──────────────┐" << endl;
    cout << "  │ Loai         │ Copy?     │ Move?    │ Ref Count?   │" << endl;
    cout << "  ├──────────────┼───────────┼──────────┼──────────────┤" << endl;
    cout << "  │ unique_ptr   │ KHONG     │ CO       │ KHONG        │" << endl;
    cout << "  │ shared_ptr   │ CO        │ CO       │ CO           │" << endl;
    cout << "  │ weak_ptr     │ CO        │ CO       │ KHONG (yeu)  │" << endl;
    cout << "  └──────────────┴───────────┴──────────┴──────────────┘" << endl;

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}

/*
 * QUY TẮC:
 * 1. Ưu tiên unique_ptr (ownership rõ ràng, nhẹ nhất)
 * 2. shared_ptr khi cần chia sẻ ownership
 * 3. weak_ptr khi cần tham chiếu mà không muốn giữ alive
 * 4. LUÔN dùng make_unique/make_shared (không dùng new trực tiếp)
 * 5. KHÔNG DÙNG raw pointer (new/delete) trừ khi bắt buộc!
 */
