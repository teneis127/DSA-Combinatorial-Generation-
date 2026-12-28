// knapsack_gray.cpp - Ung dung thuc te (yeu cau 5): chon tap con toi uu bang cach duyet MOI tap con
//
// Bai toan: co n mon hang, moi mon co khoi luong va gia tri; chon tap con co tong khoi luong
// khong vuot suc chua va tong gia tri lon nhat (cai tui 0/1). Day cung la cau truc cua bai toan
// "chon tap dac trung (feature subset) tot nhat": duyet het 2^n tap con, cham diem tung tap.
//
// Hai cach duyet, CUNG liet ke dung 2^n tap con:
//   - Gray:   dung GraySubsets; moi buoc chi them hoac bot DUNG 1 mon nen cap nhat tong trong O(1).
//   - Naive:  dem mat na 0..2^n-1 va tinh lai tong tu dau moi tap con (O(so mon trong tap)).
// Do: voi mot ngan sach thoi gian co dinh, moi cach duyet xong duoc toi n lon nhat la bao nhieu.
// Dong thoi doi chieu ket qua toi uu voi quy hoach dong (DP) de chac chan duyet dung.
//
// Bien dich: g++ -std=c++20 -O2 -Iinclude app/knapsack_gray.cpp -o knapsack_gray.exe
// Chay:      .\knapsack_gray.exe [ngan_sach_giay=2] [thu_muc_ket_qua=results] [n_toi_da=40]
#include <algorithm>
#include <bit>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "combgen.hpp"

using namespace combgen;
using clock_t_ = std::chrono::steady_clock;

struct Run {
    bool done = false;
    double seconds = 0;
    std::uint64_t visited = 0;
    int best_value = 0;
    std::uint64_t best_mask = 0;
};

static double since(clock_t_::time_point t0) { return std::chrono::duration<double>(clock_t_::now() - t0).count(); }

// Du lieu gia lap co dinh (khong phu thuoc may): splitmix64 voi hat giong 12345
static std::uint64_t splitmix(std::uint64_t& x) {
    std::uint64_t z = (x += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

static Run run_gray(int n, const std::vector<int>& W, const std::vector<int>& V, int cap, double budget) {
    Run r;
    auto t0 = clock_t_::now();
    GraySubsets g(n);
    int w = 0, v = 0;
    g.next();  // tap rong
    r.visited = 1;
    r.best_value = 0;  // tap rong luon hop le
    while (g.next()) {
        int b = g.flipped_bit();
        if ((g.current() >> b) & 1ULL) {
            w += W[b];
            v += V[b];
        } else {
            w -= W[b];
            v -= V[b];
        }
        if (w <= cap && v > r.best_value) {
            r.best_value = v;
            r.best_mask = g.current();
        }
        if ((++r.visited & 0xFFFFF) == 0 && since(t0) > budget) {
            r.seconds = since(t0);
            return r;  // het ngan sach, chua duyet xong
        }
    }
    r.done = true;
    r.seconds = since(t0);
    return r;
}

static Run run_naive(int n, const std::vector<int>& W, const std::vector<int>& V, int cap, double budget) {
    Run r;
    auto t0 = clock_t_::now();
    const std::uint64_t total = 1ULL << n;
    for (std::uint64_t mask = 0; mask < total; ++mask) {
        int w = 0, v = 0;
        for (std::uint64_t m = mask; m; m &= m - 1) {  // tinh lai tong tu dau
            int b = std::countr_zero(m);
            w += W[b];
            v += V[b];
        }
        if (w <= cap && v > r.best_value) {
            r.best_value = v;
            r.best_mask = mask;
        }
        if ((++r.visited & 0xFFFFF) == 0 && since(t0) > budget) {
            r.seconds = since(t0);
            return r;
        }
    }
    r.done = true;
    r.seconds = since(t0);
    return r;
}

// Quy hoach dong cai tui 0/1 (dap an chuan de doi chieu)
static int dp_best(int n, const std::vector<int>& W, const std::vector<int>& V, int cap) {
    std::vector<int> dp(cap + 1, 0);
    for (int i = 0; i < n; ++i)
        for (int c = cap; c >= W[i]; --c) dp[c] = std::max(dp[c], dp[c - W[i]] + V[i]);
    return dp[cap];
}

int main(int argc, char** argv) {
    double budget = argc >= 2 ? std::atof(argv[1]) : 2.0;
    std::string dir = argc >= 3 ? argv[2] : "results";
    int nmax = argc >= 4 ? std::atoi(argv[3]) : 40;
    if (budget <= 0 || nmax < 10 || nmax > 62) {
        std::cerr << "Cach dung: " << argv[0] << " [ngan_sach_giay > 0] [thu_muc] [n_toi_da 10..62]\n";
        return 1;
    }
    std::filesystem::create_directories(dir);

    // 62 mon hang co dinh: khoi luong va gia tri trong [1, 100]
    std::vector<int> W(62), V(62);
    std::uint64_t seed = 12345;
    for (int i = 0; i < 62; ++i) {
        W[i] = 1 + static_cast<int>(splitmix(seed) % 100);
        V[i] = 1 + static_cast<int>(splitmix(seed) % 100);
    }

    std::ofstream csv(dir + "/application.csv");
    csv << "n,method,done,seconds,subsets_visited,subsets_per_second,best_value\n";
    std::cout << "Ngan sach moi lan chay: " << budget << " giay. Cac mon hang giong nhau o moi lan chay (hat 12345).\n\n"
              << std::setw(4) << "n" << std::setw(8) << "cach" << std::setw(8) << "xong?" << std::setw(11) << "giay"
              << std::setw(16) << "tap con/giay" << std::setw(12) << "gia tri" << std::setw(10) << "DP" << "\n";

    int last_gray = 0, last_naive = 0;
    double t_gray_at[63] = {0}, t_naive_at[63] = {0};
    bool gray_alive = true, naive_alive = true, all_match = true;
    for (int n = 20; n <= nmax && (gray_alive || naive_alive); ++n) {
        int sum_w = 0;
        for (int i = 0; i < n; ++i) sum_w += W[i];
        int cap = sum_w / 2;
        int dp = dp_best(n, W, V, cap);
        for (int pass = 0; pass < 2; ++pass) {
            bool is_gray = (pass == 0);
            if (is_gray ? !gray_alive : !naive_alive) continue;
            Run r = is_gray ? run_gray(n, W, V, cap, budget) : run_naive(n, W, V, cap, budget);
            double rate = r.seconds > 0 ? r.visited / r.seconds : 0;
            std::cout << std::setw(4) << n << std::setw(8) << (is_gray ? "Gray" : "Naive") << std::setw(8)
                      << (r.done ? "xong" : "chua") << std::fixed << std::setprecision(3) << std::setw(11) << r.seconds
                      << std::setprecision(0) << std::setw(16) << rate << std::setw(12);
            if (r.done) {
                std::cout << r.best_value << std::setw(10) << dp << (r.best_value == dp ? "  khop" : "  SAI") << "\n";
                if (r.best_value != dp) all_match = false;
            } else {
                std::cout << "-" << std::setw(10) << dp << "  (duyet duoc "
                          << std::setprecision(1) << 100.0 * r.visited / static_cast<double>(1ULL << n) << " %)\n";
            }
            csv << n << ',' << (is_gray ? "Gray" : "Naive") << ',' << (r.done ? 1 : 0) << ',' << r.seconds << ',' << r.visited
                << ',' << rate << ',' << (r.done ? r.best_value : -1) << '\n';
            if (r.done) {
                (is_gray ? last_gray : last_naive) = n;
                (is_gray ? t_gray_at : t_naive_at)[n] = r.seconds;
            } else {
                (is_gray ? gray_alive : naive_alive) = false;
            }
        }
    }

    std::cout << "\nN lon nhat duyet XONG trong " << budget << " giay:  Gray = " << last_gray << ",  Naive = " << last_naive << "\n";
    int common = std::min(last_gray, last_naive);
    if (common >= 20 && t_gray_at[common] > 0)
        std::cout << "Tai n = " << common << " (n lon nhat ca hai cach deu xong): Gray nhanh gap " << std::fixed
                  << std::setprecision(1) << t_naive_at[common] / t_gray_at[common] << " lan so voi Naive\n";
    std::cout << (all_match ? "Moi ket qua duyet xong deu KHOP quy hoach dong.\n" : "CO KET QUA KHONG KHOP quy hoach dong!\n");
    std::cerr << "Da ghi " << dir << "/application.csv\n";
    return all_match ? 0 : 2;
}