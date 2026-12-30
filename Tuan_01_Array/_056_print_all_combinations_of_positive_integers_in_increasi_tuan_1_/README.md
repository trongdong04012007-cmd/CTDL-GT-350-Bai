# Bài 056: Print all combinations of positive integers in increasing order that sum to a given number (Liệt kê mọi tổ hợp số nguyên dương tăng dần có tổng bằng n)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_056_print_all_combinations_of_positive_integers_in_increasi_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên dương $n$. Hãy tìm và in ra tất cả các tổ hợp các số nguyên dương được sắp theo thứ tự không giảm (tăng dần hoặc bằng nhau) sao cho tổng các phần tử trong mỗi tổ hợp đúng bằng $n$ (đây chính là bài toán phân hoạch số nguyên — Integer Partition).

- **Input:** Số nguyên $n$.
- **Output:** Danh sách các tổ hợp số nguyên dương không giảm có tổng bằng $n$.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng kỹ thuật **Quay lui (Backtracking)** kết hợp một mảng động `std::vector<int> current` để lưu tổ hợp đang xây dựng.
- Để đảm bảo các phần tử trong tổ hợp luôn theo thứ tự không giảm và tránh sinh trùng lặp hoán vị (ví dụ tránh sinh cả `[1, 2]` lẫn `[2, 1]`), tại mỗi bước đệ quy ta truyền tham số `startVal` là giá trị nhỏ nhất được phép chọn tiếp theo (bằng chính giá trị vừa chọn ở bước trước).
- Nếu `remaining == 0`, ta đã tìm được một tổ hợp hợp lệ và đưa vào danh sách kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu $n \le 0$, trả về danh sách rỗng vì không có số nguyên dương nào có tổng $\le 0$.
2. **Bước 2:** Khởi tạo vector `current` rỗng và gọi hàm đệ quy `backtrack(n, 1, current, results)`.
3. **Bước 3:** Trong hàm `backtrack(remaining, startVal, current, results)`:
   - Nếu `remaining == 0`: thêm bản sao của `current` vào `results` và quay lui (`return`).
   - Duyệt `num` từ `startVal` đến `remaining`:
     - Thêm `num` vào `current`.
     - Gọi đệ quy `backtrack(remaining - num, num, current, results)`.
     - Loại bỏ phần tử cuối khỏi `current` (`pop_back`) để thử giá trị `num` tiếp theo.
4. **Bước 4:** Trả về toàn bộ danh sách `results`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(p(n) \cdot n)$, trong đó $p(n)$ là số phân hoạch của $n$ (tăng theo hàm mũ $\sim \frac{1}{4n\sqrt{3}} e^{\pi \sqrt{2n/3}}$), vì mỗi tổ hợp hợp lệ có tối đa $n$ phần tử để sao chép vào kết quả.
- **Độ phức tạp không gian:** $O(n)$ cho ngăn xếp đệ quy và vector `current` tại một thời điểm (không tính $O(p(n) \cdot n)$ bộ nhớ lưu toàn bộ danh sách kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `n = 4` | `[{1,1,1,1}, {1,1,2}, {1,3}, {2,2}, {4}]` |
| 2 | Trường hợp biên `n = 0` và `n = 1` | `n = 0`, `n = 1` | `[]` và `[{1}]` |
| 3 | Kiểm tra thứ tự với `n = 5` | `n = 5` | `[{1,1,1,1,1}, {1,1,1,2}, {1,1,3}, {1,2,2}, {1,4}, {2,3}, {5}]` |
| 4 | Số âm | `n = -3` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
