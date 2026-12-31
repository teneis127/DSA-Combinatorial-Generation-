# Báo cáo cuối kỳ - Combinatorial Generation: Permutations, Combinations, and Subsets

**Môn:** DASA240179E_01FIE - GVHD: Huỳnh Xuân Phụng
**Sinh viên:** Trần Nhật Tiến - MSSV 25110063 (làm cá nhân)
**Repo GitHub:** https://github.com/teneis127/DSA-Combinatorial-Generation-
**Tham khảo chính:** D. E. Knuth, The Art of Computer Programming, Vol. 4A, mục 7.2.1

## 1. Phát biểu lại bài toán

Cần cài đặt các bộ sinh tổ hợp (combinatorial generation): liệt kê **mọi** tổ hợp chập k, mọi tập con và mọi hoán vị của n phần tử, mỗi phần tử xuất hiện **đúng một lần** theo một thứ tự xác định, với chi phí mỗi phần tử càng nhỏ càng tốt (lý tưởng là O(1) amortized, tức O(1) tính trung bình trên toàn bộ dãy).

Vòng cuối đòi hỏi năm việc, tất cả bắt buộc:

1. **Tính đúng:** với mỗi bộ sinh, chứng minh bằng bất biến (hoặc kiểm tra vét cạn ở quy mô lớn) rằng mỗi phần tử được sinh đúng một lần, đúng thứ tự đã nêu; có kiểm thử tự động.
2. **Họ hoán vị:** thêm ít nhất một bộ sinh hoán vị; tổng số khớp n!, C(n,k), 2^n với n >= 10.
3. **Chi phí mỗi phần tử:** đo chi phí thực tế mỗi phần tử, so với nhận định O(1) amortized, chỉ ra phép toán chiếm chủ yếu.
4. **Nghiên cứu:** đọc TAOCP mục 7.2.1 (hoặc một bài khảo sát), tái hiện một tính chất của một bộ sinh chưa cài, và trích dẫn.
5. **Ứng dụng thực tế:** dùng một bộ sinh vào một việc thật và báo cáo làm được đến đâu trong ngân sách thời gian cố định.

Giữ giao diện dòng lệnh: in k phần tử đầu của mỗi dãy và chạy bộ kiểm thử.

## 2. Thiết kế

**Thư viện chỉ gồm header** (include/combgen.hpp), cả bốn bộ sinh dùng chung một giao diện: reset(), next() (trả về false khi hết), current(), stats(). Nhờ vậy bộ kiểm tra, CLI, benchmark và ứng dụng dùng chung một đoạn mã cho mọi bộ sinh.

| Bộ sinh | Lớp | Thứ tự | Ý tưởng mỗi bước |
|---|---|---|---|
| Tổ hợp C(n,k) | LexCombinations | từ điển | tìm vị trí phải nhất còn tăng được, tăng 1, điền phần đuôi liền tăng |
| Tập con 2^n | GraySubsets | mã Gray | đảo bit thấp nhất bằng 1 của chỉ số bước |
| Hoán vị n! | Permutations (Algorithm L) | từ điển | tìm j, tìm l, đổi chỗ, đảo đuôi; xử lý được cả dãy có phần tử trùng |
| Hoán vị n! | PlainChanges | plain changes | đổi chỗ đúng một cặp phần tử kề nhau |

Các quyết định thiết kế chính:

- **Đánh số từ 0**, tập con biểu diễn bằng mặt nạ bit 64 bit (n <= 62).
- **Bộ đếm phép toán (Stats) bật/tắt lúc biên dịch** bằng macro COMBGEN_STATS: bản bật dùng để đếm số phép toán (không phụ thuộc máy), bản tắt dùng để đo thời gian sạch, không bị nhiễu bởi chính việc đếm.
- **Kiểm tra độc lập (oracle):** mỗi bộ sinh được đối chiếu với một cách làm khác hẳn (duyệt mặt nạ bit, công thức i XOR (i >> 1), std::next_permutation), không chỉ kiểm tra các tính chất của chính nó.
- **Tách rõ phần đo và phần suy luận:** chương trình theory_check so từng bộ đếm với công thức chi phí chính xác.
- **Nâng cấp:** xếp hạng/giải mã xếp hạng (ranking.hpp) để nhảy thẳng tới phần tử thứ r, giao diện dòng lệnh mở rộng, build bằng CMake.

Sơ đồ tệp:

| Đường dẫn | Nội dung |
|---|---|
| include/combgen.hpp | bốn bộ sinh và bộ đếm phép toán |
| include/verify.hpp | kiểm tra tính chất, oracle, verify_all |
| include/ranking.hpp | rank và unrank cho tổ hợp, hoán vị, tập con Gray |
| src/main.cpp | giao diện dòng lệnh |
| tests/ | test_all.cpp, test_extra.cpp |
| bench/ | bench.cpp, theory_check.cpp, compare_perm.cpp |
| research/plain_changes.cpp | phần nghiên cứu |
| app/knapsack_gray.cpp | ứng dụng |
| docs/ | chứng minh, phân tích, nghiên cứu, ứng dụng, báo cáo từng tuần, nhật ký AI |

## 3. Tóm tắt phần tiếp nối vòng 1

Đề giả định vòng 1 (bộ sinh tổ hợp thứ tự từ điển, bộ sinh tập con mã Gray, CLI và benchmark) đã hoàn thành, nhưng em không có mã nguồn của vòng 1. Vì vậy ở tuần 1 em dựng lại toàn bộ phần nền này, đồng thời cài thêm bộ sinh hoán vị (yêu cầu 2) để theo kịp vòng cuối. Các khoảng trống vòng 1 để lại (chứng minh tính đúng, họ hoán vị) được đóng ở tuần 1 và 2.

## 4. Self-Explanation cho từng yêu cầu

### 4.1. Yêu cầu 1 - Tính đúng

**Em đã làm gì.** Em viết chứng minh bất biến cho ba bộ sinh chính (docs/proofs.md) và viết kiểm thử tự động (tests/test_all.cpp, include/verify.hpp).

**Giải thích bằng lời của em.**
- Mỗi chứng minh có bốn phần: bất biến, khởi tạo, duy trì, kết thúc. Với **tổ hợp**, bất biến là "sau mỗi lần next() trả về true, c là tổ hợp hợp lệ và là tổ hợp nhỏ nhất lớn hơn tổ hợp trước". Vị trí phải nhất còn tăng được là i thì mọi vị trí sau i đã ở giá trị tối đa nên chỉ đổi được tại i; tăng c[i] thêm 1 rồi điền phần đuôi liền tăng cho tổ hợp nhỏ nhất.
- Với **mã Gray**, phần tử thứ i là i XOR (i >> 1). Hai số liên tiếp i - 1 và i khác nhau ở các bit từ 0 đến t (t là vị trí bit thấp nhất bằng 1 của i), và sau phép XOR với phần dịch phải chỉ còn đúng bit t thay đổi. Phép i thành i XOR (i >> 1) là song ánh trên [0, 2^n) nên mỗi tập con xuất hiện đúng một lần.
- Với **Algorithm L**, đoạn đuôi sau vị trí j không tăng nên đã là cách xếp lớn nhất của nó; vì vậy phải tăng a[j] lên giá trị nhỏ nhất lớn hơn trong đuôi (chọn l lớn nhất để đuôi vẫn không tăng), rồi đảo đuôi để về cách xếp nhỏ nhất. Dùng so sánh không nghiêm ngặt nên đúng cả với dãy có phần tử trùng.
- Cả ba dùng chung một bổ đề: nếu mỗi phần tử là kế tiếp ngay sau phần tử trước trong một tập hữu hạn có thứ tự toàn phần, bắt đầu từ phần tử nhỏ nhất, thì dãy duyệt đủ mọi phần tử đúng một lần rồi dừng.
- Kiểm thử không chỉ kiểm tra tính chất của chính bộ sinh mà còn đối chiếu với một cách làm khác (oracle): tổ hợp với duyệt mặt nạ bit, Gray với công thức, hoán vị với std::next_permutation. 

**Bằng chứng.** test_all: 13/13 nhóm; test_extra: 11/11; ctest: 5/5 kiểm thử; mọi nhóm trong verify_all đều PASS.

**AI hỗ trợ và phần em tự làm.** AI nhận xét và chỉ ra chỗ thiếu chặt chẽ trong bản chứng minh em viết cho tổ hợp và Algorithm L, viết bản chứng minh mẫu cho Gray và code tham khảo cho phần kiểm tra độc lập. Em tự viết các bản chứng minh, sửa theo nhận xét, tự chạy, sửa lỗi biên dịch.

### 4.2. Yêu cầu 2 - Họ hoán vị

**Em đã làm gì.** Cài Algorithm L (lớp Permutations), kiểm tra tổng số khớp n! và các tổng số khác ở quy mô n >= 10.

**Giải thích bằng lời của em.** Mỗi bước có bốn việc: tìm j là chỉ số lớn nhất mà a[j] < a[j+1]; tìm l là chỉ số lớn nhất mà a[j] < a[l]; đổi chỗ a[j] và a[l]; đảo đoạn từ j+1 đến hết. Nếu không có j thì đã hết. Vì đuôi sau j giảm dần nên đảo ngược là đủ, không cần sắp xếp lại. Dùng điều kiện so sánh không nghiêm ngặt nên với dãy có phần tử trùng thuật toán sinh các hoán vị phân biệt, không lặp (ví dụ {1,1,2,2,3} cho đúng 30 hoán vị).

**Bằng chứng.** Hoán vị n = 10 (3.628.800) và n = 11 (39.916.800) đối chiếu từng bước với std::next_permutation; tổ hợp C(20,10) = 184.756 và C(25,12) = 5.200.300 đối chiếu với oracle; tập con Gray n = 24 (16.777.216 tập con) đối chiếu với công thức; đa tập: {1,1,2,2,3} cho 30, {7,7,7} cho 1.

**AI hỗ trợ và phần em tự làm.** AI hướng dẫn code Algorithm L trong tuần 1; em viết theo hướng dẫn, tự dò tay n = 3 và tự giải thích được vì sao đảo đuôi.

### 4.3. Yêu cầu 3 - Chi phí mỗi phần tử

**Em đã làm gì.** Thêm bộ đếm phép toán chi tiết; đo số phép toán và thời gian ở hai kiểu biên dịch; suy ra công thức chính xác của chi phí và kiểm tra rằng từng bộ đếm đo được bằng đúng công thức (bench/theory_check.cpp, docs/ANALYSIS.md).

**Giải thích bằng lời của em.**
- **Gray:** mỗi bước chỉ tìm bit thấp nhất bằng 1 rồi đảo bit đó, nên đúng 1 phép toán, O(1) cả ở trường hợp xấu nhất.
- **Hoán vị:** gọi s là độ dài đuôi không tăng dài nhất. Xác suất đuôi s phần tử cuối không tăng là 1/s!, nên s trung bình tiến về e - 1. Mỗi bước tốn s - 1 lần lùi tìm j, trung bình (s - 1)/2 lần lùi tìm l, 1 lần đổi chỗ, ⌊s/2⌋ lần hoán đổi khi đảo đuôi. Cộng lại tiến về 1,5(e - 2) + cosh(1) ≈ 2,6205, không phụ thuộc n, nên là O(1) amortized. Xấu nhất một bước là 2n - 3 + ⌊(n-1)/2⌋ = Θ(n). Phép hoán đổi chiếm nhiều nhất (khoảng 59%, riêng phép đổi a[j] với a[l] khoảng 38%).
- **Tổ hợp:** nếu t là số vị trí cuối đã ở giá trị tối đa thì bước đó tốn 2t + 1. Tổng các t trên mọi tổ hợp bằng C(n, k-1), nên chi phí trung bình đúng bằng 1 + 2k/(n - k + 1) - (k + 1)/C(n,k). Khi k <= αn với α < 1 thì bị chặn bởi hằng số, còn khi k sát n thì tăng như Θ(n). Xấu nhất một bước là 2k - 1.
- Số phép toán không phụ thuộc máy nên dùng để so sánh với lý thuyết; thời gian thật đo ở kiểu biên dịch tắt bộ đếm, và có cùng hình dạng với số phép toán (hệ số tương quan khoảng 0,97 với tổ hợp theo k).

**Bằng chứng.** theory_check: mọi bộ đếm khớp công thức tuyệt đối (hoán vị n = 3 đến 11, tổ hợp 12 cấu hình đến C(26,13)); bảng ở results/ (ops.csv, time.csv). Ví dụ hoán vị n = 10: số lần lùi tìm j đo được 2.606.501 bằng công thức.

| Bộ sinh | Chi phí trung bình mỗi phần tử | Xấu nhất một phần tử |
|---|---|---|
| Tập con Gray | 1 | 1 |
| Hoán vị (Algorithm L) | tiến về 2,6205 | 2n - 3 + ⌊(n-1)/2⌋ |
| Tổ hợp C(n,k) | 1 + 2k/(n-k+1) - (k+1)/C(n,k) | 2k - 1 |

**AI hỗ trợ và phần em tự làm.** AI viết khung công thức, hướng dẫn viết chương trình theory_check và bench; em viết chương trình theo hướng dẫn, tự suy lại ít nhất một công thức trên giấy, chạy và đối chiếu số trên máy em, tự viết phần nhận xét.

### 4.4. Yêu cầu 4 - Nghiên cứu

**Em đã làm gì.** Em chọn hoán vị plain changes (Steinhaus-Johnson-Trotter), là bộ sinh chưa có trong ba bộ sinh chính, và tái hiện tính chất: (A) hai hoán vị liên tiếp khác nhau bằng đúng một phép đổi chỗ hai phần tử kề nhau; (B) đủ n! hoán vị không trùng; (C) đúng n! - 1 lần đổi chỗ (research/plain_changes.cpp, tests/test_extra.cpp).

**Nguồn.** D. E. Knuth, The Art of Computer Programming, Vol. 4A: Combinatorial Algorithms, Part 1, Addison-Wesley, Sec. 7.2.1.2, Sec. 7.2.1.1, Sec. 7.2.1.3

**Giải thích bằng lời của em.** Mỗi giá trị có một hướng đi. Mỗi bước chọn phần tử di động lớn nhất (hàng xóm theo hướng của nó nhỏ hơn nó), đổi chỗ với hàng xóm đó, rồi đảo hướng mọi giá trị lớn hơn nó. Kiểm tra (A), (B), (C) đều đạt: research/plain_changes.cpp với n từ 1 đến 9, tests/test_extra.cpp (bản trong thư viện) với n từ 0 đến 9. So với Algorithm L: plain changes đổi chỗ đúng một lần mỗi bước, nhưng bản em cài quét cả mảng để tìm phần tử di động nên chi phí tăng theo n (khoảng n + 1 phép toán), trong khi Algorithm L giữ ở khoảng 2,62.

**Bằng chứng.** plain_changes.exe: 9 dòng PASS; compare_perm.exe: thời gian mỗi hoán vị của Algorithm L gần như không đổi theo n còn plain changes tăng theo n.

### 4.5. Yêu cầu 5 - Ứng dụng thực tế

**Em đã làm gì.** Dùng bộ sinh tập con mã Gray để duyệt vét cạn bài toán chọn tập con tối ưu (cái túi 0/1, có cấu trúc giống bài toán chọn tập đặc trưng tốt nhất), so với cách duyệt thông thường, và đo trong ngân sách thời gian cố định (app/knapsack_gray.cpp, docs/APPLICATION.md).

**Giải thích bằng lời của em.** Trong mã Gray hai tập con liên tiếp khác nhau đúng một món, nên khi chuyển sang tập tiếp theo chỉ cần cộng hoặc trừ khối lượng và giá trị của một món (O(1)), còn cách thông thường phải tính lại tổng từ đầu. Mọi kết quả duyệt xong đều được đối chiếu với quy hoạch động.

**Kết quả (đo trên máy em, ngân sách 2 giây mỗi lần chạy).** Gray duyệt xong đến n = 30, cách thông thường đến n = 27; ở n = 27 Gray nhanh hơn khoảng 6,2 lần; mọi kết quả khớp quy hoạch động. Mỗi lần n tăng 1 thì số tập con gấp đôi nên ngân sách gấp đôi chỉ thêm 1 đơn vị n. 

Kết quả em chạy:
N lon nhat duyet XONG trong 2.0 giay:  Gray = 30,  Naive = 27
Tai n = 27 (n lon nhat ca hai cach deu xong): Gray nhanh gap 6.2 lan so voi Naive
Moi ket qua duyet xong deu KHOP quy hoach dong.

**Hạn chế.** Cái túi 0/1 có quy hoạch động giải nhanh hơn nhiều; bài này minh họa cách dùng bộ sinh, không phải cách giải tốt nhất. Dữ liệu là dữ liệu giả lập cố định.

## 5. Phân tích độ phức tạp (tóm tắt, chi tiết ở docs/ANALYSIS.md)

| Bộ sinh | Số phần tử | Chi phí TB mỗi phần tử | Xấu nhất | Tổng thời gian | O(1) amortized? |
|---|---|---|---|---|---|
| Tập con Gray | 2^n | 1 | 1 | Θ(2^n) | có (và O(1) xấu nhất) |
| Hoán vị Algorithm L | n! | tiến về 2,6205 | Θ(n) | Θ(n!) | có |
| Tổ hợp | C(n,k) | 1 + 2k/(n-k+1) - (k+1)/C(n,k) | 2k - 1 | C(n,k)(1 + 2k/(n-k+1)) | chỉ khi k không quá gần n |
| Plain changes (bản em cài) | n! | khoảng n + 1 | Θ(n) | Θ(n · n!) | không |

Nhận định O(1) amortized: đúng với Gray và hoán vị Algorithm L, đúng với tổ hợp khi k <= αn (α < 1), không đúng với tổ hợp khi k sát n và với bản plain changes đơn giản của em. Số phép toán giải thích thời gian khá tốt nhưng không phản ánh trọn vẹn (các phép toán có giá khác nhau, ảnh hưởng của bộ nhớ đệm).

## 6. Bằng chứng kiểm thử

| Kiểm thử | Kết quả |
|---|---|
| test_all (hand-trace, edge case, quy mô lớn, oracle) | 13/13 nhóm đạt |
| test_extra (rank/unrank, plain changes) | 11/11 đạt |
| ctest (build bằng CMake) | 5/5 đạt |
| theory_check (công thức chi phí so với số đo) | toàn bộ khớp tuyệt đối |
| plain_changes | 9 dòng PASS (n = 1 đến 9) |
| knapsack_gray | mọi kết quả khớp quy hoạch động |

Các trường hợp biên đã kiểm tra: C(0,0), k = 0, k = n, k > n, tập con n = 0, hoán vị n = 0 và n = 1, dãy toàn phần tử trùng, đa tập {1,1,2,2,3}.


## 7. Nghiên cứu và tài liệu tham khảo

D. E. Knuth, The Art of Computer Programming, Vol. 4A: Combinatorial Algorithms, Part 1. Addison-Wesley, Sec. 7.2.1.1, 7.2.1.2, 7.2.1.3.

## 8. Cải tiến thêm so với yêu cầu tối thiểu

- **Xếp hạng và giải mã xếp hạng** (include/ranking.hpp): nhảy thẳng tới phần tử thứ r của dãy tổ hợp (O(n) bước dùng bảng C(n,k)), hoán vị (O(n^2), hệ đếm giai thừa, n <= 20) và tập con Gray (O(1) và O(log n), công thức i XOR (i >> 1) và XOR tiền tố). Kiểm tra khớp thứ tự của bộ sinh và vòng tròn rank/unrank với 2000 chỉ số ngẫu nhiên ở n = 20 (hoán vị) và C(62,31).
- **Bộ sinh plain changes** tích hợp vào thư viện với cùng giao diện, kèm kiểm tra tính chất và so sánh thời gian với Algorithm L (bench/compare_perm.cpp).
- **Giao diện dòng lệnh mở rộng:** đếm (count), xếp hạng (rank, unrank), hoán vị đa tập (multiperm), kiểm tra từng trường hợp (verify comb|gray|perm|multi), báo lỗi rõ ràng khi nhập sai, từ chối sinh quá 4 tỷ phần tử.
- **CMake:** một lệnh build toàn bộ và ctest chạy tự động năm kiểm thử.
- **Kiểm chứng công thức chi phí bằng chương trình** (theory_check), không chỉ đo bằng benchmark.

## 9. Nhật ký sử dụng AI

Chi tiết ở docs/AI_USAGE_LOG.md và ở phần khai báo AI của form nộp. Tóm tắt: em dùng Claude (Anthropic) để lập kế hoạch, nhận xét bài làm, viết mã nguồn tham khảo, soạn tài liệu và hướng dẫn gỡ lỗi. Phần em tự thực hiện: chứng minh bất biến cho tổ hợp và Algorithm L, viết, chạy và gỡ lỗi mọi chương trình trên máy em, đo số liệu, đọc tài liệu TAOCP và ghi chú, viết nhận xét, đưa lên GitHub.