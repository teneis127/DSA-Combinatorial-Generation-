// bench.cpp - Do chi phi moi phan tu cua 3 bo sinh, xuat ra file CSV (yeu cau 3 cua de tai)
//
// Bien dich 2 kieu tu CUNG MOT file nay:
//   g++ -std=c++20 -O2 -DCOMBGEN_STATS -Iinclude bench/bench.cpp -o bench_ops.exe   (dem so phep toan)
//   g++ -std=c++20 -O2 -Iinclude bench/bench.cpp -o bench_time.exe                  (do thoi gian sach)
// Chay: .\bench_ops.exe ops.csv     va     .\bench_time.exe time.csv
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>

#include "combgen.hpp"

using namespace combgen;

#ifdef COMBGEN_STATS
// ---------------- Che do DEM PHEP TOAN ----------------
static const char* kHeader = "family,n,k,items,steps,swaps,avg_ops_per_item,max_ops_one_item";

template <class Gen, class Use>
static void measure(std::ostream& out, const std::string& family, int n, int k, Gen& g, Use) {
    g.reset();
    std::uint64_t last = 0, max_one = 0;
    while (g.next()) {
        const Stats& s = g.stats();
        std::uint64_t total = s.steps + s.swaps;
        max_one = std::max(max_one, total - last);  // chi phi RIENG cua phan tu vua sinh
        last = total;
    }
    const Stats& s = g.stats();
    double avg = static_cast<double>(s.steps + s.swaps) / static_cast<double>(s.items);
    out << family << ',' << n << ',' << k << ',' << s.items << ',' << s.steps << ',' << s.swaps << ',' << avg << ','
        << max_one << '\n';
}
#else
// ---------------- Che do DO THOI GIAN ----------------
static const char* kHeader = "family,n,k,items,ns_per_item";
static volatile std::uint64_t g_sink = 0;  // chong trinh bien dich xoa mat vong lap do

template <class Gen, class Use>
static void measure(std::ostream& out, const std::string& family, int n, int k, Gen& g, Use use) {
    using clock = std::chrono::steady_clock;
    double best = 1e300;  // lay lan chay NHANH NHAT trong cac lan lap (it bi nhieu nhat)
    std::uint64_t items = 0;
    for (int rep = 0; rep < 5; ++rep) {
        g.reset();
        std::uint64_t cnt = 0, acc = 0;
        auto t0 = clock::now();
        while (g.next()) {
            ++cnt;
            acc += use(g);
        }
        auto t1 = clock::now();
        g_sink = acc;
        double ns = std::chrono::duration<double, std::nano>(t1 - t0).count() / static_cast<double>(cnt);
        best = std::min(best, ns);
        items = cnt;
    }
    out << family << ',' << n << ',' << k << ',' << items << ',' << best << '\n';
}
#endif

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Cach dung: " << argv[0] << " ten_file.csv\n";
        return 1;
    }
    std::ofstream out(argv[1]);
    if (!out) {
        std::cerr << "Khong mo duoc file " << argv[1] << "\n";
        return 1;
    }
    out << kHeader << '\n';

    auto use_vec = [](auto& g) { return static_cast<std::uint64_t>(g.current()[0]); };
    auto use_mask = [](auto& g) { return static_cast<std::uint64_t>(g.current()); };

    // 1) To hop: n co dinh = 24, quet k = 1..23
    std::cerr << "to hop (quet k)...\n";
    for (int k = 1; k <= 23; ++k) {
        LexCombinations g(24, k);
        measure(out, "comb_k_sweep", 24, k, g, use_vec);
    }
    // 2) To hop: k = n/2, quet n = 10, 12, ..., 26
    std::cerr << "to hop (quet n)...\n";
    for (int n = 10; n <= 26; n += 2) {
        LexCombinations g(n, n / 2);
        measure(out, "comb_n_sweep", n, n / 2, g, use_vec);
    }
    // 3) Tap con Gray: n = 10, 14, 18, 22, 26
    std::cerr << "tap con Gray...\n";
    for (int n = 10; n <= 26; n += 4) {
        GraySubsets g(n);
        measure(out, "gray", n, 0, g, use_mask);
    }
    // 4) Hoan vi: n = 4..11
    std::cerr << "hoan vi...\n";
    for (int n = 4; n <= 11; ++n) {
        Permutations g(n);
        measure(out, "perm", n, 0, g, use_vec);
    }
    std::cerr << "xong, da ghi " << argv[1] << "\n";
    return 0;
}