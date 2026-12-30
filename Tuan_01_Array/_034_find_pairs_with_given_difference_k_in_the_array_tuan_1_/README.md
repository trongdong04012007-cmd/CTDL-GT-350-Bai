# Bài 034: Find pairs with given difference k in the array (Tìm các cặp phần tử có hiệu bằng k trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_034_find_pairs_with_given_difference_k_in_the_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp `nums` và một số nguyên không âm `k`. Hãy tìm tất cả các cặp phần tử duy nhất `(a, b)` ($a \le b$) xuất hiện ở hai vị trí khác nhau trong mảng sao cho hiệu của chúng bằng `k`, tức $|b - a| = k$ (hay $b - a = k$).

- **Đầu vào:** Mảng số nguyên `nums` và hiệu mục tiêu `k`.
- **Đầu ra:** Danh sách các cặp giá trị `(a, b)` duy nhất được sắp xếp tăng dần thỏa mãn $b - a = k$.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu mảng chứa nhiều phần tử trùng lặp, kết quả cần loại bỏ các cặp trùng giá trị và xử lý đúng trường hợp `k = 0`.
- Ta đếm tần suất xuất hiện của từng giá trị trong mảng bằng bảng băm `freq`:
  - Khi `k = 0`: một cặp `(x, x)` hợp lệ nếu và chỉ nếu giá trị `x` xuất hiện ít nhất 2 lần (`freq[x] >= 2`).
  - Khi `k > 0`: với mỗi giá trị phân biệt `x`, ta chỉ kiểm tra xem `x + k` có tồn tại trong `freq` hay không. Việc chỉ kiểm tra một chiều (`x + k`) đảm bảo mỗi cặp `{x, x + k}` chỉ được thêm đúng một lần.
- **Cấu trúc dữ liệu:** Bảng băm `std::unordered_map<int, int>` để lưu tần suất và `std::vector<std::pair<int, int>>` cho danh sách kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra biên: nếu `k < 0` hoặc mảng có ít hơn 2 phần tử, trả về danh sách rỗng.
2. **Bước 2:** Duyệt mảng `nums` để đếm tần suất mỗi giá trị vào bảng băm `freq`.
3. **Bước 3:** Duyệt từng cặp `(val, count)` trong `freq`:
   - Nếu `k == 0`: nếu `count >= 2`, thêm cặp `(val, val)` vào kết quả.
   - Nếu `k > 0`: kiểm tra `val + k` có nằm trong phạm vi `int` và tồn tại trong `freq` không; nếu có, thêm cặp `(val, val + k)` vào kết quả.
4. **Bước 4:** Sắp xếp danh sách cặp kết quả theo thứ tự từ điển để đầu ra nhất quán và trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình cho việc đếm tần suất và tìm cặp; bước sắp xếp đầu ra tốn thêm $O(p \log p)$ với $p \le n$ là số cặp tìm được.
- **Độ phức tạp không gian:** $O(n)$ — Lưu trữ bảng băm tần suất chứa tối đa $n$ khóa phân biệt.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều phần tử trùng lặp với `k > 0` | `nums = [1, 5, 2, 2, 2, 5, 5, 4]`, `k = 3` | `[(1, 4), (2, 5)]` |
| 2 | Trường hợp đặc biệt `k = 0` | `nums = [1, 5, 2, 2, 5, 3]`, `k = 0` | `[(2, 2), (5, 5)]` |
| 3 | Mảng chứa số âm | `nums = [-4, -1, 2, 5]`, `k = 3` | `[(-4, -1), (-1, 2), (2, 5)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
