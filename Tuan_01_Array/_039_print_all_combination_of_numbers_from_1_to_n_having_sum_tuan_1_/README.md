# Bài 039: Print all combination of numbers from 1 to n having sum n (In tất cả tổ hợp các số từ 1 đến n có tổng bằng n)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_039_print_all_combination_of_numbers_from_1_to_n_having_sum_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên dương $n$. Hãy liệt kê tất cả các tổ hợp (không phân biệt thứ tự, tức các phân hoạch nguyên của $n$) gồm các số nguyên dương từ $1$ đến $n$ sao cho tổng các số trong mỗi tổ hợp bằng đúng $n$.

- **Input:** Số nguyên $n$.
- **Output:** Danh sách các tổ hợp tăng dần/không giảm các số trong đoạn $[1, n]$ có tổng bằng $n$.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán tương đương với sinh tất cả các **phân hoạch nguyên (Integer Partition)** của $n$ bằng kỹ thuật **Quay lui (Backtracking)**:
- Để không sinh trùng các hoán vị giống nhau (ví dụ `{1, 3}` và `{3, 1}`), ta duy trì dãy đang xây dựng `current` theo thứ tự **không giảm**: phần tử tiếp theo được chọn `num` luôn thỏa mãn `num >= start`, trong đó `start` là giá trị vừa chọn ở bước trước (khởi tạo `start = 1`).
- Ngoài ra, chỉ xét `num <= remaining` (phần tổng còn lại) để cắt nhánh sớm và đảm bảo không bao giờ vượt quá tổng $n$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu $n \le 0$ thì trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo mảng tạm `current` rỗng và gọi hàm đệ quy `backtrackCombinations(start = 1, remaining = n, current, result)`.
3. **Bước 3:** Trong hàm đệ quy:
   - **Điều kiện dừng:** Nếu `remaining == 0`, đưa bản sao của `current` vào `result` và quay lui.
   - **Nhánh đệ quy:** Duyệt `num` từ `start` đến `remaining`:
     - Thêm `num` vào `current`.
     - Gọi đệ quy với `start = num` (cho phép chọn lại `num` nhưng không chọn số nhỏ hơn) và `remaining - num`.
     - Xóa `num` khỏi cuối `current` (backtrack) để thử giá trị tiếp theo.
4. **Bước 4:** Trả về `result` chứa toàn bộ tổ hợp hợp lệ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(p(n) \cdot n)$ ở trường hợp xấu nhất khi sao chép kết quả, với $p(n)$ là hàm phân hoạch nguyên của $n$ (tăng theo hàm mũ $\Theta\left(\frac{1}{4n\sqrt{3}} e^{\pi\sqrt{2n/3}}\right)$). Tổng số nút trên cây đệ quy tỉ lệ thuận với tổng độ dài mọi phân hoạch.
- **Độ phức tạp không gian:** $O(n)$ cho độ sâu tối đa của ngăn xếp đệ quy và mảng tạm `current` (chứa tối đa $n$ số `1`), không tính vùng nhớ lưu trữ toàn bộ đầu ra `result`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản `n = 4` | `n = 4` | `[{1, 1, 1, 1}, {1, 1, 2}, {1, 3}, {2, 2}, {4}]` |
| 2 | Trường hợp biên `n = 0` và `n = 1` | `n = 0`, `n = 1` | `[]` và `[{1}]` |
| 3 | Trường hợp `n = 5` | `n = 5` | `[{1, 1, 1, 1, 1}, {1, 1, 1, 2}, {1, 1, 3}, {1, 2, 2}, {1, 4}, {2, 3}, {5}]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
