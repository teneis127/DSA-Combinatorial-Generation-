// plain_changes.cpp - Nghien cuu (yeu cau 4): hoan vi theo "plain changes"
// (Steinhaus-Johnson-Trotter). Day KHONG nam trong 3 bo sinh chinh cua do an.
//
// Tinh chat can tai hien (xem docs/RESEARCH.md):
//   (A) hai hoan vi lien tiep khac nhau bang DOI CHO HAI PHAN TU KE NHAU;
//   (B) sinh du n! hoan vi, khong trung;
//   (C) tong so lan doi cho dung bang n! - 1 (suy ra tu A va B).
// Them: do chi phi moi hoan vi cua ban cai dat don gian nay va so voi Algorithm L.
//
// Bien dich: g++ -std=c++20 -O2 -Wall -Wextra research/plain_changes.cpp -o plain_changes.exe
#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <set>
#include <vector>

// Moi phan tu (gia tri 1..n) co mot huong di (-1 trai, +1 phai).
// Moi buoc: tim phan tu "di dong" lon nhat (hang xom theo huong cua no nho hon no),
// doi cho no voi hang xom, roi dao huong tat ca phan tu lon hon no.
class PlainChanges {
public:
    explicit PlainChanges(int n) : n_(n), p_(n), dir_(n + 1, -1) {
        for (int i = 0; i < n; ++i) p_[i] = i + 1;
    }
    bool next() {
        if (!started_) {
            started_ = true;
            return true;
        }
        int best = -1;  // vi tri cua phan tu di dong lon nhat
        for (int i = 0; i < n_; ++i) {
            ++scan_;  // dem so vi tri phai xem xet
            int nb = i + dir_[p_[i]];
            if (nb < 0 || nb >= n_) continue;
            if (p_[nb] < p_[i] && (best < 0 || p_[i] > p_[best])) best = i;
        }
        if (best < 0) return false;
        int v = p_[best];
        int nb = best + dir_[v];
        swapped_ = std::min(best, nb);  // vi tri trai cua cap ke nhau vua doi
        std::swap(p_[best], p_[nb]);
        ++swaps_;
        for (int x = v + 1; x <= n_; ++x) {
            dir_[x] = -dir_[x];
            ++flips_;
        }
        return true;
    }
    const std::vector<int>& current() const { return p_; }
    int swapped_position() const { return swapped_; }
    std::uint64_t scan() const { return scan_; }
    std::uint64_t swaps() const { return swaps_; }
    std::uint64_t flips() const { return flips_; }

private:
    int n_;
    std::vector<int> p_, dir_;
    bool started_ = false;
    int swapped_ = -1;
    std::uint64_t scan_ = 0, swaps_ = 0, flips_ = 0;
};

static std::uint64_t fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }

int main() {
    // 1) In n = 3 va n = 4: hoan vi va vi tri cap ke nhau vua doi (de so voi tay)
    for (int n : {3, 4}) {
        std::cout << "n = " << n << ": hoan vi (vi tri trai cua cap vua doi, dem tu 0)\n";
        PlainChanges g(n);
        bool first = true;
        while (g.next()) {
            for (int x : g.current()) std::cout << x;
            if (!first) std::cout << "   doi cap (" << g.swapped_position() << "," << g.swapped_position() + 1 << ")";
            std::cout << "\n";
            first = false;
        }
        std::cout << "\n";
    }

    // 2) Kiem tra tinh chat (A), (B), (C) voi n = 1..9
    bool all_ok = true;
    std::cout << "Kiem tra tinh chat:\n";
    for (int n = 1; n <= 9; ++n) {
        PlainChanges g(n);
        std::set<std::vector<int>> seen;
        std::vector<int> prev;
        bool ok_a = true, ok_b = true;
        std::uint64_t count = 0;
        while (g.next()) {
            const auto& cur = g.current();
            if (!seen.insert(cur).second) ok_b = false;  // trung
            if (count > 0) {
                int pos = g.swapped_position();
                std::vector<int> t = prev;
                std::swap(t[pos], t[pos + 1]);  // doi cho hai phan tu KE NHAU cua 'prev'
                if (t != cur) ok_a = false;     // phai cho ra dung 'cur'
            }
            prev = cur;
            ++count;
        }
        bool ok_b2 = (count == fact(n));
        bool ok_c = (g.swaps() == fact(n) - 1);
        bool ok = ok_a && ok_b && ok_b2 && ok_c;
        all_ok = all_ok && ok;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << "n=" << n << ": " << count << " hoan vi (n! = " << fact(n)
                  << "), so lan doi cho = " << g.swaps() << " (n! - 1 = " << fact(n) - 1 << ")\n";
    }

    // 3) Chi phi moi hoan vi cua ban cai dat nay (moi buoc quet ca mang de tim phan tu di dong lon nhat)
    std::cout << "\nChi phi trung binh moi hoan vi cua ban cai dat don gian nay:\n"
              << "  n   so vi tri quet   so lan doi   so lan dao huong   tong\n";
    for (int n = 3; n <= 9; ++n) {
        PlainChanges g(n);
        std::uint64_t count = 0;
        while (g.next()) ++count;
        double c = static_cast<double>(count);
        std::cout << std::setw(3) << n << std::fixed << std::setprecision(3) << std::setw(16) << g.scan() / c << std::setw(13)
                  << g.swaps() / c << std::setw(19) << g.flips() / c << std::setw(9) << (g.scan() + g.swaps() + g.flips()) / c << "\n";
    }
    std::cout << "\nSo sanh: Algorithm L chi ton khoang 2,62 phep toan moi hoan vi, khong phu thuoc n.\n"
                 "Ban cai dat don gian nay doi cho DUNG 1 lan moi buoc nhung phai quet ca mang (khoang n vi tri) de tim\n"
                 "phan tu di dong, nen tong chi phi tang theo n.\n";
    return all_ok ? 0 : 1;
}