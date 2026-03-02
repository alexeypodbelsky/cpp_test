#include <absl/strings/str_cat.h>
#include <boost/algorithm/string.hpp>
#include <memory>
#include <new>
#include <openssl/sha.h>
#include <range/v3/all.hpp>
#include <sqlite3.h>
#include <stdexec/execution.hpp>

#include <array>
#include <flat_set>
#include <iostream>
#include <print>
#include <string>
#include <vector>

#include <cstdlib>
#include <jemalloc/jemalloc.h>

#include <config_data.h>

namespace rs = std::ranges;
namespace vs = std::views;

static std::size_t numAllocs{0};
static std::size_t numDeallocs{0};
static std::size_t numArrayAllocs{0};
static std::size_t numArrayDeallocs{0};

struct HeavyObject {
    int32_t data[1000];
};

// ===== Ваш код здесь =====

//
// Функции, не вызывающие утечки памяти
//

void ProperArrayManagement() {
    HeavyObject *h_obj_array = new HeavyObject[5];
    delete[] h_obj_array;
}

void ProperMemoryManagement() {
    HeavyObject *h_obj = new HeavyObject{};
    delete h_obj;
}

void *operator new(std::size_t sz) {
    void *ptr = malloc(sz);

    if (!ptr || sz == 0) {
        throw std::bad_alloc();
    }

    ++numAllocs;
    return ptr;
}

void operator delete(void *ptr) noexcept {
    ++numDeallocs;
    free(ptr);
}

void operator delete(void *ptr, std::size_t sz) noexcept {
    ++numDeallocs;
    free(ptr);
}

void *operator new[](std::size_t sz) {
    void *ptr = malloc(sz);

    if (!ptr || sz == 0) {
        throw std::bad_alloc();
    }

    ++numArrayAllocs;
    return ptr;
}

void operator delete[](void *ptr) noexcept {
    ++numArrayDeallocs;
    free(ptr);
}

void operator delete[](void *ptr, std::size_t sz) noexcept {
    ++numArrayDeallocs;
    free(ptr);
}

// =========================

//
// Функции утечки памяти
//
void LeakArrayMemory() { new HeavyObject[10]; }
void LeakSomeMemory() { new HeavyObject{}; }

//
// Функции для теста 2
//
void CatchMeIfYouCanRecursively(unsigned int depth) {
    if (depth <= 0)
        return;

    HeavyObject *obj = new HeavyObject{};

    HeavyObject *temp = new HeavyObject{};

    if (depth % 2 == 0) {
        ProperMemoryManagement();
    }

    if (depth % 3 == 0) {
        LeakSomeMemory();
    }

    if (depth % 7 == 0) {
        ProperArrayManagement();
    }

    if (depth % 11 == 0) {
        LeakArrayMemory();
    }

    CatchMeIfYouCanRecursively(depth - 1);
    delete obj;
}

//
// Функции для теста 1
//
void MemoryLeaksWithFor(HeavyObject *templateObject) {
    HeavyObject *array1 = new HeavyObject[10];

    for (std::size_t sz = 0; sz < 10; ++sz) {
        HeavyObject *array2 = new HeavyObject[10];
        LeakSomeMemory();
        ProperMemoryManagement();
        delete[] array2;
    }

    delete templateObject;
    delete[] array1;
}

void CatchMeIfYouCan() {
    HeavyObject *obj = new HeavyObject{};

    ProperMemoryManagement();

    MemoryLeaksWithFor(obj);
}

int main() {

    // Простая утечка памяти
    for (std::size_t sz = 0; sz < 100; ++sz) {
        LeakSomeMemory();
    }

    // Несколько вложенных функций с циклом
    CatchMeIfYouCan();

    // Несколько вложенных функций с рекурсией
    CatchMeIfYouCanRecursively(42);

    std::print("Number of allocations:   {}\n"
               "Number of deallocations: {}\n"
               "Number of array allocations:   {}\n"
               "Number of array deallocations: {}\n\n"
               "Number of leaks in total: {}\n\n",
               numAllocs, numDeallocs, numArrayAllocs, numArrayDeallocs,
               numAllocs - numDeallocs + numArrayAllocs - numArrayDeallocs);

    std::print("Jemalloc approx. number of leaks:   {}\n", 0);

    std::unique_ptr<ConfigData> config_data = std::make_unique<ConfigData>(ConfigData(11));
    std::print("Config data log level = {}\n", config_data->logLevel());

    // std::cout << "My first app\n";

    // std::println("\n\n#################### Test C++23 ####################");
    // if (__cplusplus == 202302L)
    //     std::println("Hello, C++23!");

    // std::flat_set<int> fs;
    // fs.emplace(1);

    // std::println("\n\n#################### Test Abseil ####################");
    // std::string a = "Hello", b = "Abseil";
    // std::println("Abseil str_cat: {}", absl::StrCat(a, " ", b, "!"));

    // std::println("\n\n#################### Test Boost ####################");
    // std::string text = "Boost Library Test";
    // boost::to_upper(text);
    // std::println("Boost to_upper: {}", text);

    // std::println("\n\n#################### Test OpenSSL ####################");
    // std::array<unsigned char, 12> data = {'O', 'p', 'e', 'n', 'S', 'S', 'L', ' ', 'T', 'e', 's', 't'};
    // std::array<unsigned char, SHA256_DIGEST_LENGTH> hash{};
    // SHA256(data.data(), data.size(), hash.data());
    // std::println("OpenSSL SHA256: 0x{}",
    //              vs::join(hash | vs::transform([](auto byte) { return std::format("{:02x}", byte); })) |
    //                  rs::to<std::string>());

    // std::println("\n\n#################### Test SQLite3 ####################");
    // sqlite3 *db;
    // if (sqlite3_open(":memory:", &db) == SQLITE_OK) {
    //     std::println("SQLite3 in-memory DB opened successfully.");
    //     sqlite3_close(db);
    // } else {
    //     std::println("SQLite3 failed to open DB.");
    // }

    // std::println("\n\n#################### Test range-v3 ####################");
    // std::vector<int> nums = {1, 2, 3, 4, 5};
    // // Using sliding — not in std::ranges
    // auto windows = nums | ranges::views::sliding(3);
    // for (auto window : windows) {
    //     std::print("Window: ");
    //     for (int n : window)
    //         std::print("{} ", n);
    //     std::println("");
    // }

    // std::println("\n\n#################### Test stdexec ####################");
    // auto [sender_res] = stdexec::sync_wait(stdexec::just(42)).value();
    // std::println("Sender model execution resuls: {}", sender_res);

    // std::println("\n\nAll libraries appear functional. Enjoy!\n");
    return 0;
}
