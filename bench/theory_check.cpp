// theory_check.cpp - Doi chieu cong thuc ly thuyet voi so phep toan DO DUOC (tuan 3)
//
// Y tuong: chi phi cua to hop va hoan vi (Algorithm L) co the tinh DUNG bang cong thuc.
// Chuong trinh chay het cac bo sinh voi bo dem chi tiet, roi so sanh tung bo dem voi cong thuc.
// Neu hai ben bang nhau tung don vi thi bang chung ve phan tich do phuc tap rat chac chan.
//
// Bien dich (khong can co -DCOMBGEN_STATS, file tu bat bo dem):
//   g++ -std=c++20 -O2 -Iinclude bench/theory_check.cpp -o theory_check.exe
// Chay:  .\theory_check.exe results    -> in ra man hinh va ghi results/theory_check.txt
// Tu dong bat bo dem chi tiet: khong can them co -DCOMBGEN_STATS khi bien dich
// (phai dat TRUOC khi #include "combgen.hpp")
#ifndef COMBGEN_STATS
#define COMBGEN_STATS
#endif

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "combgen.hpp"
#include "verify.hpp"  // binom(), factorial()

using namespace combgen;
using u64 = std::uint64_t;

static bool g_ok = true;

static std::string verdict(u64 measured, u64 predicted) {
    bool ok = (measured == predicted);
    g_ok = g_ok && ok;
    return ok ? "OK" : "SAI";
}

// ---------------------------------------------------------------------------
// To hop: moi lan next(), goi t = so vi tri o CUOI da dat gia tri toi da.
//   quet i: t buoc, tang c[i]: 1 buoc, dien lai phan duoi: t buoc  => chi phi 2t + 1.
//   P(t >= m) = C(n-m, k-m) / C(n,k)  =>  tong cac t = C(n, k-1).
// Ket qua (tinh theo tong, tinh ca lan goi cuoi cung that bai):
//   comb_scan = C(n,k-1),  comb_inc = C(n,k) - 1,  comb_fill = C(n,k-1) - k
//   trung binh moi phan tu = 1 + 2k/(n-k+1) - (k+1)/C(n,k)
// ---------------------------------------------------------------------------
static void check_comb(std::ostream& out, int n, int k) {
    LexCombinations g(n, k);
    while (g.next()) {
    }
    const Stats& s = g.stats();
    u64 cnk = binom(n, k), cnk1 = binom(n, k - 1);
    u64 p_scan = cnk1, p_inc = cnk - 1, p_fill = cnk1 - static_cast<u64>(k);
    double avg_measured = static_cast<double>(s.steps) / static_cast<double>(s.items);
    double avg_formula = 1.0 + 2.0 * k / (n - k + 1) - static_cast<double>(k + 1) / static_cast<double>(cnk);
    std::string v1 = verdict(s.comb_scan, p_scan), v2 = verdict(s.comb_inc, p_inc), v3 = verdict(s.comb_fill, p_fill);
    out << std::setw(3) << n << std::setw(4) << k << std::setw(12) << s.items << std::setw(14) << s.comb_scan << std::setw(14)
        << p_scan << std::setw(5) << v1 << std::setw(12) << s.comb_inc << std::setw(5) << v2 << std::setw(12) << s.comb_fill
        << std::setw(5) << v3 << std::setw(11) << std::fixed << std::setprecision(5) << avg_measured << std::setw(11)
        << avg_formula << "\n";
}

// ---------------------------------------------------------------------------
// Hoan vi Algorithm L: goi s = do dai doan duoi khong tang dai nhat (s >= 1).
//   So hoan vi co do dai duoi dung bang s:  N_s = n!/s! - n!/(s+1)!   (s < n),  N_n = 1.
//   scan_j = s - 1;  scan_l = r, r deu tren {0..s-1} nen tong = N_s (s-1)/2;
//   swaps_jl = 1 moi buoc;  swaps_rev = floor(s/2).
// ---------------------------------------------------------------------------
static void check_perm(std::ostream& out, int n) {
    Permutations g(n);
    while (g.next()) {
    }
    const Stats& s = g.stats();
    u64 nf = factorial(n);
    u64 p_scan_j = 0, p_scan_l = 0, p_rev = 0;
    for (int len = 1; len <= n; ++len) {
        u64 cnt = (len < n) ? factorial(n) / factorial(len) - factorial(n) / factorial(len + 1) : 1;
        p_scan_j += cnt * static_cast<u64>(len - 1);
        if (len < n) {
            p_scan_l += cnt * static_cast<u64>(len - 1) / 2;
            p_rev += cnt * static_cast<u64>(len / 2);
        }
    }
    u64 p_jl = nf - 1;
    std::string v1 = verdict(s.scan_j, p_scan_j), v2 = verdict(s.scan_l, p_scan_l), v3 = verdict(s.swaps_jl, p_jl),
                v4 = verdict(s.swaps_rev, p_rev);
    out << std::setw(3) << n << std::setw(11) << s.items << std::setw(12) << s.scan_j << std::setw(12) << p_scan_j << std::setw(5)
        << v1 << std::setw(12) << s.scan_l << std::setw(12) << p_scan_l << std::setw(5) << v2 << std::setw(11) << s.swaps_jl
        << std::setw(5) << v3 << std::setw(11) << s.swaps_rev << std::setw(12) << p_rev << std::setw(5) << v4 << "\n";
}

int main(int argc, char** argv) {
    std::string dir = argc >= 2 ? argv[1] : "results";
    std::filesystem::create_directories(dir);
    std::ostringstream out;

    out << "=== TO HOP (LexCombinations): so do duoc vs cong thuc ===\n"
        << "  n   k       items     scan(do)   scan(c.thuc)    inc(do)  fill(do)    avg(do)  avg(c.thuc)\n"
        << "  (cot OK/SAI: so sanh tung bo dem voi cong thuc)\n";
    const std::vector<std::pair<int, int>> cases = {{4, 2},   {10, 5},  {24, 1},  {24, 6},  {24, 12}, {24, 18},
                                                    {24, 22}, {24, 23}, {25, 12}, {26, 13}, {30, 3},  {20, 19}};
    for (auto [n, k] : cases) check_comb(out, n, k);

    out << "\n=== HOAN VI (Algorithm L): so do duoc vs cong thuc (moi bo dem tach rieng) ===\n"
        << "  n      items      scan_j(do) scan_j(c.th)   ok     scan_l(do) scan_l(c.th)   ok   swaps_jl  ok   swaps_rev swaps_rev(c.th) ok\n";
    for (int n = 3; n <= 11; ++n) check_perm(out, n);

    // Ti le tung loai phep toan o n = 10 va gioi han ly thuyet cua trung binh
    {
        Permutations g(10);
        while (g.next()) {
        }
        const Stats& s = g.stats();
        double total = static_cast<double>(s.steps + s.swaps), items = static_cast<double>(s.items);
        out << "\n=== HOAN VI n = 10: ti le tung loai phep toan ===\n" << std::fixed << std::setprecision(4);
        out << "  tim j (scan_j)        : " << s.scan_j / items << " /phan tu  (" << 100.0 * s.scan_j / total << " %)\n";
        out << "  tim l (scan_l)        : " << s.scan_l / items << " /phan tu  (" << 100.0 * s.scan_l / total << " %)\n";
        out << "  doi a[j] voi a[l]     : " << s.swaps_jl / items << " /phan tu  (" << 100.0 * s.swaps_jl / total << " %)\n";
        out << "  dao doan duoi         : " << s.swaps_rev / items << " /phan tu  (" << 100.0 * s.swaps_rev / total << " %)\n";
        out << "  TONG                  : " << total / items << " /phan tu\n";
        double limit_j = std::exp(1.0) - 2.0, limit_l = limit_j / 2.0, limit_rev = std::cosh(1.0) - 1.0;
        out << "  Gioi han ly thuyet khi n lon: scan_j = e-2 = " << limit_j << ", scan_l = (e-2)/2 = " << limit_l
            << ", swaps_jl = 1, swaps_rev = cosh(1)-1 = " << limit_rev << "\n"
            << "  => trung binh tong -> 1.5(e-2) + cosh(1) = " << 1.5 * limit_j + std::cosh(1.0) << "\n";
    }

    out << "\n" << (g_ok ? "TAT CA KHOP CONG THUC (tung don vi)" : "CO CHO KHONG KHOP, kiem tra lai cong thuc hoac code") << "\n";

    std::cout << out.str();
    std::ofstream f(dir + "/theory_check.txt");
    f << out.str();
    std::cerr << "Da ghi " << dir << "/theory_check.txt\n";
    return g_ok ? 0 : 2;
}