# combgen - Combinatorial Generation: Permutations, Combinations, Subsets

Đồ án cuối kỳ môn Data Structures and Algorithms (DASA240179E_01FIE).
Tham khảo: TAOCP Vol. 4A, mục 7.2.1 (Generating all tuples / permutations / combinations).

## Cấu trúc thư mục

| Đường dẫn | Nội dung |
|---|---|
| include/combgen.hpp | Ba bộ sinh: tổ hợp thứ tự từ điển, tập con mã Gray, hoán vị Algorithm L; bộ đếm phép toán chi tiết |
| include/verify.hpp | Các hàm kiểm tra: tính chất, bộ so chuẩn độc lập (oracle), verify_all |
| src/main.cpp | Chương trình dòng lệnh (CLI) |
| tests/test_all.cpp | Chương trình kiểm thử: ví dụ hand-trace, edge case, quy mô lớn |
| bench/bench.cpp | Đo chi phí mỗi phần tử (đếm phép toán và đo thời gian), ghi CSV và vẽ biểu đồ HTML |
| bench/theory_check.cpp | Đối chiếu công thức chi phí với số phép toán đo được |
| research/plain_changes.cpp | Phần nghiên cứu: hoán vị plain changes |
| app/knapsack_gray.cpp | Ứng dụng: chọn tập con tối ưu (cái túi 0/1) bằng cách duyệt mã Gray |
| results/ | Kết quả đo: CSV, biểu đồ, theory_check.txt, application.csv |
| docs/ | Chứng minh, phân tích độ phức tạp, ghi chú nghiên cứu, mô tả ứng dụng, báo cáo từng tuần, nhật ký dùng AI |

## Yêu cầu môi trường

Trình biên dịch hỗ trợ C++20 (g++ từ phiên bản 10 trở lên, ví dụ MinGW qua MSYS2 trên Windows).

## Build (chạy trong thư mục gốc của repo, PowerShell)

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Iinclude tests/test_all.cpp -o test_all.exe
g++ -std=c++20 -O2 -DCOMBGEN_STATS -Iinclude src/main.cpp -o combgen.exe
g++ -std=c++20 -O2 -DCOMBGEN_STATS -Iinclude bench/bench.cpp -o bench_ops.exe
g++ -std=c++20 -O2 -Iinclude bench/bench.cpp -o bench_time.exe
g++ -std=c++20 -O2 -Iinclude bench/theory_check.cpp -o theory_check.exe
g++ -std=c++20 -O2 -Wall -Wextra research/plain_changes.cpp -o plain_changes.exe
g++ -std=c++20 -O2 -Iinclude app/knapsack_gray.cpp -o knapsack_gray.exe
```


## Chạy

**Kiểm thử** (kết thúc bằng dòng "Tong ket: 13/13 nhom kiem tra dat"):
```powershell
.\test_all.exe
.\combgen.exe verify
```

**In các phần tử đầu** (mặc định 20, đổi bằng `--first M`):
```powershell
.\combgen.exe comb 5 3 --first 10     # tổ hợp chập 3 của {0..4}, thứ tự từ điển
.\combgen.exe subset 4                # tập con theo mã Gray
.\combgen.exe perm 4 --first 10       # hoán vị
```

**Đo chi phí một cấu hình** (sinh hết, in trung bình và lớn nhất mỗi phần tử):
```powershell
.\combgen.exe cost comb 24 12
.\combgen.exe cost subset 22
.\combgen.exe cost perm 10
```

**Benchmark đầy đủ** (tự tạo thư mục results):
```powershell
.\bench_ops.exe results     # ops.csv 
.\bench_time.exe results    # time.csv 
```

**Đối chiếu công thức chi phí với số đo** (kết thúc bằng "TAT CA KHOP CONG THUC (tung don vi)"):
```powershell
.\theory_check.exe results  # in ra màn hình và ghi results/theory_check.txt
```

**Nghiên cứu plain changes** (kiểm tra tính chất với n = 1..9, 9 dòng PASS):
```powershell
.\plain_changes.exe
```

**Ứng dụng: duyệt mã Gray trong ngân sách thời gian cố định** (tham số 1 là số giây của mỗi lần chạy):
```powershell
.\knapsack_gray.exe 2 results   # ghi results/application.csv
```

## Quy ước

- Phần tử đánh số từ 0 (tập {0, ..., n-1}).
- Tập con biểu diễn bằng mặt nạ bit (n <= 62), in ra cả dạng tập và nhị phân.
- Chi phí tính bằng steps (so sánh hoặc gán) và swaps (hoán đổi), lấy từ bộ đếm Stats.

## Tiến độ

- Tuần 1: ba bộ sinh, bộ kiểm tra, CLI (docs/WEEK1_REPORT.md)
- Tuần 2: chứng minh bất biến, kiểm tra độc lập, benchmark (docs/WEEK2_REPORT.md)
- Tuần 3: phân tích chi phí bằng công thức, nghiên cứu plain changes, ứng dụng (docs/WEEK3_REPORT.md)
- Kế hoạch tuần 4: CMake, mở rộng CLI, nâng cấp, báo cáo cuối