# Ứng dụng thực tế (yêu cầu 5): chọn tập con tối ưu bằng cách duyệt mã Gray

## 1. Bài toán

Có n món hàng, mỗi món có khối lượng và giá trị. Cần chọn một tập con có tổng khối lượng không vượt sức chứa và tổng giá trị lớn nhất (bài toán cái túi 0/1). Cách làm trực tiếp là **duyệt mọi 2^n tập con** và chấm điểm từng tập.

Đây cũng là cấu trúc của bài toán chọn tập đặc trưng (feature subset) tốt nhất: duyệt mọi tập con đặc trưng và chấm điểm từng tập. Em chọn cái túi 0/1 vì có dữ liệu cố định, tự sinh được, và có thuật toán quy hoạch động cho đáp án chuẩn để đối chiếu.

## 2. Vì sao dùng mã Gray

Trong mã Gray, hai tập con liên tiếp khác nhau đúng một món. Vì vậy khi chuyển sang tập tiếp theo, ta chỉ cần cộng hoặc trừ khối lượng và giá trị của **một** món: cập nhật tổng trong O(1) thay vì tính lại từ đầu.

Hai cách duyệt, cùng liệt kê đúng 2^n tập con:

| Cách | Cách tính tổng của mỗi tập con | Chi phí mỗi tập con |
|---|---|---|
| Gray (dùng GraySubsets) | cập nhật từ tập trước: thêm hoặc bớt đúng 1 món | O(1) |
| Naive | đếm mặt nạ 0 đến 2^n - 1, tính lại tổng từ đầu | O(số món trong tập) |

## 3. Cách đo

- Chương trình: app/knapsack_gray.cpp. Dữ liệu 62 món hàng cố định (khối lượng và giá trị trong [1, 100], sinh bằng splitmix64 với hạt 12345), n món đầu tiên được dùng khi chạy với n món. Sức chứa bằng một nửa tổng khối lượng.
- Mỗi lần chạy có **ngân sách thời gian cố định** (mặc định 2 giây). Nếu hết ngân sách mà chưa duyệt xong thì dừng và ghi lại đã duyệt được bao nhiêu phần trăm.
- Tăng dần n từ 20; ghi lại **n lớn nhất duyệt xong trong ngân sách** của mỗi cách.
- Kết quả mỗi lần duyệt xong được **đối chiếu với quy hoạch động**; chương trình dừng báo lỗi nếu có sai khác.

Biên dịch và chạy:

```
g++ -std=c++20 -O2 -Iinclude app/knapsack_gray.cpp -o knapsack_gray.exe
.\knapsack_gray.exe 2 results
```

Chương trình ghi results/application.csv và in bảng kết quả ra màn hình.

## 4. Kết quả (đo trên máy em)


Bảng tóm tắt:

| Ngân sách | n lớn nhất duyệt xong (Gray) | n lớn nhất duyệt xong (Naive) | Gray nhanh hơn Naive (tại n chung lớn nhất) |
|---|---|---|---|
| 2 giây | 30 | 27 | 6,2 lần |

Ví dụ minh họa (số của một lần chạy thử, ngân sách 1 giây, máy khác với máy em): Gray xong đến n = 29, Naive xong đến n = 26, Gray nhanh khoảng 7 lần ở n = 26; mọi kết quả đều khớp quy hoạch động.

## 5. Nhận xét

- Tốc độ duyệt của Gray (số tập con mỗi giây) gần như không đổi khi n tăng, còn Naive chậm hơn nhiều vì mỗi tập phải tính lại tổng.
- Mỗi lần n tăng thêm 1, số tập con gấp đôi, nên thời gian gấp đôi: ngân sách tăng gấp đôi chỉ cho thêm 1 đơn vị n. Đó là giới hạn bản chất của cách duyệt toàn bộ, chứ không phải của cách cài đặt.
- Kết quả duyệt luôn khớp quy hoạch động nên cách duyệt Gray là đúng; so về thời gian, Gray dùng đặc tính "mỗi bước đổi đúng một món" để giảm chi phí mỗi tập con xuống O(1).

## 6. Hạn chế

- Quy hoạch động giải bài toán này trong thời gian rất nhỏ (tỉ lệ với n nhân sức chứa), nên đây là ví dụ về cách dùng bộ sinh, không phải cách giải tốt nhất cho cái túi 0/1.
- Dữ liệu là dữ liệu giả lập cố định; với dữ liệu thật (ví dụ chấm điểm tập đặc trưng bằng một mô hình học máy) thì chi phí chấm điểm mỗi tập sẽ lớn hơn nhiều và lợi thế O(1) của Gray có thể nhỏ hơn.
- Thời gian phụ thuộc vào máy.