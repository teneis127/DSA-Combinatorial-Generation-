# Báo cáo tiến độ Tuần 2

**Đề tài:** Combinatorial Generation: Permutations, Combinations, and Subsets
**Môn:** DASA240179E_01FIE - GVHD: Huỳnh Xuân Phụng
**Sinh viên:** [Trần Nhật Tiến] - MSSV [25110063]
**Repo GitHub:** [LINK REPO] (tag week2-report)

## 1. Mục tiêu tuần 2

Hoàn thiện bằng chứng về tính đúng của ba bộ sinh, dựng benchmark để đo chi phí mỗi phần tử, và bắt đầu phần nghiên cứu TAOCP.

## 2. Việc đã làm

- Viết chứng minh bất biến đầy đủ cho ba bộ sinh (tổ hợp thứ tự từ điển, tập con mã Gray, hoán vị Algorithm L), kèm bổ đề chung về chuỗi kế tiếp và tính dừng (docs/PROOFS.md).
- Làm bộ đếm phép toán bật/tắt được lúc biên dịch (macro COMBGEN_STATS) để đo số phép toán và đo thời gian tách riêng, không làm nhiễu nhau.
- Thêm các phép kiểm tra độc lập (oracle):
  - Tổ hợp: đối chiếu từng phần tử với cách duyệt mặt nạ bit, n ≤ 14 và hai ca lớn C(20,10), C(25,12).
  - Tập con Gray: đối chiếu với công thức i XOR (i dịch phải 1 bit), n ≤ 20 và n = 24.
  - Hoán vị: đối chiếu từng bước với std::next_permutation, n ≤ 11, kể cả dãy có phần tử trùng (đối chiếu thêm tổng số theo công thức đa tập).
- Viết lại verify_all: mỗi nhóm kiểm tra in một dòng tóm tắt; toàn bộ test đạt (13/13 nhóm).
- Viết chương trình bench.cpp đo chi phí mỗi phần tử ở hai chế độ (đếm phép toán, đo thời gian), kết quả nằm trong thư mục results.
- Nghiên cứu: đã chọn tính chất hoán vị plain changes và đã tái hiện tính chất bằng chương trình research/plain_changes.cpp; xem mục 5.

## 3. Kết quả đo chi phí

Số phép toán lấy từ ops.csv, thời gian lấy từ time.csv (đo trên máy em, lấy lần chạy nhanh nhất trong 5 lần).

| Bộ sinh | Tham số | Số phần tử | Phép toán TB mỗi phần tử | Lớn nhất một phần tử | Thời gian (ns mỗi phần tử) |
|---|---|---|---|---|---|
| Tập con Gray | n = 22 | 4194304 | 1 | 1 | 0,54 |
| Hoán vị | n = 10 | 3628800 | 2,62 | 21 | 2,78 |
| Hoán vị | n = 11 | 39916800 | 2,62 | 24 | 3,43 |
| Tổ hợp | n = 24, k = 12 | 2704156 | 2,85 | 23 | 2,91 |
| Tổ hợp | n = 24, k = 23 | 24 | 23 | 45 | 12,5 (ít phần tử, kém ổn định) |


## 4. Nhận xét thực nghiệm

**Tập con Gray.** Bộ sinh tập con mã Gray tốn đúng 1 phép toán cho mỗi phần tử, cả trung bình lẫn xấu nhất: với n từ 10 đến 26, trung bình xấp xỉ 1 và giá trị lớn nhất bằng 1. Mỗi bước chỉ tìm bit thấp nhất bằng 1 của chỉ số bằng một lệnh đếm bit 0 ở cuối rồi đảo đúng bit đó, không có vòng lặp phụ thuộc n, nên nhận định O(1) đúng ngay ở mức xấu nhất. Thời gian đo được khoảng 0,45 đến 0,55 ns mỗi phần tử, thấp nhất trong ba bộ sinh và gần như không đổi theo n. Hạn chế: em chỉ đếm phép toán bên trong next(), chưa tính chi phí xử lý từng tập con, và n tối đa là 62 do dùng mặt nạ 64 bit.

**Hoán vị (Algorithm L).** Số phép toán trung bình ổn định ở khoảng 2,62 khi n từ 7 đến 11, trong khi chi phí lớn nhất của một phần tử tăng từ 6 (n = 4) lên 24 (n = 11) (biểu đồ 2). Chi phí lớn xuất hiện khi đoạn đuôi cần đảo dài, nhưng trường hợp này hiếm nên trung bình vẫn nhỏ: số liệu phù hợp với O(1) amortized, còn xấu nhất của một bước là O(n). Ở n = 10 có khoảng 5,6 triệu lần hoán đổi so với 3,9 triệu lần dịch chỉ số khi quét, nên hoán đổi (chủ yếu trong vòng đảo đuôi) là phép toán chiếm nhiều nhất. Thời gian đo khoảng 2,7 đến 4,2 ns mỗi phần tử và không tăng rõ rệt theo n, khớp với số phép toán trung bình không đổi, tuy số đo có nhiễu. Hạn chế: mới đo đến n = 11 và chưa tách riêng chi phí của ba bước (tìm j, tìm l, đảo đuôi).

**Tổ hợp.** Chi phí phụ thuộc mạnh vào k. Khi k = n/2 và n tăng từ 10 đến 26, trung bình tăng rất chậm từ 2,64 lên 2,86 và có vẻ tiến về một hằng số, ủng hộ nhận định O(1) amortized. Nhưng với n = 24 cố định, trung bình tăng từ 1 (k = 1) lên 2,85 (k = 12) rồi vọt lên 23 (k = 23), còn chi phí lớn nhất của một phần tử luôn bằng 2k - 1 (biểu đồ 1). Em giải thích là khi k gần n, hầu hết các vị trí đã ở giá trị tối đa nên vòng tìm vị trí phải nhất phải đi qua gần hết mảng, và phần đuôi cần điền lại cũng gần hết. Thời gian đo có cùng hình dạng với số phép toán: phẳng quanh 2,8 đến 3,6 ns khi k từ 3 đến 16, rồi tăng lên 12,5 ns ở k = 23 (biểu đồ 3). Phép toán chiếm chủ yếu là các bước dịch chỉ số và gán lại phần đuôi, không có hoán đổi. Kết luận: O(1) amortized chỉ đúng khi k không quá gần n. Hạn chế: em chưa chứng minh điều này bằng toán, phần quét k chỉ đo ở n = 24, và các cấu hình k = 1, 2, 22, 23 chỉ có 24 đến 276 phần tử nên số đo thời gian kém ổn định.

## 5. Nghiên cứu (yêu cầu 4)

- Bộ sinh chưa cài được chọn: hoán vị plain changes .
- Tính chất cần tái hiện: hai hoán vị liên tiếp khác nhau bằng đúng một phép đổi chỗ hai phần tử kề nhau, và sinh đủ n! hoán vị không trùng.
- Lý do chọn: Em chọn hoán vị plain changes vì đây là cách sinh hoán vị khác hẳn Algorithm L mà em đã cài: mỗi bước chỉ đổi chỗ đúng hai phần tử kề nhau thay vì đảo cả đoạn đuôi. Tính chất này kiểm tra trực tiếp được bằng chương trình, và giống tính chất "mỗi bước đổi đúng một bit" của mã Gray em đã cài cho bộ sinh tập con.
- Tình trạng: đã tái hiện, chương trình kiểm tra đạt với n = 1 đến 9 

## 6. Khó khăn

Em gặp khá nhiều lỗi nhỏ trong quá trình viết. Ví dụ: lỗi trùng định nghĩa hàm verify_gray_formula trong verify.hpp, lỗi thiếu khai báo finish trong verify_all...

## 7. Kế hoạch tuần 3

- Tách đếm từng loại phép toán của hoán vị (quét tìm j, quét tìm l, đảo đuôi) để chỉ rõ phép toán chiếm chủ yếu.
- Lý giải bằng toán vì sao chi phí tổ hợp tăng khi k gần n, đối chiếu với điều TAOCP nói về thuật toán.
- Hoàn thành phần nghiên cứu (tái hiện tính chất, trích dẫn đầy đủ).
- Làm bài ứng dụng thực tế (yêu cầu 5) và đo trong một ngân sách thời gian cố định.

## 8. Sử dụng AI

Em có dùng AI (Claude); khai báo chi tiết trong form nộp báo cáo và trong docs/AI_USAGE_LOG.md.