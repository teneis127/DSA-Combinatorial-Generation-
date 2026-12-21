# Chứng minh tính đúng của ba bộ sinh

## Bổ đề chung
Trên tập hữu hạn S được sắp thứ tự toàn phần theo thứ tự từ điển, một chuỗi bắt đầu từ phần tử nhỏ nhất, mỗi bước tiến đến đúng phần tử kế tiếp trực tiếp và chỉ dừng khi đạt phần tử lớn nhất thì: chắc chắn dừng (vì S hữu hạn), không lặp (vì tăng ngặt) và không bỏ sót phần tử nào (nếu bỏ sót x, gọi s là phần tử lớn nhất trong chuỗi nhỏ hơn x thì s < x < s_kế_tiếp, mâu thuẫn tính kế tiếp trực tiếp). Do đó mỗi phần tử của S xuất hiện đúng 1 lần theo đúng thứ tự từ điển.

## 1. Bộ sinh tổ hợp (LexCombinations)
(Xét 1 ≤ k ≤ n; với k = 0 chỉ trả về đúng 1 tổ hợp rỗng rồi dừng.)

Bất biến. Lần gọi next() đầu tiên trả về true với c_ là tổ hợp hợp lệ nhỏ nhất. Từ lần gọi thứ hai trở đi, mỗi khi next() trả về true, c_ là tổ hợp hợp lệ (0 ≤ c_[0] < ... < c_[k-1] < n) và là tổ hợp nhỏ nhất theo thứ tự từ điển lớn hơn tổ hợp ngay trước đó.

Khởi tạo. Constructor gán c_[p] = p (p = 0..k-1). Lần gọi next() đầu tiên trả true với [0, 1, ..., k-1]: dãy này hợp lệ và là tổ hợp nhỏ nhất vì mọi tổ hợp hợp lệ x đều thỏa x[p] ≥ p.

Duy trì. Giả sử trước bước này c_ = c hợp lệ. Mọi tổ hợp hợp lệ x đều thỏa giới hạn trên x[p] ≤ n - k + p. Vòng while trong next() lùi i chừng nào c_[i] == n - k + i (vị trí i đã tối đa), nên khi dừng với i ≥ 0, i là vị trí phải nhất còn tăng được và mọi p > i đều đã tối đa (c[p] = n - k + p). Xét mọi tổ hợp x > c khác c đầu tiên ở vị trí p: không thể có p > i (vì sẽ vượt giới hạn trên), nên p ≤ i; nếu p < i thì x lớn hơn mọi tổ hợp giữ nguyên tiền tố c[0..i-1], do đó tổ hợp nhỏ nhất lớn hơn c bắt buộc có p = i. Code tăng ++c_[i] thành c'[i] = c[i] + 1 ≤ n - k + i (còn đủ chỗ cho k - 1 - i phần tử phía sau), rồi vòng for điền đuôi liền tăng c_[t] = c_[t-1] + 1. Dãy mới c' tăng ngặt với c'[k-1] ≤ n - 1 nên hợp lệ, và nhỏ nhất vì c'[i] tăng ít nhất (+1) còn phần đuôi tăng tối thiểu (+1 mỗi bước).

Kết thúc. next() dừng (trả false khi i < 0) đúng lúc c[p] = n - k + p với mọi p, tức tổ hợp lớn nhất [n-k, ..., n-1]. Theo Bổ đề chung, thuật toán chắc chắn dừng và sinh đúng C(n, k) tổ hợp, mỗi tổ hợp đúng 1 lần theo đúng thứ tự từ điển.

## 2. Bộ sinh tập con mã Gray (GraySubsets)
Bất biến. Sau lần gọi next() thứ i (i = 0, 1, ...), mask_ = g(i) với g(i) = i XOR (i >> 1).

Khởi tạo. i = 0: mask_ = 0 = g(0).

Duy trì. Giả sử mask_ = g(i-1). Gọi t là vị trí bit thấp nhất bằng 1 của i. Khi trừ 1, các bit 0..t của i đều đổi (bit t từ 1 thành 0, các bit thấp hơn từ 0 thành 1), các bit khác giữ nguyên. Vậy i XOR (i-1) = 2^(t+1) - 1. Dịch phải 1 bit thì (i>>1) XOR ((i-1)>>1) = 2^t - 1. Suy ra
g(i) XOR g(i-1) = (2^(t+1) - 1) XOR (2^t - 1) = 2^t.
Tức là g(i) khác g(i-1) đúng ở bit t. Đây chính là phép mask_ ^= (1ULL << t) trong code, nên mask_ = g(i).

Kết thúc. Hàm i ↦ g(i) là song ánh trên [0, 2^n): phép biến đổi ngược là i = g XOR (g>>1) XOR (g>>2) XOR ... (XOR tiền tố), nên hai i khác nhau cho hai g khác nhau, và g(i) < 2^n khi i < 2^n. Do đó 2^n lần sinh cho đúng 2^n tập con khác nhau, mỗi tập con xuất hiện đúng một lần, và hai tập liên tiếp khác nhau đúng 1 phần tử.

## 3. Bộ sinh hoán vị Algorithm L (Permutations)
Bất biến. Lần gọi next() đầu tiên trả về true với a_ là hoán vị nhỏ nhất của đa tập ban đầu. Từ lần gọi thứ hai trở đi, mỗi khi next() trả về true, a_ là hoán vị hợp lệ của đa tập đó và là hoán vị nhỏ nhất theo thứ tự từ điển lớn hơn hoán vị ngay trước đó.

Khởi tạo. Constructor dùng std::sort sắp a_ không giảm (a_[0] ≤ ... ≤ a_[n-1]). Lần gọi next() đầu tiên trả true với dãy này — đây là hoán vị nhỏ nhất theo thứ tự từ điển.

Duy trì. Giả sử trước bước này a_ = a hợp lệ; vì next() chỉ dùng std::swap nên đa tập phần tử luôn được bảo toàn. Vòng while thứ nhất tìm chỉ số j lớn nhất thỏa a[j] < a[j+1], nên đoạn đuôi a[j+1..n-1] đang xếp không tăng — tức đã là sắp xếp lớn nhất của đuôi. Do đó mọi hoán vị x > a phải khác a đầu tiên tại p ≤ j; tương tự trên, để nhỏ nhất thì bắt buộc p = j và x[j] là giá trị nhỏ nhất trong đuôi lớn hơn a[j]. Vòng while thứ hai quét ngược tìm l lớn nhất thỏa a[l] > a[j] — vì đuôi không tăng, a[l] chính là giá trị nhỏ nhất đó. Lệnh std::swap(a_[j], a_[l]) đưa a[l] lên vị trí j mà vẫn giữ đoạn đuôi j+1..n-1 không tăng (do a[l-1] ≥ a[l] > a[j]_cũ ≥ a[l+1]). Cuối cùng, vòng for hai con trỏ lo/hi đảo ngược đoạn đuôi thành không giảm — tức sắp xếp nhỏ nhất có thể của các phần tử còn lại. Vậy mảng mới a' là hoán vị nhỏ nhất lớn hơn a.

Kết thúc. next() dừng (trả false khi j < 0) đúng lúc toàn mảng không tăng (a[0] ≥ ... ≥ a[n-1]), tức hoán vị lớn nhất. Theo Bổ đề chung, thuật toán chắc chắn dừng và sinh mỗi hoán vị phân biệt đúng 1 lần theo đúng thứ tự từ điển.