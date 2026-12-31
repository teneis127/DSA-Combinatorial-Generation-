// compare_perm.cpp - So sanh thoi gian moi hoan vi: Algorithm L va plain changes (tuan 4)
//
// Hai bo sinh sinh cung n! hoan vi nhung theo hai cach khac nhau:
//   - Algorithm L: thu tu tu dien, moi buoc tim j, l roi dao duoi (khoang 2,62 phep toan, khong doi theo n)
//   - Plain changes (ban cai dat cua em): moi buoc doi dung 1 cap ke nhau, nhung quet ca mang (khoang n phep toan)
// Do thoi gian that (KHONG bat bo dem phep toan de khong lam nhieu so do).
//
// Bien dich: g++ -std=c++20 -O2 -Iinclude bench/compare_perm.cpp -o compare_perm.exe
// Chay:      .\compare_perm.exe results     -> in bang va ghi results/compare_perm.csv
#ifdef COMBGEN_STATS
#undef COMBGEN_STATS  // do thoi gian phai tat bo dem
#endif

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "combgen.hpp"

using namespace combgen;

static volatile std::uint64_t g_sink = 0;

template <class Gen>
static double ns_per_perm(Gen& g, std::uint64_t& items) {
    using clock = std::chrono::steady_clock;
    double best = 1e300;
    for (int rep = 0; rep < 5; ++rep) {  // lay lan nhanh nhat trong 5 lan
        g.reset();
        std::uint64_t cnt = 0, acc = 0;
        auto t0 = clock::now();
        while (g.next()) {
            ++cnt;
            acc += static_cast<std::uint64_t>(g.current()[0]);
        }
        auto t1 = clock::now();
        g_sink = acc;
        best = std::min(best, std::chrono::duration<double, std::nano>(t1 - t0).count() / static_cast<double>(cnt));
        items = cnt;
    }
    return best;
}

int main(int argc, char** argv) {
    std::string dir = argc >= 2 ? argv[1] : "results";
    std::filesystem::create_directories(dir);
    std::ofstream csv(dir + "/compare_perm.csv");
    csv << "n,items,algorithm_L_ns,plain_changes_ns,ratio_plain_over_L\n";
    std::cout << std::setw(3) << "n" << std::setw(12) << "so hoan vi" << std::setw(16) << "Algorithm L ns" << std::setw(18)
              << "Plain changes ns" << std::setw(16) << "ti so PC / L" << "\n";
    for (int n = 4; n <= 10; ++n) {
        Permutations a(n);
        PlainChanges b(n);
        std::uint64_t items = 0, items_b = 0;
        double ta = ns_per_perm(a, items), tb = ns_per_perm(b, items_b);
        if (items != items_b) {
            std::cerr << "Hai bo sinh cho so hoan vi khac nhau o n = " << n << "!\n";
            return 2;
        }
        std::cout << std::setw(3) << n << std::setw(12) << items << std::fixed << std::setprecision(2) << std::setw(16) << ta
                  << std::setw(18) << tb << std::setw(16) << tb / ta << "\n";
        csv << n << ',' << items << ',' << ta << ',' << tb << ',' << tb / ta << '\n';
    }
    std::cerr << "Da ghi " << dir << "/compare_perm.csv\n";
    return 0;
}