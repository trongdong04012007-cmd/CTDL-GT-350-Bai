# Bài 077: Find all possible combinations by replacing given digits with characters of the corresponding list (Tìm tất cả tổ hợp bằng cách thay các chữ số bằng ký tự từ danh sách tương ứng)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_077_find_all_possible_combinations_by_replacing_given_digit_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng các danh sách ký tự `lists` (mỗi chỉ số `d` tương ứng với một chuỗi các ký tự có thể chọn) và một dãy các chữ số `digits`. Yêu cầu sinh tất cả các chuỗi tổ hợp có thể bằng cách thay thế mỗi chữ số trong `digits` bằng một ký tự trong danh sách tương ứng của nó.
**Quy tắc quan trọng:** Nếu cùng một chữ số xuất hiện nhiều lần trong `digits`, mọi lần xuất hiện đó phải được thay thế bằng **cùng một ký tự** đã chọn ở lần xuất hiện đầu tiên.

- **Đầu vào (Input):** `lists` (danh sách các chuỗi ký tự ứng với từng chữ số) và `digits` (mảng số nguyên).
- **Đầu ra (Output):** Danh sách tất cả các chuỗi tổ hợp hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Thuật toán Quay lui (Backtracking):** Duyệt từng vị trí `idx` của `digits` để xây dựng chuỗi kết quả từng bước.
- **Bảng băm `std::unordered_map<int, char> chosenMap`:** Lưu ánh xạ từ chữ số `d` sang ký tự đã chọn ở lần xuất hiện trước đó. Nhờ vậy, khi gặp lại chữ số `d`, ta tra cứu trong O(1) trung bình và dùng đúng ký tự đã chọn mà không cần phân nhánh thêm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra đầu vào):** Nếu `digits` rỗng, hoặc tồn tại chữ số ngoài phạm vi `[0, lists.size() - 1]` hoặc danh sách tương ứng bị rỗng, trả về danh sách rỗng.
2. **Bước 2 (Điều kiện dừng đệ quy):** Khi `idx == digits.size()`, thêm chuỗi hiện tại `current` vào danh sách kết quả `results` và quay lui.
3. **Bước 3 (Xử lý chữ số đã gặp):** Lấy `d = digits[idx]`. Kiểm tra xem `d` đã có trong `chosenMap` chưa. Nếu có, nối `chosenMap[d]` vào `current`, đệ quy sang `idx + 1`, rồi xóa ký tự cuối khỏi `current`.
4. **Bước 4 (Xử lý chữ số mới):** Nếu `d` chưa có trong `chosenMap`, lặp qua từng ký tự `ch` trong `lists[d]`: gán `chosenMap[d] = ch`, nối `ch` vào `current`, đệ quy sang `idx + 1`, sau đó khôi phục trạng thái (`current.pop_back()` và `chosenMap.erase(d)`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot \prod_{d \in U} |lists[d]|)$, với $N$ là độ dài của `digits` và $U$ là tập các chữ số phân biệt trong `digits` (vì mỗi chữ số phân biệt chỉ chọn ký tự một lần).
- **Độ phức tạp không gian:** $O(N)$ cho ngăn xếp đệ quy, chuỗi tạm `current` và bảng băm `chosenMap` (không tính bộ nhớ lưu danh sách kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản có chữ số lặp lại | `digits = [0, 1, 0]`, `lists = ["AB", "CD"]` | `["ACA", "ADA", "BCB", "BDB"]` |
| 2 | Biên - mảng chữ số rỗng | `digits = []`, `lists = ["XYZ"]` | `[]` |
| 3 | Một chữ số duy nhất | `digits = [1]`, `lists = ["A", "PQ"]` | `["P", "Q"]` |
| 4 | Đặc biệt - chữ số âm không hợp lệ | `digits = [0, -1]`, `lists = ["AB"]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
