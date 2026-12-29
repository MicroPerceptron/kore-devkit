/* SPDX-License-Identifier: MIT */
/* The C++20 standard library on Kore, one check per facility.
 *
 * See docs/hosted-cpp.md for build instructions.
 * Ends with status 0 when every check held. */
#include <algorithm>
#include <any>
#include <array>
#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <coroutine>
#include <csetjmp>
#include <format>
#include <functional>
#include <future>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <numbers>
#include <optional>
#include <random>
#include <ranges>
#include <regex>
#include <semaphore>
#include <shared_mutex>
#include <span>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <variant>
#include <vector>

using namespace std::chrono_literals;

namespace {

int failures = 0;

void check(bool held, const char *what) {
    std::cout << (held ? "ok    " : "FAIL  ") << what << '\n';
    failures += !held;
}

/* Built before main, and long enough to need the heap. */
const std::string global_text = "a global string longer than the small-string buffer";
const std::vector<int> global_numbers = {3, 1, 2};

struct AtExit {
    ~AtExit() { std::cout << "ok    static destructor\n" << std::flush; }
} at_exit;

struct alignas(64) Wide {
    float lanes[16];
};

struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
};
struct Square final : Shape {
    explicit Square(double s) : side(s) {}
    double area() const override { return side * side; }
    double side;
};
struct Circle final : Shape {
    double area() const override { return std::numbers::pi; }
};

struct Generator {
    struct promise_type {
        int value = 0;
        Generator get_return_object() { return {std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int v) { value = v; return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> handle;
    ~Generator() { handle.destroy(); }
};
Generator count_to(int limit) {
    for (int i = 1; i <= limit; ++i)
        co_yield i;
}

void language() {
    check(global_text.size() == 51 && global_numbers.size() == 3, "globals built before main");
    std::unique_ptr<Shape> shape = std::make_unique<Square>(3.0);
    check(shape->area() == 9.0, "virtual calls");
#if __has_feature(cxx_rtti)
    check(dynamic_cast<Square *>(shape.get()) && !dynamic_cast<Circle *>(shape.get()), "dynamic_cast");
#endif
    int sum = 0;
    for (auto g = count_to(4); g.handle.resume(), !g.handle.done();)
        sum += g.handle.promise().value;
    check(sum == 10, "coroutines");
}

void containers() {
    std::map<std::string, int> ordered = {{"b", 2}, {"a", 1}};
    std::unordered_map<int, std::string> hashed;
    for (int i = 0; i < 1000; ++i)
        hashed.emplace(i, std::to_string(i));
    check(ordered.begin()->first == "a" && hashed.at(777) == "777", "map and unordered_map");

    auto squares = std::views::iota(1, 6) | std::views::transform([](int x) { return x * x; });
    check(std::ranges::equal(squares, std::array{1, 4, 9, 16, 25}), "ranges");
    std::vector<int> v = global_numbers;
    std::ranges::sort(v, std::greater{});
    check(std::span(v).front() == 3, "sort and span");

    auto wide = std::make_unique<std::array<Wide, 3>>();
    check(reinterpret_cast<std::uintptr_t>(wide.get()) % 64 == 0, "over-aligned allocation");

    std::variant<int, std::string> either = "text";
    std::optional<int> none;
    std::any anything = 5L;
    std::function<int(int)> twice = [n = 2](int x) { return n * x; };
    check(std::get<std::string>(either) == "text" && none.value_or(7) == 7 && std::any_cast<long>(anything) == 5 &&
              twice(21) == 42,
          "variant, optional, any and function");
}

void text() {
    std::ostringstream out;
    out << std::hex << std::setw(6) << std::setfill('0') << 0xbeef << ' ' << std::dec << 1.5 << ' ' << 2.25L << ' '
        << true;
    check(out.str() == "00beef 1.5 2.25 1", "string streams");
    int number = 0;
    double real = 0;
    std::string word;
    std::istringstream("42 -2.5e3 word") >> number >> real >> word;
    check(number == 42 && real == -2500 && word == "word", "stream input");
    check(std::format("{:>5}|{:08.3f}|{:#x}|{}", "ab", 3.14159, 255, 0.1) == "   ab|0003.142|0xff|0.1", "format");
    int parsed = 0;
    const char digits[] = "1234x";
    const auto [end, error] = std::from_chars(digits, digits + 5, parsed);
    check(parsed == 1234 && *end == 'x' && error == std::errc(), "from_chars");
    std::smatch match;
    const std::string line = "kore 0.12 ready";
    check(std::regex_search(line, match, std::regex(R"((\d+)\.(\d+))")) && match[2] == "12", "regex");
    check(std::make_error_code(std::errc::timed_out).value() == 110, "error codes");
    const std::time_t leap = 1709210096; /* 2024-02-29 12:34:56 UTC */
    std::tm parts{};
    gmtime_r(&leap, &parts);
    std::ostringstream date;
    date << std::put_time(&parts, "%a %F %T week %V day %j");
    check(date.str() == "Thu 2024-02-29 12:34:56 week 09 day 060" && mktime(&parts) == leap, "calendar time");
}

void clocks() {
    const auto start = std::chrono::steady_clock::now();
    std::this_thread::sleep_for(20ms);
    const auto slept = std::chrono::steady_clock::now() - start;
    check(slept >= 20ms && slept < 2s, "steady_clock and sleep_for");
    std::cout << "      wall clock " << std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()) << '\n';
    std::random_device device;
    check(device() != device() || device() != device(), "random_device");
}

struct ThreadExit {
    std::atomic<int> *count = nullptr;
    ~ThreadExit() { if (count) ++*count; }
};
thread_local ThreadExit thread_exit;

void threads() {
    std::mutex mutex;
    long total = 0;
    std::atomic<int> exits = 0;
    {
        std::vector<std::jthread> pool;
        for (int t = 0; t < 4; ++t)
            pool.emplace_back([&] {
                thread_exit.count = &exits;
                for (int i = 0; i < 10000; ++i) {
                    std::lock_guard hold(mutex);
                    ++total;
                }
            });
    }
    check(total == 40000 && exits == 4, "threads, mutex and thread_local destructors");

    std::condition_variable changed;
    bool ready = false;
    {
        std::unique_lock hold(mutex);
        const auto start = std::chrono::steady_clock::now();
        const bool late = !changed.wait_for(hold, 30ms, [&] { return ready; });
        check(late && std::chrono::steady_clock::now() - start >= 30ms, "condition_variable timeout");
    }
    std::jthread setter([&] {
        std::this_thread::sleep_for(5ms);
        std::lock_guard hold(mutex);
        ready = true;
        changed.notify_all();
    });
    {
        std::unique_lock hold(mutex);
        check(changed.wait_for(hold, 10s, [&] { return ready; }), "condition_variable notify");
    }

    std::atomic<int> stage = 0;
    std::jthread waker([&] {
        std::this_thread::sleep_for(5ms);
        stage = 1;
        stage.notify_all();
    });
    stage.wait(0);
    check(stage == 1, "atomic wait");

    std::counting_semaphore<4> permits(0);
    check(!permits.try_acquire_for(10ms), "semaphore timeout");
    std::jthread poster([&] { permits.release(); });
    check(permits.try_acquire_for(10s), "semaphore release");

    auto answer = std::async(std::launch::async, [] { return 42; });
    check(answer.get() == 42, "async and future");

    std::recursive_mutex nested;
    std::scoped_lock outer(nested);
    const bool again = nested.try_lock();
    if (again)
        nested.unlock();
    bool other = true;
    std::thread([&] { other = nested.try_lock(); }).join();
    check(again && !other, "recursive_mutex");

    std::shared_mutex shared;
    std::shared_lock first(shared), second(shared);
    check(!shared.try_lock(), "shared_mutex");

    std::once_flag once;
    int calls = 0;
    for (int i = 0; i < 3; ++i)
        std::call_once(once, [&] { ++calls; });
    check(calls == 1, "call_once");

    static std::atomic<int> built = 0;
    auto local = [] { static int value = (std::this_thread::sleep_for(2ms), ++built); return value; };
    {
        std::vector<std::jthread> pool;
        for (int t = 0; t < 4; ++t)
            pool.emplace_back([&] { local(); });
    }
    check(built == 1, "one construction of a static local");
}

// Each frame overwrites every register its caller expects back.
[[gnu::noinline]] void leave(std::jmp_buf& back, int depth, int value) {
    asm volatile("xor %%ebx, %%ebx; xor %%r12d, %%r12d; xor %%r13d, %%r13d; xor %%r14d, %%r14d; xor %%r15d, %%r15d"
                 ::: "rbx", "r12", "r13", "r14", "r15");
    if (depth == 0)
        std::longjmp(back, value);
    leave(back, depth - 1, value);
    asm volatile("");
}

// Six values live across the jump, more than one of them in a register.
[[gnu::noinline]] bool jump_and_return(int value, int expected) {
    std::jmp_buf back;
    long kept[6];
    for (int i = 0; i < 6; ++i)
        asm volatile("" : "=r"(kept[i]) : "0"(1000L * value + i));
    const long a = kept[0], b = kept[1], c = kept[2], d = kept[3], e = kept[4], f = kept[5];
    const int got = setjmp(back);
    if (got == 0)
        leave(back, 200, value);
    return got == expected && a + b + c + d + e + f == 6000L * value + 15;
}

void jumps() {
    check(jump_and_return(7, 7) && jump_and_return(-1, -1), "longjmp");
    check(jump_and_return(0, 1), "longjmp with 0 returns 1");
    bool held = true;
    std::thread([&] {
        for (int i = 1; i <= 1000; ++i)
            held = held && jump_and_return(i, i);
    }).join();
    check(held, "longjmp on another thread");
}

} // namespace

int main() {
    language();
    containers();
    text();
    clocks();
    threads();
    jumps();
    std::cout << (failures ? "C++20: FAILED " : "C++20: all checks held ") << failures << std::endl;
    return failures != 0;
}
