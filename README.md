# combgen - Combinatorial Generation: Permutations, Combinations, Subsets

Đồ án cuối kỳ môn Data Structures and Algorithms (DASA240179E_01FIE).
Tham khảo: TAOCP Vol. 4A, mục 7.2.1 (Generating all tuples / permutations / combinations).

Sinh viên: Trần Nhật Tiến - MSSV 25110063 (làm cá nhân)

## Yêu cầu của đề và vị trí trong repo

| Yêu cầu | Nằm ở đâu |
|---|---|
| 1. Tính đúng (chứng minh bất biến và kiểm thử tự động) | docs/proofs.md, include/verify.hpp, tests/ |
| 2. Bộ sinh hoán vị (Algorithm L), đủ n!, C(n,k), 2^n với n >= 10 | include/combgen.hpp (lớp Permutations) |
| 3. Chi phí mỗi phần tử so với O(1) amortized | bench/, docs/ANALYSIS.md, results/ |
| 4. Nghiên cứu TAOCP, tái hiện một tính chất | research/plain_changes.cpp, docs/RESEARCH.md |
| 5. Ứng dụng thực tế trong ngân sách thời gian cố định | app/knapsack_gray.cpp, docs/APPLICATION.md |
| Cải tiến thêm | ranking (rank/unrank), plain changes trong thư viện, CLI mở rộng, CMake |

Báo cáo cuối kỳ: docs/FINAL_REPORT.md. Nhật ký sử dụng AI: docs/AI_USAGE_LOG.md.

## Cấu trúc thư mục

| Đường dẫn | Nội dung |
|---|---|
| include/combgen.hpp | Bốn bộ sinh (LexCombinations, GraySubsets, Permutations, PlainChanges) và bộ đếm phép toán |
| include/verify.hpp | Các hàm kiểm tra: tính chất, bộ so chuẩn độc lập (oracle), verify_all |
| include/ranking.hpp | Xếp hạng và giải mã xếp hạng: nhảy thẳng tới phần tử thứ r |
| src/main.cpp | Chương trình dòng lệnh (CLI) |
| tests/test_all.cpp | Kiểm thử: ví dụ hand-trace, edge case, quy mô lớn |
| tests/test_extra.cpp | Kiểm thử rank/unrank và plain changes |
| bench/bench.cpp | Đo chi phí mỗi phần tử (đếm phép toán và đo thời gian), ghi CSV và vẽ biểu đồ HTML |
| bench/theory_check.cpp | Đối chiếu công thức chi phí với số phép toán đo được |
| bench/compare_perm.cpp | So sánh thời gian Algorithm L và plain changes |
| research/plain_changes.cpp | Phần nghiên cứu: kiểm tra tính chất của plain changes |
| app/knapsack_gray.cpp | Ứng dụng: chọn tập con tối ưu bằng cách duyệt mã Gray |
| results/ | Kết quả đo: CSV, biểu đồ, theory_check.txt, application.csv, compare_perm.csv |
| docs/ | Chứng minh, phân tích, nghiên cứu, ứng dụng, báo cáo từng tuần, báo cáo cuối, nhật ký AI |
| CMakeLists.txt | Build bằng CMake |

## Yêu cầu môi trường

Trình biên dịch hỗ trợ C++20 (g++ từ phiên bản 10 trở lên, ví dụ MinGW qua MSYS2 trên Windows). CMake từ 3.16 trở lên nếu dùng cách build bằng CMake.

## Build

### Cách 1: CMake (khuyến nghị; thư mục gốc của repo, PowerShell)

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```
Các chương trình nằm trong thư mục build (ví dụ `.\build\combgen.exe`). Chạy các chương trình ghi kết quả (bench, theory_check, knapsack_gray) từ thư mục gốc của repo để kết quả vào thư mục results, ví dụ `.\build\bench_ops.exe results`.

### Cách 2: g++ trực tiếp

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude tests/test_all.cpp -o test_all.exe
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude tests/test_extra.cpp -o test_extra.exe
g++ -std=c++20 -O2 -DCOMBGEN_STATS -Iinclude src/main.cpp -o combgen.exe
g++ -std=c++20 -O2 -DCOMBGEN_STATS -Iinclude bench/bench.cpp -o bench_ops.exe
g++ -std=c++20 -O2 -Iinclude bench/bench.cpp -o bench_time.exe
g++ -std=c++20 -O2 -Iinclude bench/theory_check.cpp -o theory_check.exe
g++ -std=c++20 -O2 -Iinclude bench/compare_perm.cpp -o compare_perm.exe
g++ -std=c++20 -O2 -Wall -Wextra research/plain_changes.cpp -o plain_changes.exe
g++ -std=c++20 -O2 -Iinclude app/knapsack_gray.cpp -o knapsack_gray.exe
```

## Chạy

**Kiểm thử:**
```powershell
.\test_all.exe       # kết thúc bằng "Tong ket: 13/13 nhom kiem tra dat"
.\test_extra.exe     # kết thúc bằng "Tong ket: 11/11 kiem tra dat"
.\combgen.exe verify
```

**In các phần tử đầu** (mặc định 20, đổi bằng `--first M`):
```powershell
.\combgen.exe comb 5 3 --first 10     # tổ hợp chập 3 của {0..4}, thứ tự từ điển
.\combgen.exe subset 4                # tập con theo mã Gray
.\combgen.exe perm 4 --first 10       # hoán vị Algorithm L (thứ tự từ điển)
.\combgen.exe pchanges 4 --first 10   # hoán vị plain changes (mỗi bước đổi 2 phần tử kề nhau)
.\combgen.exe multiperm 1 1 2         # hoán vị của dãy có phần tử trùng
```

**Nhảy thẳng tới phần tử thứ r (đếm từ 0):**
```powershell
.\combgen.exe unrank perm 10 1000000      # {2, 7, 8, 3, 9, 1, 5, 6, 0, 4}
.\combgen.exe rank perm 2 7 8 3 9 1 5 6 0 4   # 1000000
.\combgen.exe unrank comb 24 12 1000000
.\combgen.exe unrank subset 6 10
```

**Đếm và đo chi phí** (sinh hết; từ chối nếu quá 4 tỷ phần tử):
```powershell
.\combgen.exe count perm 10          # đếm, so với công thức, đo thời gian
.\combgen.exe cost comb 24 12        # chi phí phép toán trung bình và lớn nhất mỗi phần tử
.\combgen.exe cost subset 22
.\combgen.exe cost perm 10
```

**Kiểm tra từng trường hợp:**
```powershell
.\combgen.exe verify comb 20 10
.\combgen.exe verify gray 12
.\combgen.exe verify perm 8
.\combgen.exe verify multi 1 1 2 2 3
```

**Benchmark và phân tích:**
```powershell
.\bench_ops.exe results      # ops.csv và charts_ops.html (biểu đồ 1, 2)
.\bench_time.exe results     # time.csv và chart_time.html (biểu đồ 3)
.\theory_check.exe results   # đối chiếu công thức chi phí, kết thúc bằng "TAT CA KHOP CONG THUC"
.\compare_perm.exe results   # so sánh thời gian Algorithm L và plain changes
```
Mở các file `.html` trong thư mục results bằng trình duyệt để xem biểu đồ.

**Nghiên cứu và ứng dụng:**
```powershell
.\plain_changes.exe             # kiểm tra tính chất plain changes với n = 1..9 (9 dòng PASS)
.\knapsack_gray.exe 2 results   # ngân sách 2 giây mỗi lần chạy, ghi results/application.csv
```

## Kết quả chính

| Bộ sinh | Chi phí trung bình mỗi phần tử | Xấu nhất một phần tử | Tổng thời gian sinh |
|---|---|---|---|
| Tập con mã Gray | đúng 1 | 1 | Θ(2^n) |
| Hoán vị (Algorithm L) | tiến về 1,5(e - 2) + cosh(1) ≈ 2,6205 | 2n - 3 + ⌊(n-1)/2⌋ | Θ(n!) |
| Tổ hợp C(n,k) | 1 + 2k/(n-k+1) - (k+1)/C(n,k) | 2k - 1 | C(n,k) · (1 + 2k/(n-k+1)) |
| Plain changes (bản cài đơn giản) | khoảng n + 1 | Θ(n) | Θ(n · n!) |

Mọi bộ đếm đo được khớp công thức tuyệt đối (bench/theory_check.cpp, docs/ANALYSIS.md). Tổ hợp là O(1) amortized chỉ khi k không quá gần n.

## Quy ước

- Phần tử đánh số từ 0 (tập {0, ..., n-1}); chỉ số rank/unrank cũng đếm từ 0.
- Tập con biểu diễn bằng mặt nạ bit (n <= 62), in ra cả dạng tập và nhị phân.
- Giới hạn của rank/unrank: hoán vị n <= 20, tổ hợp n <= 62 (do số nguyên 64 bit).
- Chi phí tính bằng steps (so sánh hoặc gán) và swaps (hoán đổi), lấy từ bộ đếm Stats.

## Tiến độ

- Tuần 1: ba bộ sinh, bộ kiểm tra, CLI (docs/WEEK1_REPORT.md)
- Tuần 2: chứng minh bất biến, kiểm tra độc lập, benchmark (docs/WEEK2_REPORT.md)
- Tuần 3: phân tích chi phí bằng công thức, nghiên cứu plain changes, ứng dụng (docs/WEEK3_REPORT.md)
- Tuần 4: xếp hạng, plain changes trong thư viện, CLI mở rộng, CMake, báo cáo cuối, chuẩn bị bảo vệ 

## Sử dụng AI
Xem docs/AI_USAGE_LOG.md.