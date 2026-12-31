// main.cpp - CLI cua do an Combinatorial Generation
// Go "combgen help" de xem cach dung.
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "combgen.hpp"
#include "ranking.hpp"
#include "verify.hpp"

using namespace combgen;

// ---------------------------------------------------------------------------
// Ham tien ich
// ---------------------------------------------------------------------------
static void print_vec(const std::vector<int>& v) {
    std::cout << "{";
    for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? ", " : "") << v[i];
    std::cout << "}";
}

static void print_mask(std::uint64_t m, int n) {
    std::cout << "{";
    bool first = true;
    for (int i = 0; i < n; ++i)
        if (m >> i & 1ULL) {
            std::cout << (first ? "" : ", ") << i;
            first = false;
        }
    std::cout << "}  bit=";
    for (int i = n - 1; i >= 0; --i) std::cout << (m >> i & 1ULL);
}

static int usage() {
    std::cout << "Cach dung: combgen <lenh> [tham so]\n\n"
                 "Sinh va in (mac dinh in 20 phan tu dau, doi bang --first M):\n"
                 "  combgen comb N K [--first M]        to hop chap K cua {0..N-1}, thu tu tu dien\n"
                 "  combgen subset N [--first M]        tat ca tap con cua {0..N-1}, ma Gray (N <= 62)\n"
                 "  combgen perm N [--first M]          hoan vi cua {0..N-1}, Algorithm L (thu tu tu dien)\n"
                 "  combgen pchanges N [--first M]      hoan vi plain changes (moi buoc doi 2 phan tu ke nhau)\n"
                 "  combgen multiperm V1 V2 ... [--first M]   hoan vi cua day co phan tu trung\n\n"
                 "Nhay thang toi phan tu thu R (dem tu 0), khong can sinh cac phan tu truoc do:\n"
                 "  combgen unrank comb N K R | unrank subset N R | unrank perm N R\n"
                 "  combgen rank comb N V1 .. VK | rank subset N E1 .. | rank perm V1 .. VN   (ra chi so cua phan tu)\n\n"
                 "Dem va do (sinh het; tu choi neu qua 4 ty phan tu):\n"
                 "  combgen count comb N K | count subset N | count perm N | count pchanges N\n"
                 "  combgen cost  comb N K | cost  subset N | cost  perm N | cost  pchanges N   (can bien dich -DCOMBGEN_STATS)\n\n"
                 "Kiem tra:\n"
                 "  combgen verify                      chay toan bo bo kiem tra\n"
                 "  combgen verify comb N K | gray N | perm N | multi V1 V2 ...   kiem tra mot truong hop\n\n"
                 "  combgen help                        hien trang nay\n";
    return 0;
}

static int fail(const std::string& msg) {
    std::cerr << "Loi: " << msg << "\n(go 'combgen help' de xem cach dung)\n";
    return 1;
}

// Doc mot so nguyen tu chuoi; tra false neu khong phai so hop le
static bool parse_int(const std::string& s, int& out) {
    if (s.empty()) return false;
    try {
        size_t pos = 0;
        long long v = std::stoll(s, &pos);
        if (pos != s.size() || v < -1000000 || v > 1000000) return false;
        out = static_cast<int>(v);
        return true;
    } catch (...) {
        return false;
    }
}

// Doc so nguyen khong dau 64 bit (cho chi so rank/unrank)
static bool parse_u64(const std::string& s, std::uint64_t& out) {
    if (s.empty() || s[0] == '-' || s[0] == '+') return false;
    try {
        size_t pos = 0;
        unsigned long long v = std::stoull(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

// Doc tat ca tham so tu vi tri 'from' thanh cac so nguyen
static bool parse_ints(const std::vector<std::string>& a, size_t from, std::vector<int>& out) {
    for (size_t i = from; i < a.size(); ++i) {
        int v;
        if (!parse_int(a[i], v)) return false;
        out.push_back(v);
    }
    return true;
}

static const std::uint64_t kCountLimit = 4000000000ULL;  // khong sinh het neu nhieu hon ~4 ty phan tu

// ---------------------------------------------------------------------------
// Do chi phi / dem
// ---------------------------------------------------------------------------
#ifdef COMBGEN_STATS
// Sinh het, in chi phi phep toan: tong, trung binh, lon nhat tren mot phan tu
template <class Gen>
static void run_cost(Gen& g) {
    using clock = std::chrono::steady_clock;
    std::uint64_t max_cost = 0, last = 0;
    auto t0 = clock::now();
    while (g.next()) {
        const Stats& s = g.stats();
        std::uint64_t total = s.steps + s.swaps;
        if (total - last > max_cost) max_cost = total - last;
        last = total;
    }
    auto t1 = clock::now();
    double ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
    const Stats& s = g.stats();
    double items = static_cast<double>(s.items);
    std::cout << "so phan tu           : " << s.items << "\n"
              << "tong steps / swaps   : " << s.steps << " / " << s.swaps << "\n"
              << "trung binh/phan tu   : " << (items ? (s.steps + s.swaps) / items : 0.0) << " phep toan\n"
              << "lon nhat 1 phan tu   : " << max_cost << " phep toan\n"
              << "thoi gian/phan tu    : " << (items ? ns / items : 0.0) << " ns (so bo, da gom vong lap do)\n";
}
#endif

// Sinh het va dem, in so phan tu + thoi gian + so sanh voi cong thuc
template <class Gen>
static void run_count(Gen& g, std::uint64_t expected) {
    using clock = std::chrono::steady_clock;
    std::uint64_t cnt = 0;
    auto t0 = clock::now();
    while (g.next()) ++cnt;
    auto t1 = clock::now();
    double sec = std::chrono::duration<double>(t1 - t0).count();
    std::cout << "so phan tu : " << cnt << "\n"
              << "theo cong thuc: " << expected << (cnt == expected ? "  (khop)\n" : "  (KHONG KHOP!)\n")
              << "thoi gian  : " << sec << " giay\n";
}

// Xac dinh ten loai + tham so cho 'count' va 'cost'. Tra ve so phan tu du kien, hoac false neu tham so sai / qua lon.
static bool expected_items(const std::string& kind, const std::vector<int>& p, std::uint64_t& exp, std::string& why) {
    if (kind == "comb" && p.size() == 2 && p[0] >= 0 && p[1] >= 0 && p[1] <= p[0] && p[0] <= 62) exp = binom(p[0], p[1]);
    else if (kind == "subset" && p.size() == 1 && p[0] >= 0 && p[0] <= 62) exp = 1ULL << p[0];
    else if ((kind == "perm" || kind == "pchanges") && p.size() == 1 && p[0] >= 0 && p[0] <= 20) exp = factorial(p[0]);
    else {
        why = "tham so khong hop le (comb: 0<=K<=N<=62; subset: N<=62; perm, pchanges: N<=20)";
        return false;
    }
    if (exp > kCountLimit) {
        why = "qua nhieu phan tu (" + std::to_string(exp) + "), khong sinh het";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------------------
int main(int argc, char** argv) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) {
        usage();
        return 1;
    }

    // Tach tuy chon --first M ra khoi danh sach tham so
    long long first = 20;
    for (size_t i = 0; i < args.size(); ++i)
        if (args[i] == "--first") {
            int v;
            if (i + 1 >= args.size() || !parse_int(args[i + 1], v) || v < 0)
                return fail("--first can mot so nguyen khong am, vi du: --first 10");
            first = v;
            args.erase(args.begin() + i, args.begin() + i + 2);
            break;
        }

    const std::string cmd = args[0];
    if (cmd == "help" || cmd == "--help" || cmd == "-h") return usage();

    // ---------------- sinh va in ----------------
    if (cmd == "comb") {
        std::vector<int> p;
        if (args.size() != 3 || !parse_ints(args, 1, p)) return fail("dung: comb N K");
        if (p[0] < 0 || p[1] < 0 || p[1] > p[0]) return fail("can 0 <= K <= N");
        LexCombinations g(p[0], p[1]);
        for (long long i = 0; i < first && g.next(); ++i) {
            print_vec(g.current());
            std::cout << "\n";
        }
        return 0;
    }
    if (cmd == "subset") {
        std::vector<int> p;
        if (args.size() != 2 || !parse_ints(args, 1, p)) return fail("dung: subset N");
        if (p[0] < 0 || p[0] > 62) return fail("can 0 <= N <= 62");
        GraySubsets g(p[0]);
        for (long long i = 0; i < first && g.next(); ++i) {
            print_mask(g.current(), p[0]);
            std::cout << "\n";
        }
        return 0;
    }
    if (cmd == "perm" || cmd == "pchanges") {
        std::vector<int> p;
        if (args.size() != 2 || !parse_ints(args, 1, p)) return fail("dung: " + cmd + " N");
        if (p[0] < 0 || p[0] > 1000) return fail("can 0 <= N <= 1000");
        if (cmd == "perm") {
            Permutations g(p[0]);
            for (long long i = 0; i < first && g.next(); ++i) {
                print_vec(g.current());
                std::cout << "\n";
            }
        } else {
            PlainChanges g(p[0]);
            for (long long i = 0; i < first && g.next(); ++i) {
                print_vec(g.current());
                if (g.swapped_position() >= 0)
                    std::cout << "   (doi cap vi tri " << g.swapped_position() << "," << g.swapped_position() + 1 << ")";
                std::cout << "\n";
            }
        }
        return 0;
    }
    if (cmd == "multiperm") {
        std::vector<int> v;
        if (args.size() < 2 || !parse_ints(args, 1, v)) return fail("dung: multiperm V1 V2 ... (cac so nguyen)");
        Permutations g(v);
        for (long long i = 0; i < first && g.next(); ++i) {
            print_vec(g.current());
            std::cout << "\n";
        }
        return 0;
    }

    // ---------------- unrank: nhay thang toi phan tu thu R ----------------
    if (cmd == "unrank") {
        if (args.size() < 3) return fail("dung: unrank comb N K R | unrank subset N R | unrank perm N R");
        const std::string kind = args[1];
        std::vector<int> p;
        std::uint64_t r = 0;
        if (!parse_u64(args.back(), r)) return fail("R phai la so nguyen khong am");
        std::vector<std::string> mid(args.begin() + 2, args.end() - 1);
        if (!parse_ints(mid, 0, p)) return fail("N, K phai la so nguyen");
        std::vector<int> out;
        if (kind == "comb" && p.size() == 2) {
            if (!unrank_comb(p[0], p[1], r, out)) return fail("khong hop le (can 0<=K<=N<=62 va R < C(N,K) = " + std::to_string(C(p[0], p[1])) + ")");
            print_vec(out);
            std::cout << "\n";
            return 0;
        }
        if (kind == "subset" && p.size() == 1) {
            if (p[0] < 0 || p[0] > 62 || r >= (1ULL << p[0])) return fail("khong hop le (can 0<=N<=62 va R < 2^N)");
            print_mask(unrank_gray(r), p[0]);
            std::cout << "\n";
            return 0;
        }
        if (kind == "perm" && p.size() == 1) {
            if (!unrank_perm(p[0], r, out)) return fail("khong hop le (can 0<=N<=20 va R < N!)");
            print_vec(out);
            std::cout << "\n";
            return 0;
        }
        return fail("dung: unrank comb N K R | unrank subset N R | unrank perm N R");
    }

    // ---------------- rank: cho phan tu, tinh chi so ----------------
    if (cmd == "rank") {
        if (args.size() < 2) return fail("dung: rank comb N V1..VK | rank subset N E1.. | rank perm V1..VN");
        const std::string kind = args[1];
        std::vector<int> p;
        if (!parse_ints(args, 2, p)) return fail("tham so phai la so nguyen");
        std::uint64_t r = 0;
        if (kind == "comb" && p.size() >= 1) {
            int n = p[0];
            std::vector<int> c(p.begin() + 1, p.end());
            if (!rank_comb(n, c, r)) return fail("to hop khong hop le (cac phan tu phai tang ngat, nam trong 0..N-1, N<=62)");
            std::cout << r << "\n";
            return 0;
        }
        if (kind == "subset" && p.size() >= 1) {
            int n = p[0];
            if (n < 0 || n > 62) return fail("can 0 <= N <= 62");
            std::uint64_t mask = 0;
            for (size_t i = 1; i < p.size(); ++i) {
                if (p[i] < 0 || p[i] >= n) return fail("phan tu phai nam trong 0..N-1");
                mask |= 1ULL << p[i];
            }
            std::cout << rank_gray(mask) << "\n";
            return 0;
        }
        if (kind == "perm") {
            if (!rank_perm(p, r)) return fail("khong phai hoan vi cua {0..N-1} (N <= 20)");
            std::cout << r << "\n";
            return 0;
        }
        return fail("dung: rank comb N V1..VK | rank subset N E1.. | rank perm V1..VN");
    }

    // ---------------- dem ----------------
    if (cmd == "count") {
        if (args.size() < 3) return fail("dung: count comb N K | count subset N | count perm N | count pchanges N");
        const std::string kind = args[1];
        std::vector<int> p;
        if (!parse_ints(args, 2, p)) return fail("tham so phai la so nguyen");
        std::uint64_t exp = 0;
        std::string why;
        if (!expected_items(kind, p, exp, why)) return fail(why);
        if (kind == "comb") {
            LexCombinations g(p[0], p[1]);
            run_count(g, exp);
        } else if (kind == "subset") {
            GraySubsets g(p[0]);
            run_count(g, exp);
        } else if (kind == "perm") {
            Permutations g(p[0]);
            run_count(g, exp);
        } else {
            PlainChanges g(p[0]);
            run_count(g, exp);
        }
        return 0;
    }

    // ---------------- cost ----------------
    if (cmd == "cost") {
#ifndef COMBGEN_STATS
        return fail("ban dich nay khong bat bo dem phep toan. Hay bien dich them -DCOMBGEN_STATS");
#else
        if (args.size() < 3) return fail("dung: cost comb N K | cost subset N | cost perm N | cost pchanges N");
        const std::string kind = args[1];
        std::vector<int> p;
        if (!parse_ints(args, 2, p)) return fail("tham so phai la so nguyen");
        std::uint64_t exp = 0;
        std::string why;
        if (!expected_items(kind, p, exp, why)) return fail(why);
        if (kind == "comb") {
            LexCombinations g(p[0], p[1]);
            run_cost(g);
        } else if (kind == "subset") {
            GraySubsets g(p[0]);
            run_cost(g);
        } else if (kind == "perm") {
            Permutations g(p[0]);
            run_cost(g);
        } else {
            PlainChanges g(p[0]);
            run_cost(g);
        }
        return 0;
#endif
    }

    // ---------------- verify ----------------
    if (cmd == "verify") {
        if (args.size() == 1) {
            bool ok = verify_all();
            std::cout << (ok ? "TAT CA DAT\n" : "CO LOI\n");
            return ok ? 0 : 2;
        }
        const std::string kind = args[1];
        std::vector<int> p;
        if (!parse_ints(args, 2, p)) return fail("tham so phai la so nguyen");
        VerifyResult r;
        std::string label;
        if (kind == "comb" && p.size() == 2 && p[0] >= 0 && p[1] >= 0) {
            r = verify_combinations(p[0], p[1]);
            VerifyResult r2 = verify_comb_oracle(p[0], p[1]);
            if (r.ok && !r2.ok) r = r2;
            label = "to hop C(" + std::to_string(p[0]) + "," + std::to_string(p[1]) + ")";
        } else if (kind == "gray" && p.size() == 1) {
            r = verify_gray(p[0]);
            VerifyResult r2 = verify_gray_formula(p[0]);
            if (r.ok && !r2.ok) r = r2;
            label = "tap con Gray n=" + std::to_string(p[0]);
        } else if (kind == "perm" && p.size() == 1 && p[0] >= 0 && p[0] <= 12) {
            r = verify_permutations(p[0]);
            label = "hoan vi n=" + std::to_string(p[0]);
        } else if (kind == "multi" && !p.empty() && p.size() <= 12) {
            r = verify_multiset(p);
            label = "hoan vi day co phan tu trung";
        } else {
            return fail("dung: verify comb N K | gray N | perm N (N<=12) | multi V1 V2 ... (toi da 12 so)");
        }
        std::cout << (r.ok ? "[PASS] " : "[FAIL] ") << label << "  (" << r.count << " phan tu)";
        if (!r.ok) std::cout << "  -> " << r.message;
        std::cout << "\n";
        return r.ok ? 0 : 2;
    }

    return fail("lenh khong ton tai: " + cmd);
}