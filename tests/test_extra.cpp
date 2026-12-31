// test_extra.cpp - Kiem thu phan nang cap cua tuan 4: xep hang/giai ma xep hang va plain changes
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include "combgen.hpp"
#include "ranking.hpp"
#include "verify.hpp"  // binom(), factorial()

using namespace combgen;
using u64 = std::uint64_t;

static int g_fail = 0, g_total = 0;
static void report(const std::string& name, bool ok, const std::string& detail = "") {
    ++g_total;
    if (!ok) ++g_fail;
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name;
    if (!detail.empty()) std::cout << "  (" << detail << ")";
    std::cout << "\n";
}

// Bo sinh ngau nhien nho gon de kiem tra cac chi so lon
static u64 g_seed = 88172645463325252ULL;
static u64 rnd() {
    g_seed ^= g_seed << 13;
    g_seed ^= g_seed >> 7;
    g_seed ^= g_seed << 17;
    return g_seed;
}

int main() {
    // ---- 1) Xep hang / giai ma xep hang khop dung thu tu cua bo sinh ----
    {
        u64 checked = 0;
        bool ok = true;
        for (int n = 0; n <= 12 && ok; ++n)
            for (int k = 0; k <= n && ok; ++k) {
                LexCombinations g(n, k);
                std::vector<int> u;
                u64 idx = 0;
                while (g.next()) {
                    u64 r = 0;
                    if (!unrank_comb(n, k, idx, u) || u != g.current() || !rank_comb(n, g.current(), r) || r != idx) ok = false;
                    ++idx;
                    ++checked;
                }
            }
        report("to hop: unrank va rank khop bo sinh, n<=12, moi k", ok, std::to_string(checked) + " phan tu");
    }
    {
        u64 checked = 0;
        bool ok = true;
        for (int n = 0; n <= 8 && ok; ++n) {
            Permutations g(n);
            std::vector<int> u;
            u64 idx = 0;
            while (g.next()) {
                u64 r = 0;
                if (!unrank_perm(n, idx, u) || u != g.current() || !rank_perm(g.current(), r) || r != idx) ok = false;
                ++idx;
                ++checked;
            }
        }
        report("hoan vi: unrank va rank khop Algorithm L, n<=8", ok, std::to_string(checked) + " phan tu");
    }
    {
        u64 checked = 0;
        bool ok = true;
        for (int n = 0; n <= 14 && ok; ++n) {
            GraySubsets g(n);
            u64 idx = 0;
            while (g.next()) {
                if (unrank_gray(idx) != g.current() || rank_gray(g.current()) != idx) ok = false;
                ++idx;
                ++checked;
            }
        }
        report("tap con Gray: unrank va rank khop bo sinh, n<=14", ok, std::to_string(checked) + " phan tu");
    }

    // ---- 2) Chi so rat lon: kiem tra vong tron va dau cuoi ----
    {
        bool ok = true;
        std::vector<int> v;
        u64 r = 0;
        for (int t = 0; t < 2000 && ok; ++t) {  // hoan vi cua 20 phan tu (20! ~ 2.4e18)
            u64 x = rnd() % fact20(20);
            if (!unrank_perm(20, x, v) || !rank_perm(v, r) || r != x) ok = false;
        }
        report("hoan vi n=20: 2000 chi so ngau nhien, unrank roi rank ra lai chinh no", ok);
    }
    {
        bool ok = true;
        std::vector<int> v;
        u64 r = 0;
        for (int t = 0; t < 2000 && ok; ++t) {  // C(62,31) ~ 4.65e17
            int n = 40 + static_cast<int>(rnd() % 23), k = static_cast<int>(rnd() % (n + 1));
            u64 x = rnd() % C(n, k);
            if (!unrank_comb(n, k, x, v) || !rank_comb(n, v, r) || r != x) ok = false;
        }
        report("to hop n tu 40 den 62: 2000 chi so ngau nhien, unrank roi rank ra lai chinh no", ok);
    }
    {
        std::vector<int> first, last, exp_last;
        bool ok = unrank_comb(62, 31, 0, first) && unrank_comb(62, 31, C(62, 31) - 1, last);
        for (int i = 0; i < 31; ++i) {
            ok = ok && first[i] == i;
            exp_last.push_back(31 + i);
        }
        ok = ok && last == exp_last;
        report("C(62,31): chi so 0 la {0..30}, chi so cuoi la {31..61}", ok);
    }
    {
        bool ok = true;
        for (int i = 0; i < 100000 && ok; ++i) {
            u64 x = rnd();
            if (rank_gray(unrank_gray(x)) != x) ok = false;
        }
        report("tap con Gray: rank(unrank(x)) = x voi 100000 so 64 bit ngau nhien", ok);
    }

    // ---- 3) Tham so sai phai bi tu choi ----
    {
        std::vector<int> v;
        u64 r = 0;
        bool ok = !unrank_comb(5, 3, binom(5, 3), v)       // chi so = tong so: ngoai khoang
                  && !unrank_comb(5, 6, 0, v)              // k > n
                  && !unrank_comb(63, 2, 0, v)             // n qua lon
                  && !unrank_perm(3, 6, v)                 // 3! = 6: chi so 6 ngoai khoang
                  && !unrank_perm(21, 0, v)                // n qua lon
                  && !rank_perm({0, 0, 1}, r)              // khong phai hoan vi
                  && !rank_perm({0, 3, 1}, r)              // gia tri ngoai khoang
                  && !rank_comb(5, {2, 1}, r)              // khong tang
                  && !rank_comb(5, {1, 5}, r);             // gia tri ngoai khoang
        report("tham so sai (ngoai khoang, khong hop le) bi tu choi", ok);
    }

    // ---- 4) Plain changes: tinh chat A, B, C (xem docs/RESEARCH.md) ----
    {
        bool all_ok = true;
        std::string detail;
        for (int n = 0; n <= 9; ++n) {
            PlainChanges g(n);
            std::set<std::vector<int>> seen;
            std::vector<int> prev;
            u64 count = 0, exchanges = 0;
            bool ok_a = true, ok_b = true;
            while (g.next()) {
                const auto& cur = g.current();
                if (!seen.insert(cur).second) ok_b = false;  // khong duoc trung
                if (count > 0) {
                    int pos = g.swapped_position();
                    std::vector<int> t = prev;
                    if (pos < 0 || pos + 1 >= n) {
                        ok_a = false;
                    } else {
                        std::swap(t[pos], t[pos + 1]);  // doi cho HAI PHAN TU KE NHAU cua 'prev'
                        if (t != cur) ok_a = false;
                    }
                    ++exchanges;
                }
                prev = cur;
                ++count;
            }
            bool ok_c = (count == factorial(n)) && (exchanges == factorial(n) - 1);
            if (!(ok_a && ok_b && ok_c)) {
                all_ok = false;
                detail = "sai o n=" + std::to_string(n);
            }
        }
        report("plain changes: moi buoc doi cho 2 phan tu ke nhau, du n! hoan vi khong trung, n!-1 lan doi, n<=9", all_ok, detail);
    }
    {
        PlainChanges g(3);
        std::vector<std::vector<int>> seq;
        while (g.next()) seq.push_back(g.current());
        const std::vector<std::vector<int>> expect = {{0, 1, 2}, {0, 2, 1}, {2, 0, 1}, {2, 1, 0}, {1, 2, 0}, {1, 0, 2}};
        report("plain changes n=3 khop day da do tay (123,132,312,321,231,213 tru di 1)", seq == expect);
        PlainChanges e0(0), e1(1);
        int c0 = 0, c1 = 0;
        while (e0.next()) ++c0;
        while (e1.next()) ++c1;
        report("plain changes: n=0 va n=1 moi truong hop dung 1 hoan vi", c0 == 1 && c1 == 1);
    }

    std::cout << "\nTong ket: " << (g_total - g_fail) << "/" << g_total << " kiem tra dat\n";
    return g_fail == 0 ? 0 : 1;
}