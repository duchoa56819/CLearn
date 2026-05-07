/*
 * =============================================================================
 *  STL CONTAINERS & ALGORITHMS
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 03_stl_containers.cpp -o 03_stl
 * =============================================================================
 */

#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <stack>
#include <queue>
#include <string>
#include <algorithm>
#include <numeric>
#include <functional>
using namespace std;

// Helper: In container
template<typename Container>
void printContainer(const string& name, const Container& c) {
    cout << "  " << name << ": [";
    bool first = true;
    for (const auto& item : c) {
        if (!first) cout << ", ";
        cout << item;
        first = false;
    }
    cout << "] (size=" << c.size() << ")" << endl;
}

int main() {
    cout << "=== STL CONTAINERS & ALGORITHMS ===" << endl << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 1. VECTOR — Mảng động (dùng phổ biến nhất!)
    // ═══════════════════════════════════════════════════════════════════════
    cout << "--- 1. VECTOR ---" << endl;
    /*
     * Tính chất: Truy cập ngẫu nhiên O(1), thêm cuối O(1)*, xóa cuối O(1)
     *           Thêm/xóa giữa O(n)
     *           Tự động resize khi đầy
     */

    vector<int> v = {5, 3, 8, 1, 9};
    v.push_back(2);          // Thêm cuối
    v.emplace_back(7);       // Thêm cuối (hiệu quả hơn push_back)
    v.insert(v.begin() + 2, 99); // Chèn tại vị trí 2
    printContainer("vector", v);

    v.erase(v.begin() + 2); // Xóa tại vị trí 2
    v.pop_back();            // Xóa cuối
    printContainer("sau xoa", v);

    cout << "  front=" << v.front() << " back=" << v.back()
         << " v[2]=" << v[2] << " size=" << v.size()
         << " capacity=" << v.capacity() << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 2. LIST — Danh sách liên kết đôi
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 2. LIST ---" << endl;
    /*
     * Thêm/xóa bất kỳ đâu O(1) (nếu có iterator)
     * KHÔNG có truy cập ngẫu nhiên [], at()
     */

    list<string> lst = {"banana", "apple", "cherry"};
    lst.push_front("avocado");
    lst.push_back("date");
    lst.sort();
    printContainer("list sorted", lst);
    lst.reverse();
    printContainer("reversed", lst);

    // ═══════════════════════════════════════════════════════════════════════
    // 3. SET & MAP — Cây cân bằng (sắp xếp tự động)
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 3. SET (tu dong sap xep, khong trung) ---" << endl;

    set<int> s = {5, 3, 8, 1, 9, 3, 5};  // Tự loại trùng!
    s.insert(4);
    printContainer("set", s);
    cout << "  Tim 8: " << (s.count(8) ? "Co" : "Khong") << endl;

    cout << endl << "--- 4. MAP (key-value, sap xep theo key) ---" << endl;

    map<string, int> ages;
    ages["Alice"] = 25;
    ages["Bob"] = 30;
    ages["Charlie"] = 28;
    ages.insert({"Diana", 22});
    ages.emplace("Eve", 27);

    for (const auto& [name, age] : ages) {  // Structured bindings (C++17)
        cout << "  " << name << ": " << age << " tuoi" << endl;
    }

    // Kiểm tra key tồn tại
    if (ages.find("Bob") != ages.end()) {
        cout << "  Bob: " << ages["Bob"] << " tuoi" << endl;
    }

    // ═══════════════════════════════════════════════════════════════════════
    // 4. UNORDERED MAP/SET — Hash table (O(1) trung bình)
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 5. UNORDERED_MAP (hash table, O(1)) ---" << endl;

    unordered_map<string, double> prices = {
        {"apple", 2.5}, {"banana", 1.2}, {"cherry", 5.0}
    };
    prices["grape"] = 3.8;

    for (const auto& [item, price] : prices) {
        cout << "  " << item << ": $" << price << endl;
    }

    // Đếm tần suất (ứng dụng phổ biến nhất!)
    cout << endl << "  --- Dem tan suat ---" << endl;
    string text = "hello world hello cpp hello";
    unordered_map<string, int> freq;
    // Tách từ đơn giản
    string word;
    for (char c : text) {
        if (c == ' ') {
            if (!word.empty()) { freq[word]++; word.clear(); }
        } else {
            word += c;
        }
    }
    if (!word.empty()) freq[word]++;

    for (const auto& [w, f] : freq) {
        cout << "    \"" << w << "\": " << f << " lan" << endl;
    }

    // ═══════════════════════════════════════════════════════════════════════
    // 5. STACK & QUEUE (Adapters)
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 6. STACK & QUEUE ---" << endl;

    stack<int> stk;
    stk.push(10); stk.push(20); stk.push(30);
    cout << "  Stack top: " << stk.top() << endl;
    stk.pop();
    cout << "  Sau pop, top: " << stk.top() << endl;

    queue<string> q;
    q.push("First"); q.push("Second"); q.push("Third");
    cout << "  Queue front: " << q.front() << ", back: " << q.back() << endl;
    q.pop();
    cout << "  Sau pop, front: " << q.front() << endl;

    // Priority Queue (max-heap mặc định)
    priority_queue<int> pq;
    pq.push(30); pq.push(10); pq.push(50); pq.push(20);
    cout << "  Priority Queue (max-heap): ";
    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
    cout << endl;

    // Min-heap
    priority_queue<int, vector<int>, greater<int>> min_pq;
    min_pq.push(30); min_pq.push(10); min_pq.push(50); min_pq.push(20);
    cout << "  Min-heap: ";
    while (!min_pq.empty()) {
        cout << min_pq.top() << " ";
        min_pq.pop();
    }
    cout << endl;

    // ═══════════════════════════════════════════════════════════════════════
    // 6. STL ALGORITHMS
    // ═══════════════════════════════════════════════════════════════════════
    cout << endl << "--- 7. STL ALGORITHMS ---" << endl;

    vector<int> nums = {5, 2, 8, 1, 9, 3, 7, 4, 6, 10};
    printContainer("ban dau", nums);

    // Sort
    sort(nums.begin(), nums.end());
    printContainer("sort tang", nums);

    sort(nums.begin(), nums.end(), greater<int>());
    printContainer("sort giam", nums);

    // Sort với lambda (custom comparator)
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return (a % 2) < (b % 2);  // Số chẵn trước số lẻ
    });
    printContainer("chan truoc", nums);

    // Find
    sort(nums.begin(), nums.end());
    auto it = find(nums.begin(), nums.end(), 7);
    if (it != nums.end()) {
        cout << "  Tim 7 tai vi tri: " << (it - nums.begin()) << endl;
    }

    // Binary search (yêu cầu mảng đã sắp xếp)
    cout << "  binary_search(7): "
         << (binary_search(nums.begin(), nums.end(), 7) ? "Co" : "Khong") << endl;

    // Min/Max
    cout << "  min_element: " << *min_element(nums.begin(), nums.end()) << endl;
    cout << "  max_element: " << *max_element(nums.begin(), nums.end()) << endl;

    // Accumulate (tổng)
    int sum = accumulate(nums.begin(), nums.end(), 0);
    cout << "  Tong: " << sum << endl;

    // Count
    cout << "  So phan tu chan: "
         << count_if(nums.begin(), nums.end(), [](int x){ return x%2==0; })
         << endl;

    // Transform (biến đổi)
    vector<int> doubled(nums.size());
    transform(nums.begin(), nums.end(), doubled.begin(),
              [](int x){ return x * 2; });
    printContainer("x2", doubled);

    // Remove-erase idiom (xóa phần tử)
    auto new_end = remove_if(nums.begin(), nums.end(),
                             [](int x){ return x > 7; });
    nums.erase(new_end, nums.end());
    printContainer("xoa > 7", nums);

    // For_each
    cout << "  for_each: ";
    for_each(nums.begin(), nums.end(), [](int x){ cout << x << " "; });
    cout << endl;

    // ─── Lambda expressions ──────────────────────────────────────────────
    cout << endl << "--- 8. LAMBDA ---" << endl;

    /*
     * [capture](params) -> return_type { body }
     *
     * Capture:
     *   []      = không capture
     *   [=]     = capture tất cả by value
     *   [&]     = capture tất cả by reference
     *   [x]     = capture x by value
     *   [&x]    = capture x by reference
     *   [=, &x] = tất cả by value, riêng x by reference
     */

    int factor = 3;
    auto multiply = [factor](int x) { return x * factor; };
    cout << "  multiply(5) = " << multiply(5) << endl;

    auto add = [](int a, int b) -> int { return a + b; };
    cout << "  add(3, 4) = " << add(3, 4) << endl;

    // Mutable lambda (sửa captured variable)
    int counter = 0;
    auto increment = [counter]() mutable { return ++counter; };
    cout << "  increment: " << increment() << " " << increment() << " " << increment() << endl;
    cout << "  counter goc van = " << counter << " (by value)" << endl;

    // Generic lambda (C++14)
    auto print = [](const auto& x) { cout << x << " "; };
    cout << "  Generic lambda: ";
    print(42); print(3.14); print("hello");
    cout << endl;

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}

/*
 * ┌─────────────────────┬────────┬────────┬─────────┬──────────┐
 * │ Container           │ Insert │ Search │ Access  │ Ordered? │
 * ├─────────────────────┼────────┼────────┼─────────┼──────────┤
 * │ vector              │ O(1)*  │ O(n)   │ O(1)    │ No       │
 * │ list                │ O(1)   │ O(n)   │ O(n)    │ No       │
 * │ deque               │ O(1)   │ O(n)   │ O(1)    │ No       │
 * │ set/map             │ O(lgn) │ O(lgn) │ O(lgn)  │ Yes      │
 * │ unordered_set/map   │ O(1)   │ O(1)   │ O(1)    │ No       │
 * │ priority_queue      │ O(lgn) │ —      │ O(1)top │ Heap     │
 * └─────────────────────┴────────┴────────┴─────────┴──────────┘
 */
