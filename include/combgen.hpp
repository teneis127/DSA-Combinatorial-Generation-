// combgen.hpp - Cac bo sinh to hop: to hop, tap con, hoan vi (Algorithm L), hoan vi plain changes
// Do an DSA - Combinatorial Generation (tham khao: TAOCP Vol. 4A, muc 7.2.1)
// Bien dich voi C++20 (can <bit>).
#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <numeric>
#include <vector>


// Bo dem phep toan co the bat/tat luc bien dich:
//   - Dinh nghia COMBGEN_STATS (g++ -DCOMBGEN_STATS) -> dem phep toan, dung de do so phep toan.
//   - Khong dinh nghia -> khong dem gi, dung de do thoi gian cho sach (khong bi nhieu).
#ifdef COMBGEN_STATS
#define CG_COUNT(field) (++stats_.field)
#else
#define CG_COUNT(field) ((void)0)
#endif

namespace combgen {

// Bo dem phep toan: dung de do chi phi moi phan tu (yeu cau 3 cua de tai).
struct Stats {
    std::uint64_t items = 0;  // so phan tu da sinh
    std::uint64_t steps = 0;  // so lan so sanh / gan khi tim vi tri va cap nhat
    std::uint64_t swaps = 0;  // so lan hoan doi (chi dung cho hoan vi)
    // ---- Chi tiet (tuan 3), chi duoc dem khi bat COMBGEN_STATS ----
    // Hoan vi Algorithm L: steps = scan_j + scan_l, swaps = swaps_jl + swaps_rev
    std::uint64_t scan_j = 0;     // so lan lui chi so khi tim j
    std::uint64_t scan_l = 0;     // so lan lui chi so khi tim l
    std::uint64_t swaps_jl = 0;   // hoan doi a[j] voi a[l] (dung 1 lan moi buoc)
    std::uint64_t swaps_rev = 0;  // hoan doi trong luc dao doan duoi
    // To hop: steps = comb_scan + comb_inc + comb_fill
    std::uint64_t comb_scan = 0;  // so lan lui chi so khi tim vi tri phai nhat con tang duoc
    std::uint64_t comb_inc = 0;   // so lan tang c[i] (dung 1 lan moi buoc)
    std::uint64_t comb_fill = 0;  // so lan gan lai phan duoi
};

// ---------------------------------------------------------------------------
// 1) To hop chap k cua {0..n-1}, theo thu tu tu dien.
//    Y tuong: tim vi tri phai nhat con tang duoc, tang no len 1,
//    roi dat cac vi tri phia sau thanh day tang lien tiep.
// ---------------------------------------------------------------------------
class LexCombinations {
public:
    LexCombinations(int n, int k) : n_(n), k_(k) { reset(); }

    void reset() {
        stats_ = Stats{};
        started_ = false;
        done_ = (n_ < 0 || k_ < 0 || k_ > n_);
        c_.assign(done_ ? 0 : k_, 0);
        for (int i = 0; i < static_cast<int>(c_.size()); ++i) c_[i] = i;
    }

    // Tra ve true neu sinh duoc phan tu moi (xem bang current()), false neu het.
    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            CG_COUNT(items);
            return true;
        }
        int i = k_ - 1;
        while (i >= 0 && c_[i] == n_ - k_ + i) {  // vi tri da dat toi da
            --i;
            CG_COUNT(steps);
            CG_COUNT(comb_scan);
        }
        if (i < 0) {
            done_ = true;
            return false;
        }
        ++c_[i];
        CG_COUNT(steps);
        CG_COUNT(comb_inc);
        for (int j = i + 1; j < k_; ++j) {
            c_[j] = c_[j - 1] + 1;
            CG_COUNT(steps);
            CG_COUNT(comb_fill);
        }
        CG_COUNT(items);
        return true;
    }

    const std::vector<int>& current() const { return c_; }
    const Stats& stats() const { return stats_; }

private:
    int n_, k_;
    bool started_ = false, done_ = false;
    std::vector<int> c_;
    Stats stats_;
};

// ---------------------------------------------------------------------------
// 2) Tat ca tap con cua {0..n-1} theo ma Gray (hai tap lien tiep khac nhau 1 phan tu).
//    Y tuong: phan tu thu i la i ^ (i >> 1); buoc tu i-1 sang i chi dao bit thap nhat
//    bang 1 cua i. Moi tap con duoc bieu dien bang mat na bit (n <= 62).
// ---------------------------------------------------------------------------
class GraySubsets {
public:
    explicit GraySubsets(int n) : n_(n) { reset(); }

    void reset() {
        stats_ = Stats{};
        started_ = false;
        done_ = false;
        idx_ = 0;
        mask_ = 0;
        flipped_ = -1;
        total_ = (n_ >= 0 && n_ <= 62) ? (1ULL << n_) : 0;
        if (total_ == 0) done_ = true;
    }

    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            CG_COUNT(items);
            return true;
        }
        ++idx_;
        if (idx_ >= total_) {
            done_ = true;
            return false;
        }
        flipped_ = std::countr_zero(idx_);  // bit can dao
        mask_ ^= (1ULL << flipped_);
        CG_COUNT(steps);
        CG_COUNT(items);
        return true;
    }

    std::uint64_t current() const { return mask_; }
    int flipped_bit() const { return flipped_; }  // -1 o phan tu dau tien
    const Stats& stats() const { return stats_; }

private:
    int n_;
    bool started_ = false, done_ = false;
    std::uint64_t idx_ = 0, mask_ = 0, total_ = 0;
    int flipped_ = -1;
    Stats stats_;
};

// ---------------------------------------------------------------------------
// 3) Hoan vi theo thu tu tu dien - Algorithm L (Knuth, TAOCP 7.2.1.2).
//    Y tuong: (1) tim j lon nhat sao cho a[j] < a[j+1]; (2) tim l lon nhat sao cho
//    a[j] < a[l]; (3) doi cho a[j], a[l]; (4) dao doan a[j+1..n-1].
//    Neu day co phan tu trung thi sinh ra cac hoan vi da tap (khong lap).
// ---------------------------------------------------------------------------
class Permutations {
public:
    explicit Permutations(int n) {
        first_.assign(n < 0 ? 0 : n, 0);
        std::iota(first_.begin(), first_.end(), 0);
        reset();
    }
    // Truyen vao day gia tri bat ky (se duoc sap tang dan de lam hoan vi dau tien).
    explicit Permutations(std::vector<int> values) : first_(std::move(values)) {
        std::sort(first_.begin(), first_.end());
        reset();
    }

    void reset() {
        a_ = first_;
        stats_ = Stats{};
        started_ = false;
        done_ = false;
    }

    bool next() {
        if (done_) return false;
        if (!started_) {
            started_ = true;
            CG_COUNT(items);
            return true;
        }
        const int n = static_cast<int>(a_.size());
        int j = n - 2;
        while (j >= 0 && a_[j] >= a_[j + 1]) {
            --j;
            CG_COUNT(steps);
            CG_COUNT(scan_j);
        }
        if (j < 0) {
            done_ = true;
            return false;
        }
        int l = n - 1;
        while (a_[j] >= a_[l]) {
            --l;
            CG_COUNT(steps);
            CG_COUNT(scan_l);
        }
        std::swap(a_[j], a_[l]);
        CG_COUNT(swaps);
        CG_COUNT(swaps_jl);
        for (int lo = j + 1, hi = n - 1; lo < hi; ++lo, --hi) {
            std::swap(a_[lo], a_[hi]);
            CG_COUNT(swaps);
            CG_COUNT(swaps_rev);
        }
        CG_COUNT(items);
        return true;
    }

    const std::vector<int>& current() const { return a_; }
    const Stats& stats() const { return stats_; }

private:
    std::vector<int> first_, a_;
    bool started_ = false, done_ = false;
    Stats stats_;
};

// ---------------------------------------------------------------------------
// 4) Hoan vi theo "plain changes" (Steinhaus-Johnson-Trotter), tuan 4.
//    Moi buoc doi cho DUNG hai phan tu KE NHAU (khong phai thu tu tu dien).
//    Y tuong: moi gia tri co mot huong di (trai/phai). Moi buoc tim phan tu "di dong" lon nhat
//    (hang xom theo huong cua no nho hon no), doi cho voi hang xom do, roi dao huong moi gia tri
//    lon hon no. Ban cai dat nay don gian: moi buoc quet ca mang nen ton khoang n phep toan.
// ---------------------------------------------------------------------------
class PlainChanges {
public:
    explicit PlainChanges(int n) : n_(n < 0 ? 0 : n) { reset(); }

    void reset() {
        p_.resize(n_);
        std::iota(p_.begin(), p_.end(), 0);
        dir_.assign(n_, -1);  // huong cua tung GIA TRI (0..n-1): -1 sang trai, +1 sang phai
        stats_ = Stats{};
        started_ = false;
        swapped_ = -1;
    }

    bool next() {
        if (!started_) {
            started_ = true;
            CG_COUNT(items);
            return true;
        }
        int best = -1;  // vi tri cua phan tu di dong lon nhat
        for (int i = 0; i < n_; ++i) {
            CG_COUNT(steps);
            int nb = i + dir_[p_[i]];
            if (nb < 0 || nb >= n_) continue;
            if (p_[nb] < p_[i] && (best < 0 || p_[i] > p_[best])) best = i;
        }
        if (best < 0) return false;
        const int v = p_[best];
        const int nb = best + dir_[v];
        swapped_ = std::min(best, nb);  // vi tri trai cua cap ke nhau vua doi
        std::swap(p_[best], p_[nb]);
        CG_COUNT(swaps);
        for (int x = v + 1; x < n_; ++x) {
            dir_[x] = -dir_[x];
            CG_COUNT(steps);
        }
        CG_COUNT(items);
        return true;
    }

    const std::vector<int>& current() const { return p_; }
    int swapped_position() const { return swapped_; }  // -1 o hoan vi dau tien
    const Stats& stats() const { return stats_; }

private:
    int n_;
    std::vector<int> p_, dir_;
    bool started_ = false;
    int swapped_ = -1;
    Stats stats_;
};

}  // namespace combgen