// verify.hpp - Kiem tra tu dong tinh dung cua tung bo sinh (yeu cau 1 cua de tai)
// Moi ham kiem tra: (a) du so luong theo cong thuc, (b) moi phan tu hop le,
// (c) dung thu tu da neu => suy ra khong trung (thu tu tang nghiem ngat thi khong lap).
#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "combgen.hpp"

namespace combgen {

struct VerifyResult {
    bool ok = true;
    std::string message;
    std::uint64_t count = 0;
};

inline std::uint64_t binom(int n, int k) {
    if (k < 0 || k > n) return 0;
    std::uint64_t r = 1;
    for (int i = 1; i <= k; ++i) r = r * (n - k + i) / i;  // luon chia het
    return r;
}

inline std::uint64_t factorial(int n) {
    std::uint64_t r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}

// To hop: moi phan tu tang nghiem ngat trong [0,n), cac phan tu tang dan theo thu tu tu dien,
// tong so = C(n,k).
inline VerifyResult verify_combinations(int n, int k) {
    VerifyResult res;
    LexCombinations g(n, k);
    std::vector<int> prev;
    bool has_prev = false;
    while (g.next()) {
        const auto& c = g.current();
        for (int i = 0; i < k; ++i) {
            if (c[i] < 0 || c[i] >= n || (i > 0 && c[i] <= c[i - 1])) {
                res.ok = false;
                res.message = "phan tu khong hop le";
                return res;
            }
        }
        if (has_prev && !(prev < c)) {  // so sanh tu dien cua vector
            res.ok = false;
            res.message = "sai thu tu tu dien";
            return res;
        }
        prev = c;
        has_prev = true;
        ++res.count;
    }
    if (res.count != binom(n, k)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != C(n,k)";
    }
    return res;
}

// Tap con ma Gray: hai tap lien tiep khac nhau dung 1 bit, khong trung, du 2^n tap.
inline VerifyResult verify_gray(int n) {
    VerifyResult res;
    if (n < 0 || n > 26) {
        res.ok = false;
        res.message = "n ngoai khoang kiem tra (0..26)";
        return res;
    }
    GraySubsets g(n);
    std::vector<bool> seen(1ULL << n, false);
    std::uint64_t prev = 0;
    bool has_prev = false;
    while (g.next()) {
        std::uint64_t m = g.current();
        if (m >= (1ULL << n) || seen[m]) {
            res.ok = false;
            res.message = "tap con khong hop le hoac bi trung";
            return res;
        }
        seen[m] = true;
        if (has_prev && std::popcount(prev ^ m) != 1) {
            res.ok = false;
            res.message = "hai tap lien tiep khong khac dung 1 phan tu";
            return res;
        }
        prev = m;
        has_prev = true;
        ++res.count;
    }
    if (res.count != (1ULL << n)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != 2^n";
    }
    return res;
}

// Hoan vi: moi phan tu la hoan vi cua {0..n-1}, tang nghiem ngat theo thu tu tu dien,
// tong so = n!, dong thoi doi chieu tung buoc voi std::next_permutation.
inline VerifyResult verify_permutations(int n) {
    VerifyResult res;
    Permutations g(n);
    std::vector<int> ref(n);
    std::iota(ref.begin(), ref.end(), 0);
    std::vector<int> prev;
    std::vector<char> seen(n > 0 ? n : 1);
    bool has_prev = false;
    while (g.next()) {
        const auto& a = g.current();
        std::fill(seen.begin(), seen.end(), 0);
        for (int x : a) {
            if (x < 0 || x >= n || seen[x]) {
                res.ok = false;
                res.message = "khong phai hoan vi";
                return res;
            }
            seen[x] = 1;
        }
        if (has_prev) {
            if (!(prev < a)) {
                res.ok = false;
                res.message = "sai thu tu tu dien";
                return res;
            }
            std::next_permutation(ref.begin(), ref.end());
        }
        if (a != ref) {
            res.ok = false;
            res.message = "khac ket qua std::next_permutation";
            return res;
        }
        prev = a;
        has_prev = true;
        ++res.count;
    }
    if (res.count != factorial(n)) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != n!";
    }
    return res;
}



// ---------------------------------------------------------------------------
// Phan B: bo so chuan (oracle) - kiem tra bang cach lam HOAN TOAN KHAC voi bo sinh
// ---------------------------------------------------------------------------

// To hop: moi to hop cua {0..n-1} ung voi mot mat na n bit, phan tu x nam o bit (n-1-x).
// Khi do thu tu tu dien cua to hop chinh la thu tu GIAM DAN cua mat na.
inline VerifyResult verify_comb_oracle(int n, int k) {
    VerifyResult res;
    if (n < 0 || n > 28) {
        res.ok = false;
        res.message = "n ngoai khoang kiem tra (0..28)";
        return res;
    }
    LexCombinations g(n, k);
    for (long long m = (1LL << n) - 1; m >= 0; --m) {
        if (std::popcount(static_cast<std::uint64_t>(m)) != k) continue;
        std::vector<int> expect;
        for (int x = 0; x < n; ++x)
            if ((m >> (n - 1 - x)) & 1LL) expect.push_back(x);
        if (!g.next() || g.current() != expect) {
            res.ok = false;
            res.message = "khac bo so chuan (duyet mat na)";
            return res;
        }
        ++res.count;
    }
    if (g.next()) {  // bo so chuan het roi ma bo sinh van con phan tu
        res.ok = false;
        res.message = "bo sinh sinh thua phan tu";
    }
    return res;
}

// Tap con Gray: cach tang dan (dao tung bit) phai cho cung ket qua voi cong thuc i ^ (i >> 1).
inline VerifyResult verify_gray_formula(int n) {
    VerifyResult res;
    if (n < 0 || n > 28) {
        res.ok = false;
        res.message = "n ngoai khoang kiem tra (0..28)";
        return res;
    }
    GraySubsets g(n);
    for (std::uint64_t i = 0; i < (1ULL << n); ++i) {
        if (!g.next() || g.current() != (i ^ (i >> 1))) {
            res.ok = false;
            res.message = "khac cong thuc i ^ (i >> 1) tai i=" + std::to_string(i);
            return res;
        }
        ++res.count;
    }
    if (g.next()) {
        res.ok = false;
        res.message = "bo sinh sinh thua phan tu";
    }
    return res;
}

// Hoan vi cua day co phan tu trung: doi chieu tung buoc voi std::next_permutation
// va kiem tra tong so = n! / (m1! * m2! * ...) (m_i la so lan lap cua tung gia tri).
inline VerifyResult verify_multiset(std::vector<int> v) {
    VerifyResult res;
    std::sort(v.begin(), v.end());
    std::uint64_t expected = factorial(static_cast<int>(v.size()));
    for (size_t i = 0; i < v.size();) {
        size_t j = i;
        while (j < v.size() && v[j] == v[i]) ++j;
        expected /= factorial(static_cast<int>(j - i));
        i = j;
    }
    Permutations g(v);
    std::vector<int> ref = v;
    bool first = true;
    while (g.next()) {
        if (!first) std::next_permutation(ref.begin(), ref.end());
        first = false;
        if (g.current() != ref) {
            res.ok = false;
            res.message = "khac ket qua std::next_permutation";
            return res;
        }
        ++res.count;
    }
    if (std::next_permutation(ref.begin(), ref.end())) {  // ref phai da la hoan vi lon nhat
        res.ok = false;
        res.message = "bo sinh dung som";
    } else if (res.count != expected) {
        res.ok = false;
        res.message = "sai so luong: " + std::to_string(res.count) + " != " + std::to_string(expected);
    }
    return res;
}

// Gom ket qua nhieu lan kiem tra thanh MOT dong tom tat de in cho gon.
struct Group {
    std::string name;
    int checks = 0;
    std::uint64_t items = 0;
    bool ok = true;
    std::string error;  // thong tin loi dau tien (neu co)

    explicit Group(std::string n) : name(std::move(n)) {}

    void add(const std::string& label, const VerifyResult& r) {
        ++checks;
        items += r.count;
        if (!r.ok && ok) {
            ok = false;
            error = label + ": " + r.message;
        }
    }

    void print(std::ostream& os) const {
        os << (ok ? "[PASS] " : "[FAIL] ") << name << "  (" << checks << " bo kiem tra, " << items << " phan tu)";
        if (!ok) os << "  -> " << error;
        os << "\n";
    }
};

// Chay toan bo bo kiem tra, in ket qua, tra ve true neu tat ca deu dat.
inline bool verify_all(std::ostream& os = std::cout) {
    bool all_ok = true;
   auto finish = [&](const Group& g) {
        g.print(os);
        all_ok = all_ok && g.ok;
    };
      auto cmb = [](int n, int k) { return "C(" + std::to_string(n) + "," + std::to_string(k) + ")"; };

    // ---- To hop ----
    {
        Group g("to hop n<=12, moi k");
        for (int n = 0; n <= 12; ++n)
            for (int k = 0; k <= n; ++k) g.add(cmb(n, k), verify_combinations(n, k));
        finish(g);
    }
    {
        Group g("to hop doi chieu oracle n<=14, moi k");
        for (int n = 0; n <= 14; ++n)
            for (int k = 0; k <= n; ++k) g.add(cmb(n, k), verify_comb_oracle(n, k));
        finish(g);
    }
    {
        Group g("to hop bien (k>n, k=0, n=0)");
        g.add(cmb(3, 5), verify_combinations(3, 5));
        g.add(cmb(3, 5) + " oracle", verify_comb_oracle(3, 5));
        g.add(cmb(0, 0), verify_combinations(0, 0));
        g.add(cmb(7, 0), verify_combinations(7, 0));
        g.add(cmb(7, 7), verify_combinations(7, 7));
        finish(g);
    }
    {
        Group g("to hop quy mo lon C(20,10), C(25,12) (kem oracle)");
        g.add(cmb(20, 10), verify_combinations(20, 10));
        g.add(cmb(20, 10) + " oracle", verify_comb_oracle(20, 10));
        g.add(cmb(25, 12), verify_combinations(25, 12));
        g.add(cmb(25, 12) + " oracle", verify_comb_oracle(25, 12));
        finish(g);
    }

    // ---- Tap con Gray ----
    {
        Group g("tap con Gray n<=20 (tinh chat)");
        for (int n = 0; n <= 20; ++n) g.add("n=" + std::to_string(n), verify_gray(n));
        finish(g);
    }
    {
        Group g("tap con Gray n<=20 (doi chieu cong thuc)");
        for (int n = 0; n <= 20; ++n) g.add("n=" + std::to_string(n), verify_gray_formula(n));
        finish(g);
    }
    {
        Group g("tap con Gray quy mo lon n=24");
        g.add("n=24", verify_gray(24));
        g.add("n=24 cong thuc", verify_gray_formula(24));
        finish(g);
    }

    // ---- Hoan vi ----
    {
        Group g("hoan vi n<=9");
        for (int n = 0; n <= 9; ++n) g.add("n=" + std::to_string(n), verify_permutations(n));
        finish(g);
    }
    {
        Group g("hoan vi quy mo lon n=10, 11");
        g.add("n=10", verify_permutations(10));
        g.add("n=11", verify_permutations(11));
        finish(g);
    }
    {
        Group g("hoan vi day co phan tu trung");
        const std::vector<std::vector<int>> cases = {
            {}, {5}, {7, 7, 7}, {1, 1, 2}, {1, 1, 2, 2, 3}, {1, 2, 2, 3, 3, 3}, {0, 0, 0, 1, 1, 1}};
        for (const auto& c : cases) {
            std::string label = "{";
            for (size_t i = 0; i < c.size(); ++i) label += (i ? "," : "") + std::to_string(c[i]);
            label += "}";
            g.add(label, verify_multiset(c));
        }
        finish(g);
    }
    return all_ok;
}

}  // namespace combgen
