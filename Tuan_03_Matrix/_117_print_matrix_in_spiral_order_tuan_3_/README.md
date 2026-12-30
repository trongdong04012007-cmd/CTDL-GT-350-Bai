# Bài 117: Print Matrix in Spiral Order (In ma trận theo thứ tự xoắn ốc)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_117_print_matrix_in_spiral_order_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$. Hãy duyệt và trả về toàn bộ các phần tử của ma trận theo **thứ tự xoắn ốc thuận chiều kim đồng hồ**, bắt đầu từ góc trên bên trái `(0, 0)`.

- **Input:** Ma trận 2 chiều `matrix` gồm $M$ hàng và $N$ cột (`std::vector<std::vector<int>>`).
- **Output:** Mảng 1 chiều (`std::vector<int>`) chứa các phần tử theo thứ tự xoắn ốc. Nếu ma trận rỗng, trả về mảng rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta mô phỏng quá trình bóc từng lớp viền ngoài của ma trận vào trong bằng 4 biến biên giới hạn vùng chưa duyệt:
- `top`: chỉ số hàng trên cùng chưa duyệt (khởi tạo `0`).
- `bottom`: chỉ số hàng dưới cùng chưa duyệt (khởi tạo `M - 1`).
- `left`: chỉ số cột trái nhất chưa duyệt (khởi tạo `0`).
- `right`: chỉ số cột phải nhất chưa duyệt (khởi tạo `N - 1`).

Mỗi vòng lặp thực hiện đi qua 4 cạnh của hình chữ nhật hiện tại và thu hẹp 4 biên tương ứng vào bên trong, chú ý kiểm tra điều kiện `top <= bottom` và `left <= right` trước hai cạnh ngược (dưới và trái) để tránh duyệt trùng khi ma trận chỉ còn 1 hàng hoặc 1 cột.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `matrix` rỗng hoặc `matrix[0]` rỗng thì trả về `result` rỗng.
2. **Bước 2:** Khởi tạo `top = 0`, `bottom = M - 1`, `left = 0`, `right = N - 1`.
3. **Bước 3:** Lặp khi `top <= bottom && left <= right`:
   - Duyệt hàng `top` từ `left` đến `right`, đẩy vào `result`, sau đó tăng `top++`.
   - Duyệt cột `right` từ `top` đến `bottom`, đẩy vào `result`, sau đó giảm `right--`.
   - Nếu `top <= bottom`: duyệt hàng `bottom` từ `right` về `left`, đẩy vào `result`, sau đó giảm `bottom--`.
   - Nếu `left <= right`: duyệt cột `left` từ `bottom` lên `top`, đẩy vào `result`, sau đó tăng `left++`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N)$ — mỗi phần tử trong ma trận được thăm và thêm vào kết quả đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (không tính mảng kết quả `result` kích thước $M \cdot N$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận hình chữ nhật $3 \times 4$ | `[[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12]]` | `[1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7]` |
| 2 | Ma trận $1 \times 1$ và $4 \times 1$ | `[[42]]` và `[[10], [20], [30], [40]]` | `[42]` và `[10, 20, 30, 40]` |
| 3 | Ma trận rỗng và ma trận $3 \times 3$ có số âm/trùng | `[]` và `[[-1, 0, -1], [5, 9, -3], [2, 2, 8]]` | `[]` và `[-1, 0, -1, -3, 8, 2, 2, 5, 9]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
