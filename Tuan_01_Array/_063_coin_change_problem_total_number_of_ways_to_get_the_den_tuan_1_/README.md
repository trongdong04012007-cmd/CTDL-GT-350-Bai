# Bài 063: Coin Change Problem (Total number of ways to get the denomination of coins) (Bài toán đổi tiền — Tổng số cách tạo mệnh giá)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_063_coin_change_problem_total_number_of_ways_to_get_the_den_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng các mệnh giá đồng xu `coins` (mỗi loại có nguồn cung vô hạn) và một số tiền mục tiêu `target`. Hãy đếm tổng số cách (tổ hợp, không phân biệt thứ tự lấy đồng xu) để ghép các đồng xu thành đúng tổng `target`.

- **Input:** Mảng số nguyên dương `coins` có $m$ mệnh giá và số nguyên `target`.
- **Output:** Số nguyên kiểu `long long` là tổng số cách đổi được `target`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán được giải tối ưu bằng **Quy hoạch động 1 chiều (1D Dynamic Programming)**:
- Định nghĩa `dp[amount]` là số cách để tạo thành tổng tiền `amount` (`0 <= amount <= target`).
- Cơ sở quy hoạch động: `dp[0] = 1` (có đúng 1 cách tạo tổng `0`, đó là không chọn đồng xu nào).
- **Điểm then chốt:** Vòng lặp ngoài duyệt qua từng mệnh giá `coin`, vòng lặp trong duyệt `amount` từ `coin` đến `target` theo chiều tăng dần. Thứ tự duyệt này đảm bảo mỗi đồng xu có thể dùng nhiều lần (Unbounded Knapsack) nhưng mỗi tổ hợp chỉ được đếm đúng một lần (không tính trùng `{1, 2}` và `{2, 1}`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xử lý trường hợp biên: nếu `target < 0` trả về `0`; nếu `target == 0` trả về `1`.
2. **Bước 2:** Khởi tạo mảng `dp` kích thước `target + 1` với tất cả giá trị bằng `0`, riêng `dp[0] = 1`.
3. **Bước 3:** Với mỗi mệnh giá `coin` trong `coins` (bỏ qua nếu `coin <= 0`):
   - Duyệt `amount` từ `coin` đến `target`:
     - Cập nhật `dp[amount] += dp[amount - coin]`.
4. **Bước 4:** Trả về kết quả `dp[target]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(m \times \text{target})$ với $m$ là số lượng mệnh giá đồng xu.
- **Độ phức tạp không gian:** $O(\text{target})$ nhờ tối ưu hóa mảng quy hoạch động xuống 1 chiều.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản | `coins = [1, 2, 3]`, `target = 4` | `4` |
| 2 | Nhiều mệnh giá lẻ | `coins = [1, 3, 5, 7]`, `target = 8` | `6` |
| 3 | Trường hợp biên (không đổi được, `target = 0`, mảng xu rỗng) | `([2, 4, 6], 5)`, `([2, 4, 6], 0)`, `([], 5)` | `0`, `1`, `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
