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