# Bài 094: Find all N-digit numbers with given sum of digits (Tìm tất cả số có N chữ số có tổng chữ số cho trước)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_094_find_all_n_digit_numbers_with_given_sum_of_digits_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai số nguyên $N$ và `targetSum`. Hãy tìm tất cả các số nguyên dương có đúng $N$ chữ số (không có số `0` vô nghĩa ở đầu) sao cho tổng các chữ số của mỗi số đúng bằng `targetSum`.
- **Đầu vào (Input):** Số chữ số $N$ và tổng mục tiêu `targetSum`.
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa các số $N$ chữ số thỏa mãn theo thứ tự tăng dần (nếu không tồn tại số nào thỏa mãn, trả về `[]`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **Quay lui (Backtracking) kết hợp cắt tỉa (Pruning)** trên chuỗi tạm `current` (`std::string`):
- Tại vị trí đầu tiên (`pos == 0`), chữ số được chọn phải nằm trong `[1..9]` để đảm bảo số có đủ $N$ chữ số.
- Tại các vị trí tiếp theo (`pos > 0`), chữ số được chọn nằm trong `[0..9]`.
- **Điều kiện cắt tỉa tối ưu:** Nếu sau khi chọn chữ số `d`, tổng còn lại là `nextRem = remSum - d` và số chữ số còn phải điền là `nextDigits = remDigits - 1`, thì ta chỉ tiếp tục nhánh đó khi $0 \le \text{nextRem} \le 9 \cdot \text{nextDigits}$. Nhờ đó, thuật toán không bao giờ đi vào các nhánh cụt.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra biên: nếu `N <= 0`, `targetSum < 1` hoặc `targetSum > 9 * N`, trả về ngay danh sách rỗng.
2. **Bước 2:** Khởi tạo `current = ""` và gọi hàm quay lui với `remSum = targetSum`.
3. **Bước 3:** Tính số chữ số còn lại `remDigits = N - current.size()`. Nếu `remDigits == 0` và `remSum == 0`, thêm `current` vào kết quả và quay lui.
4. **Bước 4:** Xác định chữ số bắt đầu `startDigit = (current.empty() ? 1 : 0)`.
5. **Bước 5:** Duyệt `d` từ `startDigit` đến `9`: kiểm tra `nextRem = remSum - d` có nằm trong `[0, 9 * (remDigits - 1)]` hay không; nếu có, thêm `'0' + d` vào `current`, đệ quy với `nextRem`, rồi `pop_back()`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot K)$, với $K$ là số lượng nghiệm hợp lệ thực tế (tối đa bị chặn bởi $O(9 \cdot 10^{N-1})$ ở trường hợp lý thuyết rộng nhất, nhưng thực tế nhờ cắt tỉa nên chỉ tỷ lệ thuận với số nhánh dẫn tới nghiệm).
- **Độ phức tạp không gian:**
  - *Lưu trữ kết quả:* $O(N \cdot K)$.
  - *Không gian phụ trợ:* $O(N)$ cho ngăn xếp lời gọi đệ quy và chuỗi tạm `current`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản: 2 chữ số, tổng 3 | `N = 2, sum = 3` | `["12", "21", "30"]` |
| 2 | Trường hợp 3 chữ số có chữ số `0` ở giữa/cuối | `N = 3, sum = 2` | `["101", "110", "200"]` |
| 3 | Trường hợp tổng lớn gần cực đại | `N = 2, sum = 15` | `["69", "78", "87", "96"]` |
| 4 | Trường hợp biên: tổng vượt quá giới hạn | `N = 2, sum = 19` | `[]` |
| 5 | Trường hợp biên: $N = 1$ | `N = 1, sum = 5` | `["5"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
