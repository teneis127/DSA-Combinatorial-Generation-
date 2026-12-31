// ranking.hpp - Xep hang (rank) va giai ma xep hang (unrank): nhay thang toi phan tu thu r (tuan 4)
//
//  rank   : biet phan tu, tinh no la phan tu thu may (dem tu 0) trong thu tu cua bo sinh
//  unrank : biet chi so r, dung ngay phan tu thu r ma khong can sinh r phan tu truoc do
//
//  - To hop (thu tu tu dien):   he dem to hop (combinatorial number system), dung bang C(n,k)
//  - Hoan vi (thu tu tu dien):  he dem giai thua (factorial number system / ma Lehmer)
//  - Tap con (ma Gray):         phan tu thu i la i ^ (i >> 1); nguoc lai la phep XOR tien to
// Cac chi so tinh tu 0, khop voi thu tu ma LexCombinations, Permutations, GraySubsets sinh ra.
#pragma once
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <vector>

namespace combgen {

// ---------------------------------------------------------------------------
// Bang C(n,k) cho n <= 62 (C(62,31) ~ 4.65e17 van nam trong 64 bit)
// ---------------------------------------------------------------------------
inline const std::vector<std::vector<std::uint64_t>>& binom_table() {
    static const std::vector<std::vector<std::uint64_t>> t = [] {
        std::vector<std::vector<std::uint64_t>> c(63, std::vector<std::uint64_t>(63, 0));
        for (int n = 0; n <= 62; ++n) {
            c[n][0] = 1;
            for (int k = 1; k <= n; ++k) c[n][k] = c[n - 1][k - 1] + (k <= n - 1 ? c[n - 1][k] : 0);
        }
        return c;
    }();
    return t;
}

inline std::uint64_t C(int n, int k) {
    if (n < 0 || n > 62 || k < 0 || k > n) return 0;
    return binom_table()[n][k];
}

// n! voi n <= 20 (20! ~ 2.43e18 van nam trong 64 bit)
inline std::uint64_t fact20(int n) {
    static const std::vector<std::uint64_t> f = [] {
        std::vector<std::uint64_t> r(21, 1);
        for (int i = 2; i <= 20; ++i) r[i] = r[i - 1] * i;
        return r;
    }();
    return (n < 0 || n > 20) ? 0 : f[n];
}

// ---------------------------------------------------------------------------
// To hop
// ---------------------------------------------------------------------------
// Dung to hop thu r (tu 0) cua {0..n-1} chap k. Tra false neu tham so khong hop le hoac r >= C(n,k).
inline bool unrank_comb(int n, int k, std::uint64_t r, std::vector<int>& out) {
    if (n < 0 || n > 62 || k < 0 || k > n || r >= C(n, k)) return false;
    out.assign(k, 0);
    int v = 0;  // gia tri nho nhat co the dung cho vi tri hien tai
    for (int i = 0; i < k; ++i) {
        // So to hop co phan tu thu i bang dung v (khi cac phan tu truoc da co dinh) la C(n-1-v, k-1-i)
        while (true) {
            if (v > n - 1) return false;  // khong xay ra voi r hop le
            std::uint64_t cnt = C(n - 1 - v, k - 1 - i);
            if (r < cnt) break;
            r -= cnt;
            ++v;
        }
        out[i] = v++;
    }
    return true;
}

inline bool is_valid_comb(int n, const std::vector<int>& c) {
    for (size_t i = 0; i < c.size(); ++i)
        if (c[i] < 0 || c[i] >= n || (i > 0 && c[i] <= c[i - 1])) return false;
    return true;
}

// Chi so (tu 0) cua to hop c trong thu tu tu dien. Tra false neu c khong hop le.
inline bool rank_comb(int n, const std::vector<int>& c, std::uint64_t& r) {
    const int k = static_cast<int>(c.size());
    if (n < 0 || n > 62 || k > n || !is_valid_comb(n, c)) return false;
    r = 0;
    int prev = -1;
    for (int i = 0; i < k; ++i) {
        for (int v = prev + 1; v < c[i]; ++v) r += C(n - 1 - v, k - 1 - i);  // cac to hop bat dau nho hon
        prev = c[i];
    }
    return true;
}

// ---------------------------------------------------------------------------
// Hoan vi cua {0..n-1}, n <= 20
// ---------------------------------------------------------------------------
inline bool unrank_perm(int n, std::uint64_t r, std::vector<int>& out) {
    if (n < 0 || n > 20 || r >= fact20(n)) return false;
    std::vector<int> pool(n);
    std::iota(pool.begin(), pool.end(), 0);
    out.clear();
    for (int i = 0; i < n; ++i) {
        std::uint64_t f = fact20(n - 1 - i);
        std::size_t idx = static_cast<std::size_t>(r / f);  // phan tu thu idx trong cac phan tu con lai
        r %= f;
        out.push_back(pool[idx]);
        pool.erase(pool.begin() + static_cast<std::ptrdiff_t>(idx));
    }
    return true;
}

inline bool rank_perm(const std::vector<int>& a, std::uint64_t& r) {
    const int n = static_cast<int>(a.size());
    if (n > 20) return false;
    std::vector<char> seen(n, 0);
    for (int x : a) {
        if (x < 0 || x >= n || seen[x]) return false;  // phai la hoan vi cua {0..n-1}
        seen[x] = 1;
    }
    r = 0;
    for (int i = 0; i < n; ++i) {
        int smaller = 0;  // so phan tu o sau nho hon a[i]
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[i]) ++smaller;
        r += static_cast<std::uint64_t>(smaller) * fact20(n - 1 - i);
    }
    return true;
}

// ---------------------------------------------------------------------------
// Tap con theo ma Gray (mat na bit)
// ---------------------------------------------------------------------------
inline std::uint64_t unrank_gray(std::uint64_t i) { return i ^ (i >> 1); }

inline std::uint64_t rank_gray(std::uint64_t mask) {
    std::uint64_t i = mask;
    for (std::uint64_t s = mask >> 1; s; s >>= 1) i ^= s;  // i = mask ^ (mask>>1) ^ (mask>>2) ^ ...
    return i;
}

}  // namespace combgen