# AI Usage Log

**Công cụ:** Claude (Anthropic), qua claude.ai
**Phiên bản / model:** Claude Sonnet 5.5
**Phạm vi sử dụng:** giải thích đề, lập kế hoạch, viết mã nguồn và tài liệu tuần 1, hướng dẫn build và gỡ lỗi, giải thích code.

## Nhật ký từng lần dùng

## TUẦN 1

| STT | Em hỏi AI | AI trả lời / tạo ra | Em đã làm gì với kết quả |
|---|---|---|---|
| 1 | Gửi đề tài, nhờ giải thích yêu cầu, lập kế hoạch tổng quát 4 tuần và kế hoạch chi tiết tuần 1 | Bảng giải thích 5 yêu cầu bắt buộc, sản phẩm phải nộp, kế hoạch 4 tuần, kế hoạch 7 ngày cho tuần 1 | Đọc và đối chiếu với đề trên hệ thống, quyết định làm đồ án cá nhân theo kế hoạch này |
| 2 | Hỏi nên viết bằng ngôn ngữ nào | Gợi ý C++ vì cần đo chi phí chính xác và chạy được quy mô lớn | Chọn C++ (Windows, VS Code, g++) |
| 3 | Báo chưa có mã nguồn vòng 1 do giảng viên chỉ giả định vòng 1 đã xong | Điều chỉnh kế hoạch: em tự dựng lại phần nền của vòng 1 trong tuần 1 | Đưa nội dung này vào báo cáo tuần 1 |
| 4 | Nhờ giúp hướng dẫn chi tiết cách để viết chương trình, logic của các phần code để có thể tự viết | Lộ trình 7 giai đoạn hướng dẫn | Tải về, biên dịch được test_all.exe và combgen.exe trên máy em |
| 5 | Nhờ sửa các lỗi gặp trong quá trình viết | Giải thích các lỗi đó là gì, nguyên nhân gây ra và cách khắc phục lỗi | Tìm hiểu nguyên nhân và sửa lỗi theo hướng dẫn |
| 6 | Nhờ nhận xét tổng quát lại sau khi đã viết xong | Nhận xét chi tiết và những chỗ có thể cải thiện | Tiếp thu nhận xét |
| 7 | Nhờ hướng dẫn viết báo cáo tuần 1 sao cho chỉnh chu | Bản hướng dẫn cách viết chỉnh chu | Hoàn thiện báo cáo |

## TUẦN 2

| STT | Em hỏi AI | AI trả lời / tạo ra | Em đã làm gì với kết quả |
|---|---|---|---|
| 1 | Nhờ phân tích, thiết kế và lập kế hoạch tuần 2 | Phân tích mục tiêu tuần 2, thiết kế thay đổi | Đọc và làm theo kế hoạch|
| 2 | Gửi bản chứng minh bất biến em tự viết cho bộ sinh tổ hợp và Algorithm L, nhờ nhận xét | Nhận xét chỉ ra các chỗ cần bổ sung (bất biến cho lần gọi đầu tiên, lý do đổi đúng vị trí i, bổ đề chuỗi kế tiếp và tính dừng, khớp tên với code, định dạng) | Sửa lại bản chứng minh theo nhận xét |
| 3 | Nhờ hướng dẫn thêm macro bật/tắt bộ đếm phép toán | Hướng dẫn sửa combgen.hpp (macro COMBGEN_STATS, 14 chỗ đổi sang CG_COUNT) | Em tự sửa theo hướng dẫn rồi đối chiếu với bản tham khảo; biên dịch hai kiểu và đối chiếu kết quả với tuần 1 |
| 4 | Nhờ hướng dẫn phần kiểm tra độc lập (oracle tổ hợp, đối chiếu công thức Gray, hoán vị có phần tử trùng, gom nhóm kết quả) | Khung code và giải thích ý tưởng từng bước | Viết các hàm kiểm tra theo khung, chạy test_all đạt 13/13 |
| 5 | Nhờ hướng dẫn viết chương trình benchmark | Khung hướng dẫn viết chương trình benchmark; | Viết và chạy bench trên máy, đối chiếu số phép toán với bảng đáp án |
| 6 | Nhờ gợi ý chọn tính chất cho phần nghiên cứu (yêu cầu 4) | Gợi ý hoán vị plain changes (mục 7.2.1.2 theo tài liệu thứ cấp); chương trình plain_changes.cpp kiểm tra tính chất đổi chỗ hai phần tử kề nhau với n = 1 đến 9 | Em đọc sách và em chạy chương trình trên máy em |

## TUẦN 3

| STT | Em hỏi AI | AI trả lời / tạo ra | Em đã làm gì với kết quả |
|---|---|---|---|
| 1 | Nhờ hướng dẫn từng bước làm hết tuần 3 | Kế hoạch tuần 3 (tách phép toán, lý giải bằng toán, nghiên cứu, ứng dụng); hướng dẫn chi tiết để làm | Đọc và làm theo kế hoạch|
| 2 | Phần phân tích chi phí: tách đếm từng loại phép toán của hoán vị và tổ hợp, suy ra công thức chi phí | Công thức chính xác cho chi phí hoán vị (giới hạn 1,5(e - 2) + cosh(1)) và tổ hợp (1 + 2k/(n - k + 1) - (k + 1)/C(n,k)); hướng dẫn viết theory_check.cpp | Em đọc từng bước suy luận và hướng dẫn; viết, chạy theory_check |
| 3 | Phần nghiên cứu plain changes: tái hiện tính chất và so sánh chi phí với Algorithm L | hướng dẫn plain_changes.cpp bản mở rộng (kiểm tra tính chất, đếm chi phí) | Em làm theo hướng dẫn để viết và chạy chương trình |
| 4 | Phần ứng dụng: chọn tập con tối ưu (cái túi 0/1) bằng duyệt mã Gray trong ngân sách thời gian cố định | hướng dẫn viết chương trình knapsack_gray.cpp (Gray và cách duyệt thông thường, đối chiếu quy hoạch động) và mẫu APPLICATION.md | Em làm theo hướng dẫn, chạy chương trình và viết APPLICATION.md theo mẫu |
| 5 | Nhờ hướng dẫn soạn báo cáo tuần 3 và khai báo AI chỉnh chu | hướng dẫn viết báo cáo sao cho chỉnh chu | Đọc hướng dẫn và viết hoàn thành báo cáo |

## Tuần 4 

| STT | Em hỏi AI | AI trả lời / tạo ra | Em đã làm gì với kết quả |
|---|---|---|---|
| 1 | Nhờ hướng dẫn từng bước làm hết tuần 4 và tạo sẵn sản phẩm tham khảo cho từng phần | Kế hoạch tuần 4 và hướng dẫn chi tiết để hoàn thành tuần 4 | Đọc xem xét và làm theo các hướng dẫn |
| 2 | Phần nâng cấp: xếp hạng và giải mã xếp hạng cho tổ hợp, hoán vị, tập con Gray; tích hợp plain changes vào thư viện | Hướng dẫn cách để viết ranking.hpp, lớp PlainChanges, test_extra.cpp (11 kiểm tra) | Em đọc hiểu thuật toán rank/unrank, viết theo hướng dẫn; chạy test_extra thấy 11/11 |
| 3| Phần hạ tầng: CMake và mở rộng giao diện dòng lệnh | Hướng dẫn chi tiết viết CMakeLists.txt (chín chương trình, năm kiểm thử ctest), main.cpp mới (pchanges, rank, unrank, count, multiperm, verify từng trường hợp) và cách để cài đặt | Em cài CMake và Ninja,viết và chạy cmake và ctest, thử các lệnh CLI mới và các trường hợp nhập sai |
| 4 | So sánh thời gian Algorithm L với plain changes | hướng dẫn chi tiết viết compare_perm.cpp | Em viết và chạy trên máy em, ghi bảng số vào báo cáo, tự viết nhận xét |
| 5 | Soạn báo cáo cuối kỳ với Self-Explanation cho từng yêu cầu và báo cáo tuần 4 | Hướng dẫn viết FINAL_REPORT.md, WEEK4_REPORT.md | Em đọc và viết hoàn thiện |
| 6 | Chuẩn bị bảo vệ vấn đáp | kịch bản demo, câu hỏi và trả lời tóm tắt, bài tập sửa code tại chỗ | Em tập chạy kịch bản demo, tự trả lời các câu hỏi không nhìn đáp án, tập sửa code tại chỗ |


## Phần do em tự thực hiện

**Tuần 1**
- Viết và chạy chương trình.
- Chạy bộ kiểm thử và các lệnh đo chi phí.
- Tự dò tay (hand-trace) ba ví dụ nhỏ trên giấy và đối chiếu với output chương trình.
- Xem xét lại các code đã viết.
- Hoàn thiện báo cáo.
- Đưa dự án lên GitHub và gắn tag báo cáo tuần.

**Tuần 2**
- Tự viết bản chứng minh bất biến cho các bộ sinh, sau đó sửa theo nhận xét.
- Viết các hàm kiểm tra độc lập trong verify.hpp theo khung hướng dẫn và tự sửa các lỗi biên dịch gặp phải.
- Biên dịch và chạy toàn bộ kiểm thử và benchmark trên máy em; file time.csv gửi cho AI là kết quả đo trên máy em.
- Đọc tài liệu TAOCP
- Hoàn thiện báo cáo.
- Đưa kết quả tuần 2 lên GitHub và gắn tag báo cáo.

**Tuần 3**
- Viết và chạy toàn bộ chương trình mới (theory_check, plain_changes, knapsack_gray) trên máy; số liệu trong báo cáo lấy từ lần chạy của em.
- Đọc tài liệu cho phần nghiên cứu.
- Viế các nhận xét và hoàn thiện báo cáo.
- Đưa kết quả lên GitHub và gắn tag báo cáo tuần 3.

**Tuần 4**
- Viết, chạy và kiểm tra mọi chương trình mới trên máy em; số liệu trong báo cáo lấy từ lần chạy của em.
- Tự dò tay một ví dụ rank và unrank nhỏ (ví dụ hoán vị n = 3 hoặc tổ hợp C(4,2)).
- Viết các báo cáo
- Luyện bảo vệ: chạy kịch bản demo và tập sửa code tại chỗ.
- Hoàn thiện tài liệu, đưa kết quả lên GitHub và gắn tag báo cáo cuối.

