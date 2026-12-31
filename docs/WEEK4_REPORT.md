## Báo cáo tiến độ Tuần 4 - Combinatorial Generation

**Sinh viên:** Trần Nhật Tiến - MSSV: 25110063 (làm cá nhân)
**Repo GitHub:** https://github.com/teneis127/DSA-Combinatorial-Generation- (tag week4-report)

### 1. Tình trạng so với kế hoạch tuần 4
Tuần 4 em hoàn thành bốn việc đã hẹn: (1) hạ tầng: CMake và mở rộng giao diện dòng lệnh, (2) các nâng cấp: xếp hạng/giải mã xếp hạng, tích hợp bộ sinh plain changes và so sánh với Algorithm L, (3) báo cáo cuối kỳ có Self-Explanation cho từng yêu cầu, (4) chuẩn bị bảo vệ vấn đáp. Năm yêu cầu bắt buộc của đề đã hoàn thành từ các tuần trước.

### 2. Việc đã làm
- Thêm lớp PlainChanges vào thư viện (include/combgen.hpp) với cùng giao diện reset, next, current, stats như các bộ sinh khác.
- Viết include/ranking.hpp: xếp hạng (rank) và giải mã xếp hạng (unrank) để nhảy thẳng tới phần tử thứ r mà không sinh r phần tử trước đó, cho tổ hợp (dùng bảng C(n,k), n <= 62), hoán vị (hệ đếm giai thừa, n <= 20) và tập con mã Gray (công thức i XOR (i >> 1) và XOR tiền tố).
- Viết tests/test_extra.cpp: kiểm tra rank/unrank khớp đúng thứ tự mà bộ sinh tạo ra, kiểm tra vòng tròn rank/unrank với 2000 chỉ số ngẫu nhiên ở n = 20 (hoán vị) và ở n từ 40 đến 62 (tổ hợp, đến C(62,31)), kiểm tra tham số sai bị từ chối, và kiểm tra ba tính chất của plain changes bằng bản trong thư viện.
- Mở rộng giao diện dòng lệnh: thêm lệnh pchanges, rank, unrank, count (đếm và so với công thức), multiperm (hoán vị đa tập), verify từng trường hợp (verify comb, gray, perm, multi); báo lỗi rõ khi nhập sai và từ chối sinh quá 4 tỷ phần tử (sửa lỗi bản cũ có thể chạy rất lâu với tham số lớn).
- Viết bench/compare_perm.cpp so sánh thời gian mỗi hoán vị của Algorithm L và plain changes.
- Viết CMakeLists.txt: một lệnh build toàn bộ chín chương trình, ctest chạy năm kiểm thử tự động.
- Viết báo cáo cuối kỳ (docs/FINAL_REPORT.md) có phát biểu lại bài toán, thiết kế, tóm tắt phần tiếp nối vòng 1, Self-Explanation cho từng yêu cầu, phân tích độ phức tạp, bằng chứng kiểm thử, tài liệu tham khảo, cải tiến thêm và hạn chế.

### 3. Bằng chứng
- Build bằng CMake và kiểm thử tự động: 
1/5 Test #1: test_all .........................   Passed    2.36 sec
    Start 2: test_extra
2/5 Test #2: test_extra .......................   Passed    0.22 sec
    Start 3: verify_cli
3/5 Test #3: verify_cli .......................   Passed    2.35 sec
    Start 4: theory_check
4/5 Test #4: theory_check .....................   Passed    0.27 sec
    Start 5: plain_changes
5/5 Test #5: plain_changes ....................   Passed    0.28 sec

100% tests passed out of 5


- test_all: 13/13 nhóm đạt. test_extra: 11/11 đạt
- Ví dụ xếp hạng: unrank hoán vị n = 10 chỉ số 1000000 cho {2, 7, 8, 3, 9, 1, 5, 6, 0, 4}, và rank của hoán vị đó trả về 1000000.
- So sánh Algorithm L với plain changes (thời gian mỗi hoán vị, đo trên máy em): 
 n  so hoan vi  Algorithm L ns  Plain changes ns    ti so PC / L
  4          24            4.17              4.17            1.00
  5         120            1.67              5.83            3.50
  6         720            1.25              7.92            6.33
  7        5040            1.51             14.27            9.46
  8       40320            1.52             18.69           12.34
  9      362880            1.78             24.79           13.92
 10     3628800            1.41             30.16           21.34
Da ghi results/compare_perm.csv
- Nhận xét: thời gian mỗi hoán vị của Algorithm L gần như không đổi theo n, còn plain changes (bản em cài, quét cả mảng mỗi bước) tăng theo n.

### 4. Nâng cấp
- Xếp hạng/giải mã xếp hạng cho phép truy cập ngẫu nhiên tới phần tử bất kỳ của dãy (O(n) cho tổ hợp, O(n^2) cho hoán vị, O(1) cho unrank Gray).
- Bộ sinh plain changes dùng chung giao diện với các bộ sinh khác nên tái sử dụng được toàn bộ công cụ kiểm tra, đo và dòng lệnh.
- CMake và ctest giúp người chấm build và chạy kiểm thử bằng vài lệnh.

### 5. Khó khăn
- Cài CMake và Ninja trên Windows, viết lại phần Self-Explanation bằng lời của mình, đọc hiểu phần suy luận công thức chi phí.
- Tài liệu em vẫn nhờ AI hỗ trợ.

### 6. Sử dụng AI
Em có dùng AI (Claude) hỗ trợ lập kế hoạch tuần 4, viết mã nguồn tham khảo (xếp hạng, plain changes trong thư viện, giao diện dòng lệnh, CMake, so sánh thời gian) và soạn báo cáo cuối, tài liệu chuẩn bị bảo vệ; khai báo chi tiết ở phần khai báo công cụ AI bên dưới và trong docs/AI_USAGE_LOG.md.





# combgen - Combinatorial Generation: Permutations, Combinations, Subsets

Đồ án cuối kỳ môn Data Structures and Algorithms (DASA240179E_01FIE).
Tham khảo: TAOCP Vol. 4A, mục 7.2.1 (Generating all tuples / permutations / combinations).