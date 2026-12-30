# Bài 316: Find optimal cost to construct binary search tree (Tìm chi phí tối ưu để xây dựng cây tìm kiếm nhị phân)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_316_find_optimal_cost_to_construct_binary_search_tree_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho `n` khóa phân biệt `keys[0..n-1]` và tần suất tìm kiếm tương ứng `freq[0..n-1]` (không âm). Chi phí tìm kiếm một khóa ở mức (depth) $d$ (gốc ở mức $1$) là `freq[i] * d`. Hãy tìm **tổng chi phí tìm kiếm nhỏ nhất** có thể đạt được khi sắp xếp các khóa thành một cây tìm kiếm nhị phân tối ưu (Optimal BST).

- **Input:** Hai mảng số nguyên `keys` và `freq` có cùng kích thước `n`.
- **Output:** Tổng chi phí tối ưu nhỏ nhất (`long long`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán có tính chất cấu trúc con tối ưu và được giải bằng **Quy hoạch động (Dynamic Programming)** kết hợp **tối ưu hóa Knuth (Knuth's Optimization)**:
- Sắp xếp các cặp `(key, freq)` tăng dần theo `key`.
- Gọi `dp[i][j]` là chi phí tối ưu cho đoạn khóa từ chỉ số `i` đến `j`. Khi chọn khóa `r` ($i \le r \le j$) làm gốc, mức của mọi nút trong cây con trái `[i..r-1]` và cây con phải `[r+1..j]` đều tăng thêm 1, nên:
  $$dp[i][j] = \sum_{k=i}^{j} freq[k] + \min_{i \le r \le j} (dp[i][r-1] + dp[r+1][j])$$
- Vì hàm trọng số tổng tần suất thỏa bất đẳng thức tứ giác (Quadrangle Inequality), chỉ số gốc tối ưu `opt[i][j]` có tính đơn điệu: `opt[i][j-1] <= opt[i][j] <= opt[i+1][j]`. Nhờ đó ta giảm được độ phức tạp từ $O(n^3)$ xuống $O(n^2)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `n == 0`, trả về `0`. Ngược lại ghép `keys` và `freq` thành mảng cặp rồi sắp xếp tăng dần theo `key`.
2. **Bước 2:** Tính mảng tổng tiền tố `prefix[0..n]` của `freq` để truy vấn tổng trọng số đoạn `[i..j]` trong $O(1)$.
3. **Bước 3:** Khởi tạo bài toán cơ sở độ dài 1: `dp[i][i] = freq[i]` và `opt[i][i] = i`.
4. **Bước 4:** Duyệt độ dài đoạn `len` từ `2` đến `n` và điểm đầu `i` từ `0` đến `n - len` (`j = i + len - 1`):
   - Duyệt gốc ứng cử `r` chỉ trong đoạn thu hẹp `[opt[i][j - 1], opt[i + 1][j]]`.
   - Tìm `r` cho tổng `dp[i][r - 1] + dp[r + 1][j]` nhỏ nhất, lưu `opt[i][j] = r`.
   - Gán `dp[i][j] = bestSub + (prefix[j + 1] - prefix[i])`.
5. **Bước 5:** Trả về `dp[0][n - 1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ nhờ tối ưu hóa Knuth (thay vì $O(n^3)$ ở quy hoạch động cơ bản) và cộng thêm $O(n \log n)$ cho bước sắp xếp ban đầu.
- **Độ phức tạp không gian:** $O(n^2)$ để lưu hai bảng `dp` và `opt`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Bài toán kinh điển 3 khóa | `keys = [10, 12, 20]`, `freq = [34, 8, 50]` | `142` |
| 2 | Trường hợp biên (rỗng, 1 khóa, 3 khóa) | `([], [])`; `([10], [42])`; `([10, 20, 30], [25, 10, 20])` | `0`, `42`, `95` |
| 3 | Đầu vào chưa sắp xếp (4 khóa) | `keys = [30, 10, 20, 40]`, `freq = [40, 10, 30, 20]` | `170` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
