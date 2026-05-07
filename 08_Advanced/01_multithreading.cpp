/*
 * =============================================================================
 *  MULTITHREADING C++ (C++11 <thread>)
 * =============================================================================
 *  📦 Biên dịch:
 *    g++ -std=c++20 -Wall -Wextra -pthread 01_multithreading.cpp -o 01_thread
 *    (Windows MinGW: g++ -std=c++20 01_multithreading.cpp -o 01_thread)
 * =============================================================================
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <vector>
#include <chrono>
#include <future>
#include <numeric>
using namespace std;

mutex mtx;                    // Mutex toàn cục
atomic<int> atomic_counter(0); // Atomic counter

// ─── Hàm chạy trên thread ───────────────────────────────────────────────
void hello_thread(int id) {
    lock_guard<mutex> lock(mtx);  // RAII lock
    cout << "  Thread " << id << " says hello! (thread_id: "
         << this_thread::get_id() << ")" << endl;
}

void count_up(int id, int n) {
    for (int i = 0; i < n; i++) {
        atomic_counter++;  // Thread-safe!
    }
    lock_guard<mutex> lock(mtx);
    cout << "  Thread " << id << " counted " << n << endl;
}

// ─── Race condition demo ─────────────────────────────────────────────────
int unsafe_counter = 0;

void unsafe_increment(int n) {
    for (int i = 0; i < n; i++) {
        unsafe_counter++;  // ⚠️ RACE CONDITION! Không thread-safe!
    }
}

void safe_increment(int n) {
    for (int i = 0; i < n; i++) {
        lock_guard<mutex> lock(mtx);  // Lock trước khi truy cập
        unsafe_counter++;
    }
}

// ─── Async computation ──────────────────────────────────────────────────
long long fib(int n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
}

int main() {
    cout << "=== MULTITHREADING C++ ===" << endl << endl;

    // ═══════════════════════════════════════════════════════════════════
    // 1. TẠO THREAD CƠ BẢN
    // ═══════════════════════════════════════════════════════════════════
    cout << "--- 1. TAO THREAD ---" << endl;
    cout << "  Main thread ID: " << this_thread::get_id() << endl;
    cout << "  Hardware threads: " << thread::hardware_concurrency() << endl;

    // Tạo và join
    vector<thread> threads;
    for (int i = 0; i < 4; i++) {
        threads.emplace_back(hello_thread, i);
    }
    for (auto& t : threads) {
        t.join();  // Đợi thread kết thúc
    }

    // Lambda thread
    thread t1([]() {
        lock_guard<mutex> lock(mtx);
        cout << "  Lambda thread!" << endl;
    });
    t1.join();

    // ═══════════════════════════════════════════════════════════════════
    // 2. MUTEX & RACE CONDITION
    // ═══════════════════════════════════════════════════════════════════
    cout << endl << "--- 2. RACE CONDITION ---" << endl;

    /*
     * Race condition: nhiều thread cùng đọc/ghi 1 biến
     * → Kết quả SAI, không nhất quán
     *
     * Giải pháp:
     *   1. mutex (lock/unlock)
     *   2. lock_guard (RAII)
     *   3. atomic (phép toán nguyên tử)
     */

    // Demo race condition (unsafe)
    unsafe_counter = 0;
    threads.clear();
    for (int i = 0; i < 4; i++) {
        threads.emplace_back(unsafe_increment, 100000);
    }
    for (auto& t : threads) t.join();
    cout << "  Unsafe counter (expected 400000): " << unsafe_counter
         << " (co the sai!)" << endl;

    // Atomic counter (safe)
    atomic_counter = 0;
    threads.clear();
    for (int i = 0; i < 4; i++) {
        threads.emplace_back(count_up, i, 100000);
    }
    for (auto& t : threads) t.join();
    cout << "  Atomic counter: " << atomic_counter
         << " (luon dung!)" << endl;

    // ═══════════════════════════════════════════════════════════════════
    // 3. ASYNC & FUTURE
    // ═══════════════════════════════════════════════════════════════════
    cout << endl << "--- 3. ASYNC & FUTURE ---" << endl;
    /*
     * async: Chạy hàm bất đồng bộ, trả về future
     * future: "Lời hứa" sẽ có kết quả trong tương lai
     * .get(): Đợi và lấy kết quả
     */

    auto start = chrono::high_resolution_clock::now();

    // Song song: tính 2 Fibonacci cùng lúc
    auto f1 = async(launch::async, fib, 35);
    auto f2 = async(launch::async, fib, 36);

    // Đợi kết quả
    long long r1 = f1.get();
    long long r2 = f2.get();

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "  fib(35) = " << r1 << endl;
    cout << "  fib(36) = " << r2 << endl;
    cout << "  Thoi gian (song song): " << duration.count() << "ms" << endl;

    // So sánh: tuần tự
    start = chrono::high_resolution_clock::now();
    r1 = fib(35);
    r2 = fib(36);
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "  Thoi gian (tuan tu):   " << duration.count() << "ms" << endl;

    // ═══════════════════════════════════════════════════════════════════
    // 4. TỔNG KẾT
    // ═══════════════════════════════════════════════════════════════════
    cout << endl;
    cout << "  ┌───────────────┬──────────────────────────────────┐" << endl;
    cout << "  │ Tool          │ Muc dich                         │" << endl;
    cout << "  ├───────────────┼──────────────────────────────────┤" << endl;
    cout << "  │ thread        │ Tao & quan ly thread             │" << endl;
    cout << "  │ mutex         │ Bao ve shared data               │" << endl;
    cout << "  │ lock_guard    │ RAII lock (tu dong unlock)       │" << endl;
    cout << "  │ atomic        │ Phep toan nguyen tu              │" << endl;
    cout << "  │ async/future  │ Tinh toan bat dong bo            │" << endl;
    cout << "  │ condition_var │ Dong bo giua cac thread          │" << endl;
    cout << "  └───────────────┴──────────────────────────────────┘" << endl;

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}
