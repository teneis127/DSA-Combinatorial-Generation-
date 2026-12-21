// plain_changes.cpp - Nghien cuu (yeu cau 4): hoan vi theo "plain changes"
// (con goi la Steinhaus-Johnson-Trotter). Day KHONG nam trong 3 bo sinh chinh cua do an.
// Tinh chat can tai hien: hai hoan vi lien tiep khac nhau bang DOI CHO HAI PHAN TU KE NHAU.
// Bien dich: g++ -std=c++20 -O2 -Wall -Wextra research/plain_changes.cpp -o plain_changes.exe
#include <algorithm>
#include <cstdint>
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
        if (!started_) { started_ = true; return true; }
        int best = -1;  // vi tri cua phan tu di dong lon nhat
        for (int i = 0; i < n_; ++i) {
            int nb = i + dir_[p_[i]];
            if (nb < 0 || nb >= n_) continue;
            if (p_[nb] < p_[i] && (best < 0 || p_[i] > p_[best])) best = i;
        }
        if (best < 0) return false;
        int v = p_[best];
        int nb = best + dir_[v];
        swapped_ = std::min(best, nb);       // vi tri cua cap ke nhau vua doi
        std::swap(p_[best], p_[nb]);
        for (int x = v + 1; x <= n_; ++x) dir_[x] = -dir_[x];
        return true;
    }
    const std::vector<int>& current() const { return p_; }
    int swapped_position() const { return swapped_; }

private:
    int n_;
    std::vector<int> p_, dir_;
    bool started_ = false;
    int swapped_ = -1;
};

static std::uint64_t fact(int n) { return n <= 1 ? 1 : n * fact(n - 1); }

int main() {
    // 1) In n = 3 de so voi hoan vi tay
    {
        PlainChanges g(3);
        while (g.next()) {
            for (int x : g.current()) std::cout << x;
            std::cout << "\n";
        }
    }
    // 2) Kiem tra tinh chat voi n = 1..9
    bool all_ok = true;
    for (int n = 1; n <= 9; ++n) {
        PlainChanges g(n);
        std::set<std::vector<int>> seen;
        std::vector<int> prev;
        bool ok = true;
        std::uint64_t count = 0;
        while (g.next()) {
            const auto& cur = g.current();
            if (!seen.insert(cur).second) ok = false;  // trung
            if (count > 0) {
                int pos = g.swapped_position();
                // doi cho hai phan tu ke nhau (pos, pos+1) cua 'prev' phai cho ra 'cur'
                std::vector<int> t = prev;
                std::swap(t[pos], t[pos + 1]);
                if (t != cur) ok = false;
            }
            prev = cur;
            ++count;
        }
        if (count != fact(n)) ok = false;
        std::cout << (ok ? "[PASS] " : "[FAIL] ") << "n=" << n << ": " << count << " hoan vi (n! = " << fact(n) << ")\n";
        all_ok = all_ok && ok;
    }
    return all_ok ? 0 : 1;
}