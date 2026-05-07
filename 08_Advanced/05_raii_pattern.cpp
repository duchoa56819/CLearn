/*
 * =============================================================================
 *  RAII PATTERN & EXCEPTION HANDLING
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 05_raii_pattern.cpp -o 05_raii
 * =============================================================================
 */

#include <iostream>
#include <fstream>
#include <string>
#include <memory>
#include <mutex>
#include <vector>
#include <stdexcept>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// 1. RAII — Resource Acquisition Is Initialization
// ═══════════════════════════════════════════════════════════════════════════
/*
 * RAII = Nguyên tắc cốt lõi của C++
 *
 * Ý tưởng:
 *   - Thu thập tài nguyên trong CONSTRUCTOR
 *   - Giải phóng tài nguyên trong DESTRUCTOR
 *   - Destructor TỰ ĐỘNG gọi khi ra khỏi scope (kể cả khi exception!)
 *
 * Tài nguyên: bộ nhớ, file, mutex, socket, database connection...
 *
 * C: malloc → PHẢI nhớ free()  → dễ quên → memory leak
 * C++ RAII: new/open trong constructor → auto delete/close trong destructor
 */

// ─── RAII File Handler ───────────────────────────────────────────────────
class FileHandler {
    FILE* fp;
    string filename;

public:
    FileHandler(const string& name, const char* mode) : filename(name) {
        fp = fopen(name.c_str(), mode);
        if (!fp) throw runtime_error("Cannot open file: " + name);
        cout << "  [RAII] File opened: " << name << endl;
    }

    ~FileHandler() {
        if (fp) {
            fclose(fp);
            cout << "  [RAII] File closed: " << filename << endl;
        }
    }

    // Disable copy (tài nguyên không nên copy!)
    FileHandler(const FileHandler&) = delete;
    FileHandler& operator=(const FileHandler&) = delete;

    // Enable move
    FileHandler(FileHandler&& other) noexcept
        : fp(other.fp), filename(move(other.filename)) {
        other.fp = nullptr;
    }

    void write(const string& text) {
        if (fp) fprintf(fp, "%s", text.c_str());
    }

    string readAll() {
        if (!fp) return "";
        fseek(fp, 0, SEEK_END);
        long size = ftell(fp);
        rewind(fp);
        string content(size, '\0');
        fread(&content[0], 1, size, fp);
        return content;
    }
};

// ─── RAII Timer ──────────────────────────────────────────────────────────
#include <chrono>

class Timer {
    string label;
    chrono::high_resolution_clock::time_point start;

public:
    Timer(const string& l) : label(l), start(chrono::high_resolution_clock::now()) {
        cout << "  [Timer] " << label << " started" << endl;
    }

    ~Timer() {
        auto end = chrono::high_resolution_clock::now();
        auto ms = chrono::duration_cast<chrono::microseconds>(end - start).count();
        cout << "  [Timer] " << label << " took " << ms << " us" << endl;
    }
};

// ─── Scope Guard (generic RAII cleanup) ──────────────────────────────────
template<typename Func>
class ScopeGuard {
    Func cleanup;
    bool active;

public:
    ScopeGuard(Func f) : cleanup(move(f)), active(true) {}
    ~ScopeGuard() { if (active) cleanup(); }

    void dismiss() { active = false; }  // Hủy bỏ cleanup

    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
};

// Helper
template<typename Func>
ScopeGuard<Func> makeScopeGuard(Func f) {
    return ScopeGuard<Func>(move(f));
}

// ═══════════════════════════════════════════════════════════════════════════
// 2. EXCEPTION HANDLING
// ═══════════════════════════════════════════════════════════════════════════

// Custom exception
class AppError : public runtime_error {
    int error_code;
public:
    AppError(const string& msg, int code)
        : runtime_error(msg), error_code(code) {}

    int code() const { return error_code; }
};

double safe_divide(double a, double b) {
    if (b == 0) throw AppError("Division by zero!", 1001);
    return a / b;
}

int main() {
    cout << "=== RAII & EXCEPTION HANDLING ===" << endl << endl;

    // ─── 1. RAII File ────────────────────────────────────────────────────
    cout << "--- 1. RAII FILE ---" << endl;
    {
        FileHandler file("raii_test.txt", "w");
        file.write("Hello RAII!\n");
        file.write("Auto cleanup!\n");
        // file tự động đóng khi ra khỏi {}
    }

    {
        FileHandler file("raii_test.txt", "r");
        cout << "  Content: " << file.readAll();
    }

    // Cleanup file
    remove("raii_test.txt");

    // ─── 2. RAII Timer ───────────────────────────────────────────────────
    cout << endl << "--- 2. RAII TIMER ---" << endl;
    {
        Timer t("Vector operation");
        vector<int> v(1000000);
        for (int i = 0; i < 1000000; i++) v[i] = i;
        // Timer tự in thời gian khi ra khỏi scope
    }

    // ─── 3. Scope Guard ─────────────────────────────────────────────────
    cout << endl << "--- 3. SCOPE GUARD ---" << endl;
    {
        int* raw = new int(42);
        auto guard = makeScopeGuard([&]() {
            cout << "  [ScopeGuard] Cleaning up raw pointer" << endl;
            delete raw;
        });

        cout << "  *raw = " << *raw << endl;
        // guard tự gọi cleanup khi ra khỏi scope
    }

    // ─── 4. Exception Handling ───────────────────────────────────────────
    cout << endl << "--- 4. EXCEPTION HANDLING ---" << endl;
    /*
     * try { ... }           — Code có thể throw
     * catch (Type& e) {}    — Bắt exception theo kiểu
     * catch (...) {}        — Bắt TẤT CẢ exception
     * throw expr;           — Ném exception
     *
     * Exception hierarchy:
     *   std::exception
     *     ├── std::logic_error
     *     │   ├── std::invalid_argument
     *     │   ├── std::out_of_range
     *     │   └── std::length_error
     *     └── std::runtime_error
     *         ├── std::overflow_error
     *         ├── std::underflow_error
     *         └── std::range_error
     */

    // Try-catch cơ bản
    try {
        double result = safe_divide(10, 3);
        cout << "  10 / 3 = " << result << endl;

        result = safe_divide(10, 0);  // Throws!
        cout << "  Dong nay khong bao gio chay" << endl;
    }
    catch (const AppError& e) {
        cout << "  AppError [" << e.code() << "]: " << e.what() << endl;
    }
    catch (const exception& e) {
        cout << "  Exception: " << e.what() << endl;
    }

    // RAII + Exception = tài nguyên luôn được giải phóng!
    cout << endl << "--- 5. RAII + EXCEPTION ---" << endl;
    try {
        auto ptr = make_unique<int>(42);
        cout << "  *ptr = " << *ptr << endl;
        throw runtime_error("Something went wrong!");
        // ptr vẫn được giải phóng nhờ RAII!
    }
    catch (const exception& e) {
        cout << "  Caught: " << e.what() << endl;
        cout << "  unique_ptr da tu dong giai phong!" << endl;
    }

    // ─── 6. Exception Safety Levels ──────────────────────────────────────
    cout << endl << "--- 6. EXCEPTION SAFETY LEVELS ---" << endl;
    cout << "  ┌──────────────────┬───────────────────────────────────┐" << endl;
    cout << "  │ Level            │ Dam bao                           │" << endl;
    cout << "  ├──────────────────┼───────────────────────────────────┤" << endl;
    cout << "  │ No guarantee     │ Khong dam bao gi (te nhat)       │" << endl;
    cout << "  │ Basic guarantee  │ Khong leak, trang thai hop le    │" << endl;
    cout << "  │ Strong guarantee │ Rollback — nhu chua goi          │" << endl;
    cout << "  │ No-throw         │ Khong bao gio throw (noexcept)   │" << endl;
    cout << "  └──────────────────┴───────────────────────────────────┘" << endl;

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}

/*
 * TÓM TẮT RAII:
 * 1. Thu thập tài nguyên trong Constructor
 * 2. Giải phóng trong Destructor
 * 3. Destructor TỰ ĐỘNG gọi khi ra khỏi scope
 * 4. Kết hợp với exception → tài nguyên luôn an toàn
 * 5. Smart pointers = RAII cho bộ nhớ
 * 6. lock_guard = RAII cho mutex
 * 7. fstream = RAII cho file
 */
