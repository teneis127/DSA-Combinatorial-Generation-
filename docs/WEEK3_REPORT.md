## Báo cáo tiến độ Tuần 3 - Combinatorial Generation

**Sinh viên:** Trần Nhật Tiến - MSSV: 25110063 (làm cá nhân)
**Repo GitHub:** https://github.com/teneis127/DSA-Combinatorial-Generation- (tag week3-report)

### 1. Tình trạng so với kế hoạch tuần 3
Tuần 3 em hoàn thành bốn việc đã hẹn: (1) tách đếm từng loại phép toán và chỉ ra phép toán chiếm chủ yếu, (2) lý giải bằng toán chi phí của hoán vị và tổ hợp, (3) phần nghiên cứu (yêu cầu 4), (4) bài ứng dụng thực tế (yêu cầu 5). CMake và mở rộng CLI vẫn để tuần 4 như đã báo cáo ở tuần 2.

### 2. Việc đã làm
- Thêm bộ đếm chi tiết vào bộ đếm phép toán: với hoán vị tách thành tìm j, tìm l, đổi a[j] với a[l], và đảo đuôi; với tổ hợp tách thành lùi chỉ số tìm vị trí, tăng c[i], và điền lại phần đuôi. Kết quả đo tổng hợp của tuần 1 và 2 không đổi.
- Chứng minh bằng toán chi phí của hai bộ sinh và viết thành tài liệu docs/ANALYSIS.md:
  - Hoán vị: chi phí trung bình tiến về 1,5(e - 2) + cosh(1) ≈ 2,6205 khi n lớn, xấu nhất một bước là 2n - 3 + ⌊(n-1)/2⌋.
  - Tổ hợp: chi phí trung bình đúng bằng 1 + 2k/(n - k + 1) - (k + 1)/C(n,k), xấu nhất một bước là 2k - 1.
- Viết chương trình bench/theory_check.cpp so sánh từng bộ đếm đo được với công thức; toàn bộ khớp tuyệt đối (kể cả hoán vị n = 11 và tổ hợp đến C(26,13)).
- Nghiên cứu: [XEM MỤC 5]
- Ứng dụng thực tế: chọn tập con tối ưu (cái túi 0/1) bằng cách duyệt mọi 2^n tập con theo mã Gray, so với cách duyệt thông thường, trong một ngân sách thời gian cố định (app/knapsack_gray.cpp, docs/APPLICATION.md).

### 3. Bằng chứng
- Đối chiếu công thức và số đo (results/theory_check.txt): [DÁN OUTPUT .\theory_check.exe results CỦA EM, hoặc chụp ảnh]. Ví dụ hoán vị n = 10: số lần lùi tìm j đo được 2.606.501 bằng công thức; lùi tìm l 1.303.246 bằng công thức; hoán đổi khi đảo đuôi 1.970.726 bằng công thức.
- Phép toán chiếm chủ yếu của hoán vị (n = 10, mỗi phần tử): tìm j 0,7183 (27,4%), tìm l 0,3591 (13,7%), đổi a[j] với a[l] đúng 1 (38,2%), đảo đuôi 0,5431 (20,7%); tổng 2,6205. Như vậy các phép hoán đổi chiếm khoảng 59%.
- Tổ hợp: trung bình phụ thuộc k theo công thức nên O(1) amortized chỉ đúng khi k không quá gần n (ví dụ n = 24: k = 12 cho 2,85; k = 23 cho 23,00 phép toán mỗi phần tử).
- Bài ứng dụng: Tóm tắt: với ngân sách 2 giây, Gray duyệt xong đến n = 30, cách duyệt thông thường xong đến n = 27; ở n = 27 Gray nhanh hơn khoảng 6,2 lần; mọi kết quả khớp quy hoạch động.

| Bộ sinh | Chi phí trung bình mỗi phần tử | Xấu nhất một phần tử | Tổng thời gian sinh |
|---|---|---|---|
| Tập con Gray | 1 | 1 | Θ(2^n) |
| Hoán vị (Algorithm L) | tiến về 2,6205 | 2n - 3 + ⌊(n-1)/2⌋ | Θ(n!) |
| Tổ hợp C(n,k) | 1 + 2k/(n-k+1) - (k+1)/C(n,k) | 2k - 1 | C(n,k) · (1 + 2k/(n-k+1)) |

### 4. Phân tích độ phức tạp (docs/ANALYSIS.md)
- Hoán vị: gọi s là độ dài đoạn đuôi không tăng dài nhất. Đuôi s phần tử cuối không tăng với xác suất 1/s!, nên trung bình của s tiến về e - 1. Mỗi bước tốn s - 1 lần lùi tìm j, trung bình (s - 1)/2 lần lùi tìm l, 1 lần đổi chỗ, và ⌊s/2⌋ lần hoán đổi khi đảo đuôi. Cộng lại cho chi phí trung bình không phụ thuộc n nên là O(1) amortized, còn xấu nhất một bước là Θ(n).
- Tổ hợp: nếu t là số vị trí cuối đã đạt giá trị tối đa thì bước đó tốn 2t + 1. Tổng các t trên mọi tổ hợp bằng C(n, k-1), từ đó ra công thức chính xác của chi phí trung bình. Khi k ≤ αn (α < 1) trung bình bị chặn bởi hằng số; khi k sát n thì tăng như Θ(n).
- Gray: mỗi bước đảo đúng 1 bit nên O(1) cả ở trường hợp xấu nhất.
- So sánh với số đo: mọi bộ đếm khớp công thức tuyệt đối; thời gian đo (ns mỗi phần tử) có cùng hình dạng với số phép toán (hệ số tương quan khoảng 0,97 với tổ hợp theo k).

### 5. Nghiên cứu (yêu cầu 4)
- Nguồn đã đọc: D. E. Knuth, The Art of Computer Programming, Vol. 4A: Combinatorial Algorithms, Part 1, mục 7.2.1.2, 7.2.1.1  và 7.2.1.3
- Bộ sinh: hoán vị plain changes.
- Lý do chọn: Em chọn hoán vị plain changes vì đây là cách sinh hoán vị khác hẳn Algorithm L mà em đã cài: mỗi bước chỉ đổi chỗ đúng hai phần tử kề nhau thay vì đảo cả đoạn đuôi. Tính chất này kiểm tra trực tiếp được bằng chương trình, và giống tính chất "mỗi bước đổi đúng một bit" của mã Gray em đã cài cho bộ sinh tập con..
- Tính chất đã tái hiện bằng chương trình research/plain_changes.cpp: (A) hai hoán vị liên tiếp khác nhau đúng một phép đổi chỗ hai phần tử kề nhau; (B) đủ n! hoán vị không trùng; (C) đúng n! - 1 lần đổi chỗ. Kiểm tra đạt với n từ 1 đến 9 (n = 9: 362880 hoán vị, 362879 lần đổi chỗ).
- So sánh với Algorithm L: bản plain changes em cài đơn giản đổi chỗ đúng 1 lần mỗi bước nhưng phải quét cả mảng để tìm phần tử di động nên chi phí tăng theo n (n = 9 cho khoảng 10,1 phép toán mỗi hoán vị), trong khi Algorithm L khoảng 2,62 và không đổi theo n.
- Do tài liệu khá khó tìm đối với em, nên em chỉ tìm được một link để đọc: https://seriouscomputerist.atariverse.com/media/pdf/book/Art%20of%20Computer%20Programming%20-%20Volume%204A%20(Combinatorial%20Algorithms%20-%20Part%201).pdf

### 6. Khó khăn
- Khó tìm sách TAOCP
- Số phép toán chưa phản ánh trọn vẹn thời gian thật (các phép toán có giá khác nhau, ảnh hưởng của bộ nhớ đệm), nên em chỉ so sánh xu hướng giữa số phép toán và thời gian.
- Phần phân tích và kiểm tra em vẫn nhờ AI hỗ trợ nhiều.

### 7. Kế hoạch tuần 4
- CMake, mở rộng CLI (đếm, hoán vị đa tập, kiểm tra từng trường hợp).
- Viết báo cáo cuối: Self-Explanation cho từng yêu cầu, AI Usage Log đầy đủ, ôn bảo vệ vấn đáp.

### 8. Sử dụng AI
Em có dùng AI (Claude) hỗ trợ lập kế hoạch tuần 3, viết các chương trình đối chiếu công thức, bài ứng dụng và các tài liệu phân tích; khai báo chi tiết ở phần khai báo công cụ AI bên dưới và trong docs/AI_USAGE_LOG.md.