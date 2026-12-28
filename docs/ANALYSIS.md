# Phân tích độ phức tạp

Phần này trả lời yêu cầu bắt buộc của đề: nêu thời gian mỗi phần tử sinh ra (lý tưởng là O(1) amortized), tổng thời gian sinh, và so sánh nhận định đó với số đo.

## 0. Quy ước

- **Phép toán** là mỗi lần dịch chỉ số, gán lại phần tử hoặc hoán đổi hai phần tử bên trong hàm next(). Chi phí in hoặc sao chép phần tử ra ngoài **không tính** (nếu phải ghi rõ cả phần tử ra thì mỗi phần tử còn tốn thêm tối thiểu bằng kích thước của nó, độc lập với thuật toán).
- **Chi phí mỗi phần tử** là số phép toán chia cho số phần tử sinh ra (trung bình, hay còn gọi amortized). **Xấu nhất** là số phép toán lớn nhất của một lần gọi next().
- **Tổng thời gian sinh** = số phần tử × chi phí trung bình mỗi phần tử.
- Mọi công thức dưới đây được **kiểm tra bằng chương trình** bench/theory_check.cpp: số đếm đo được bằng đúng công thức, từng đơn vị (kết quả ở results/theory_check.txt).

## 1. Bảng tổng hợp

| Bộ sinh | Số phần tử | Chi phí trung bình mỗi phần tử | Xấu nhất một phần tử | Tổng thời gian sinh | O(1) amortized? |
|---|---|---|---|---|---|
| Tập con mã Gray | 2^n | đúng 1 | 1 | Θ(2^n) | Có, và còn O(1) ở mức xấu nhất |
| Hoán vị (Algorithm L) | n! | tiến về 1,5(e - 2) + cosh(1) ≈ 2,6205 khi n lớn | 2n - 3 + ⌊(n-1)/2⌋ = Θ(n) | Θ(n!) | Có, nhưng xấu nhất một bước là Θ(n) |
| Tổ hợp C(n,k) | C(n,k) | 1 + 2k/(n-k+1) - (k+1)/C(n,k) | 2k - 1 | C(n,k) · (1 + 2k/(n-k+1)) | Chỉ khi k không quá gần n |

## 2. Tập con mã Gray

Mỗi bước (từ phần tử thứ i-1 sang i) chỉ làm một việc: tìm bit thấp nhất bằng 1 của i (một lệnh đếm bit 0 ở cuối) rồi đảo đúng bit đó. Không có vòng lặp nào phụ thuộc vào n, nên chi phí là đúng 1 phép toán ở mọi bước. Vì vậy O(1) đúng ở **trường hợp xấu nhất**, mạnh hơn O(1) amortized. Tổng thời gian Θ(2^n).

Đo được: trung bình 1,00 và lớn nhất 1 với mọi n từ 10 đến 26.

## 3. Hoán vị (Algorithm L)

Gọi s là độ dài đoạn đuôi không tăng dài nhất của hoán vị hiện tại (s ≥ 1). Một bước của thuật toán tốn:

- tìm j: lùi chỉ số s - 1 lần,
- tìm l: lùi r lần, với r là số phần tử trong đuôi nhỏ hơn a[j] (0 ≤ r ≤ s - 1),
- đổi chỗ a[j] và a[l]: đúng 1 lần,
- đảo đuôi: ⌊s/2⌋ lần hoán đổi.

**Phân bố của s.** Đuôi s phần tử cuối không tăng với xác suất 1/s! (đó là một trong s! cách xếp), nên số hoán vị có s ≥ m là n!/m!. Do đó số hoán vị có đuôi dài **đúng** s là N_s = n!/s! - n!/(s+1)! với s < n, và N_n = 1.

**Phân bố của r.** Với s cố định, a[j] có thể là bất kỳ giá trị nào trong s + 1 phần tử cuối trừ giá trị lớn nhất, và mỗi giá trị cho đúng một cách xếp, nên r nhận mỗi giá trị 0, 1, ..., s - 1 với số lần bằng nhau. Do đó trung bình của r là (s - 1)/2.

**Chi phí trung bình.** Vì E[s] = Σ 1/m! (m từ 1 đến n) → e - 1:

| Phép toán | Trung bình mỗi phần tử | Giá trị khi n lớn |
|---|---|---|
| lùi chỉ số tìm j | E[s] - 1 | e - 2 ≈ 0,7183 |
| lùi chỉ số tìm l | (E[s] - 1)/2 | (e - 2)/2 ≈ 0,3591 |
| đổi a[j] với a[l] | 1 | 1 |
| đảo đuôi | E[⌊s/2⌋] = Σ 1/(2m)! | cosh(1) - 1 ≈ 0,5431 |
| **Tổng** | | **1,5(e - 2) + cosh(1) ≈ 2,6205** |

Chi phí trung bình **không phụ thuộc n** (khi n lớn), nên là O(1) amortized. Phép toán chiếm nhiều nhất là việc **đổi chỗ** (1 + 0,5431 trong 2,6205, tức khoảng 59%), trong đó phép đổi a[j] với a[l] một mình chiếm khoảng 38% (ở n = 10).

**Xấu nhất một bước.** Khi s = n - 1 và r = n - 2, chi phí là (n - 2) + (n - 2) + 1 + ⌊(n-1)/2⌋ = 2n - 3 + ⌊(n-1)/2⌋ = Θ(n). Công thức này khớp với số đo: n = 4 đến 11 cho 6, 9, 11, 14, 16, 19, 21, 24.

**Tổng thời gian:** n! × 2,62 phép toán = Θ(n!).

## 4. Tổ hợp C(n,k)

Mỗi bước, gọi t là số vị trí ở **cuối** đã đạt giá trị tối đa (c[p] = n - k + p). Chi phí của bước đó là:

- vòng while lùi qua t vị trí: t phép toán,
- tăng c[i]: 1 phép toán,
- điền lại phần đuôi: t phép toán.

Tổng 2t + 1. **Xấu nhất** khi t = k - 1: chi phí 2k - 1.

**Phân bố của t.** Số tổ hợp có ít nhất m vị trí cuối đã tối đa là số tổ hợp chứa m phần tử lớn nhất {n-m, ..., n-1}, tức C(n-m, k-m). Cộng theo m (đẳng thức "cây gậy khúc côn cầu" Σ C(a + j, j) = C(a + r + 1, r)) cho tổng các t trên mọi tổ hợp bằng C(n, k-1).

**Kết quả chính xác** (tính cả lần gọi cuối cùng báo hết):

- số lần lùi chỉ số = C(n, k-1),
- số lần tăng c[i] = C(n, k) - 1,
- số lần điền lại = C(n, k-1) - k,
- chi phí trung bình mỗi phần tử = **1 + 2k/(n - k + 1) - (k + 1)/C(n, k)**.

Từ công thức: nếu k ≤ αn với một hằng số α < 1 thì trung bình bị chặn bởi hằng số 1 + 2α/(1 - α) (ví dụ α = 1/2 cho tối đa khoảng 3), nên là O(1) amortized. Nhưng nếu n - k là hằng số (k sát n) thì trung bình ≈ 2k/(n - k + 1) = Θ(n). Ví dụ k = n - 1 cho trung bình n - 1 (n = 24 cho 23, khớp số đo).

**Tổng thời gian:** C(n,k) × (1 + 2k/(n - k + 1)).

## 5. So sánh với số đo

[Bảng và nhận xét dưới đây bạn kiểm tra lại với file results/theory_check.txt trên máy bạn.]

| Kiểm tra | Công thức | Số đo | Kết quả |
|---|---|---|---|
| Tổ hợp (24, 12): trung bình | 2,84615 | 2,84615 | Khớp |
| Tổ hợp (24, 23): trung bình | 23 | 23 | Khớp |
| Tổ hợp (26, 13): trung bình | 2,85714 | 2,85714 | Khớp |
| Hoán vị n = 10: lùi tìm j | 2.606.501 | 2.606.501 | Khớp tuyệt đối |
| Hoán vị n = 10: lùi tìm l | 1.303.246 | 1.303.246 | Khớp tuyệt đối |
| Hoán vị n = 10: hoán đổi khi đảo đuôi | 1.970.726 | 1.970.726 | Khớp tuyệt đối |
| Hoán vị: trung bình tổng, n = 10 | 2,6205 | 2,6205 | Khớp |

Thời gian đo (time.csv) có cùng hình dạng với số phép toán: tương quan khoảng 0,97 giữa ns mỗi phần tử và số phép toán trung bình của tổ hợp theo k.

## 6. Hạn chế

- Số phép toán không phản ánh trọn vẹn thời gian thật: các phép toán có giá khác nhau (hoán đổi đắt hơn so sánh), bộ nhớ đệm (cache) và dự đoán rẽ nhánh cũng ảnh hưởng, nên chỉ so sánh **xu hướng**.
- Các cấu hình ít phần tử (ví dụ tổ hợp (24, 1) và (24, 23)) có số đo thời gian kém ổn định vì chi phí cố định của việc đo.
- Công thức hoán vị dùng giả thiết các phần tử đôi một khác nhau; với dãy có phần tử trùng, phân bố của s thay đổi nên chưa phân tích ở đây.
