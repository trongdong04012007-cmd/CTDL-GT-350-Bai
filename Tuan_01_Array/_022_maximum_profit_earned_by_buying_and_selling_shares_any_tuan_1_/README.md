# Bài 022: Maximum profit earned by buying and selling shares any number of times (Lợi nhuận tối đa khi mua bán cổ phiếu không giới hạn số lần)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_022_maximum_profit_earned_by_buying_and_selling_shares_any_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng `prices` trong đó `prices[i]` là giá của một cổ phiếu tại ngày thứ `i`. Bạn được phép thực hiện mua và bán cổ phiếu bao nhiêu lần tùy ý, với điều kiện tại mỗi thời điểm chỉ nắm giữ tối đa một cổ phiếu (phải bán cổ phiếu đang có trước khi mua lại).
- **Đầu vào (Input):** Mảng số nguyên `prices` biểu diễn giá cổ phiếu qua $n$ ngày.
- **Đầu ra (Output):** Tổng lợi nhuận tối đa có thể kiếm được (`0` nếu không có giao dịch nào sinh lời).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng giải thuật **Tham lam (Greedy — Peak-Valley)**:
- Để tối đa hóa lợi nhuận khi không giới hạn số giao dịch, chiến lược tối ưu là mua ở mọi đáy cục bộ (local minimum) và bán ở đỉnh cục bộ kế tiếp (local maximum).
- Về mặt toán học, lợi nhuận từ một đoạn tăng liên tiếp `[a_0, a_1, ..., a_k]` chính bằng tổng các mức tăng từng ngày:
  $$a_k - a_0 = (a_1 - a_0) + (a_2 - a_1) + \dots + (a_k - a_{k-1})$$
- Do đó, ta chỉ cần duyệt qua mảng `std::vector<int>` và cộng dồn mọi chênh lệch dương `prices[i] - prices[i - 1]`. Dùng kiểu `long long` để tránh tràn số.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `maxProfit = 0`.
2. **Bước 2:** Duyệt chỉ số `i` từ `1` đến `n - 1` (nếu $n \le 1$ thì vòng lặp không chạy và trả về `0`):
   - Nếu `prices[i] > prices[i - 1]`, cộng dồn `maxProfit += prices[i] - prices[i - 1]`.
3. **Bước 3:** Trả về giá trị `maxProfit`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ vì chỉ duyệt mảng đúng một lần.
- **Độ phức tạp không gian:** $\mathcal{O}(1)$ do chỉ sử dụng một biến tích lũy `maxProfit`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Giá biến động nhiều đỉnh và đáy | `prices = [1, 5, 2, 3, 7, 6, 4, 5]` | `10` (`(5-1) + (7-2) + (5-4)`) |
| 2 | Giá giảm dần liên tục | `prices = [10, 8, 6, 5, 4, 2]` | `0` |
| 3 | Giá tăng dần liên tục | `prices = [1, 2, 3, 4, 5]` | `4` (`5 - 1`) |
| 4 | Trường hợp biên — 1 phần tử | `prices = [5]` | `0` |
| 5 | Trường hợp biên — mảng rỗng | `prices = []` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
