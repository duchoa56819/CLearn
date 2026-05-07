/*
 * =============================================================================
 *  DESIGN PATTERNS IN C++
 *  Gồm: Singleton, Factory, Observer, Strategy
 * =============================================================================
 *  📦 Biên dịch: g++ -std=c++20 -Wall -Wextra 01_singleton.cpp -o 01_patterns
 * =============================================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ═══════════════════════════════════════════════════════════════════════════
// 1. SINGLETON — Chỉ 1 instance duy nhất
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Khi nào dùng: Config manager, Logger, Database connection pool
 * Thread-safe: Meyers' Singleton (C++11 đảm bảo)
 */

class Logger {
private:
    vector<string> logs;

    // Private constructor → không ai tạo được từ ngoài
    Logger() { cout << "  [Logger] Singleton created" << endl; }

public:
    // Xóa copy & move
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // Meyers' Singleton — thread-safe từ C++11
    static Logger& getInstance() {
        static Logger instance;  // Tạo 1 lần, sống mãi mãi
        return instance;
    }

    void log(const string& msg) {
        logs.push_back(msg);
        cout << "  [LOG] " << msg << endl;
    }

    void printAll() const {
        cout << "  === All Logs (" << logs.size() << ") ===" << endl;
        for (const auto& l : logs) cout << "    " << l << endl;
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// 2. FACTORY — Tạo object mà không lộ logic khởi tạo
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Khi nào dùng: Tạo object dựa trên input/config, plugin system
 */

// Interface (abstract class)
class Button {
public:
    virtual ~Button() = default;
    virtual void render() const = 0;
    virtual void click() const = 0;
};

class WindowsButton : public Button {
public:
    void render() const override { cout << "  [Windows Button] rendered" << endl; }
    void click() const override { cout << "  [Windows Button] clicked!" << endl; }
};

class MacButton : public Button {
public:
    void render() const override { cout << "  [Mac Button] rendered" << endl; }
    void click() const override { cout << "  [Mac Button] clicked!" << endl; }
};

class LinuxButton : public Button {
public:
    void render() const override { cout << "  [Linux Button] rendered" << endl; }
    void click() const override { cout << "  [Linux Button] clicked!" << endl; }
};

// Factory
class ButtonFactory {
public:
    static unique_ptr<Button> create(const string& os) {
        if (os == "windows") return make_unique<WindowsButton>();
        if (os == "mac")     return make_unique<MacButton>();
        if (os == "linux")   return make_unique<LinuxButton>();
        throw invalid_argument("Unknown OS: " + os);
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// 3. OBSERVER — Event system (Publisher-Subscriber)
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Khi nào dùng: Event handling, UI updates, pub/sub messaging
 */

// Observer interface
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onNotify(const string& event, const string& data) = 0;
};

// Subject (Publisher)
class EventEmitter {
    unordered_map<string, vector<IObserver*>> listeners;

public:
    void on(const string& event, IObserver* observer) {
        listeners[event].push_back(observer);
    }

    void off(const string& event, IObserver* observer) {
        auto& vec = listeners[event];
        vec.erase(remove(vec.begin(), vec.end(), observer), vec.end());
    }

    void emit(const string& event, const string& data = "") {
        if (listeners.count(event)) {
            for (auto* obs : listeners[event]) {
                obs->onNotify(event, data);
            }
        }
    }
};

// Concrete observers
class ConsoleLogger : public IObserver {
public:
    void onNotify(const string& event, const string& data) override {
        cout << "  [Console] Event: " << event << " | Data: " << data << endl;
    }
};

class EmailNotifier : public IObserver {
public:
    void onNotify(const string& event, const string& data) override {
        cout << "  [Email] Sending alert for: " << event << " (" << data << ")" << endl;
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// 4. STRATEGY — Thay đổi thuật toán lúc runtime
// ═══════════════════════════════════════════════════════════════════════════
/*
 * Khi nào dùng: Sorting strategies, payment methods, compression algorithms
 */

// Strategy interface
class SortStrategy {
public:
    virtual ~SortStrategy() = default;
    virtual void sort(vector<int>& data) const = 0;
    virtual string name() const = 0;
};

class BubbleSort : public SortStrategy {
public:
    void sort(vector<int>& data) const override {
        for (size_t i = 0; i < data.size(); i++)
            for (size_t j = 0; j < data.size()-1-i; j++)
                if (data[j] > data[j+1]) swap(data[j], data[j+1]);
    }
    string name() const override { return "BubbleSort"; }
};

class SelectionSort : public SortStrategy {
public:
    void sort(vector<int>& data) const override {
        for (size_t i = 0; i < data.size(); i++) {
            size_t min_idx = i;
            for (size_t j = i+1; j < data.size(); j++)
                if (data[j] < data[min_idx]) min_idx = j;
            swap(data[i], data[min_idx]);
        }
    }
    string name() const override { return "SelectionSort"; }
};

// Context — sử dụng strategy
class Sorter {
    unique_ptr<SortStrategy> strategy;

public:
    void setStrategy(unique_ptr<SortStrategy> s) {
        strategy = move(s);
    }

    void sort(vector<int>& data) const {
        if (!strategy) throw runtime_error("No strategy set!");
        cout << "  Sorting with " << strategy->name() << ": ";
        strategy->sort(data);
        for (int x : data) cout << x << " ";
        cout << endl;
    }
};

// ═══════════════════════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════════════════════
int main() {
    cout << "=== DESIGN PATTERNS ===" << endl << endl;

    // ─── 1. Singleton ────────────────────────────────────────────────────
    cout << "--- 1. SINGLETON ---" << endl;
    Logger::getInstance().log("App started");
    Logger::getInstance().log("User logged in");
    Logger::getInstance().log("Processing data...");
    Logger::getInstance().printAll();

    // ─── 2. Factory ──────────────────────────────────────────────────────
    cout << endl << "--- 2. FACTORY ---" << endl;
    vector<string> platforms = {"windows", "mac", "linux"};
    for (const auto& os : platforms) {
        auto btn = ButtonFactory::create(os);
        btn->render();
        btn->click();
    }

    // ─── 3. Observer ─────────────────────────────────────────────────────
    cout << endl << "--- 3. OBSERVER ---" << endl;
    EventEmitter server;
    ConsoleLogger console;
    EmailNotifier email;

    server.on("error", &console);
    server.on("error", &email);
    server.on("info", &console);

    server.emit("info", "Server started on port 8080");
    server.emit("error", "Database connection failed!");

    server.off("error", &email);  // Hủy đăng ký email
    server.emit("error", "Retry failed — only console");

    // ─── 4. Strategy ─────────────────────────────────────────────────────
    cout << endl << "--- 4. STRATEGY ---" << endl;
    vector<int> data1 = {5, 2, 8, 1, 9};
    vector<int> data2 = data1;

    Sorter sorter;

    sorter.setStrategy(make_unique<BubbleSort>());
    sorter.sort(data1);

    sorter.setStrategy(make_unique<SelectionSort>());
    sorter.sort(data2);

    cout << endl << "=== KET THUC ===" << endl;
    return 0;
}
