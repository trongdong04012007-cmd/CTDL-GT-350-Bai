# Bài 188: Generate binary numbers between 1 to N (Sinh các số nhị phân từ 1 đến N)

- **Tuần:** Tuần 6 — Binary, Queue, String
- **Thư mục:** `_188_generate_binary_numbers_between_1_to_n_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên $N$. Yêu cầu sinh và trả về danh sách các chuỗi biểu diễn dạng nhị phân của các số nguyên từ $1$ đến $N$ theo đúng thứ tự tăng dần.

- **Input:** Số nguyên $N$.
- **Output:** Danh sách `std::vector<std::string>` gồm $N$ chuỗi nhị phân của các số $1, 2, \dots, N$ (trả về rỗng nếu $N \le 0$).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu chuyển đổi từng số từ $1$ đến $N$ sang nhị phân bằng phép chia liên tiếp cho $2$, ta mất $O(N \log N)$. Thay vào đó, ta nhận thấy tính chất duyệt theo mức (BFS) trên cây nhị phân tiền tố:
- Bắt đầu từ chuỗi `"1"` (tương ứng số $1$).
- Từ một chuỗi nhị phân đại diện cho số $x$, khi nối thêm `'0'` ở cuối ta được số $2x$, và nối thêm `'1'` ở cuối ta được số $2x + 1$.
- Nhờ tính chất **FIFO** (First In, First Out) của **Hàng đợi (Queue)**, các số nhị phân được đưa ra đúng theo thứ tự tăng dần tự nhiên $1, 2, 3, 4, 5, \dots$

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $N \le 0$, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo hàng đợi `q` kiểu `std::string` và đưa `"1"` vào hàng đợi.
3. **Bước 3:** Lặp đúng $N$ lần (`i = 0` đến `N - 1`):
   - Lấy chuỗi ở đầu hàng đợi `current = q.front()` và xóa khỏi hàng đợi (`q.pop()`).
   - Lưu `current` vào mảng kết quả.
   - Đẩy lần lượt `current + "0"` và `current + "1"` vào cuối hàng đợi `q`.
4. **Bước 4:** Trả về mảng kết quả chứa $N$ chuỗi nhị phân.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ tính theo tổng độ dài các chuỗi được tạo và sao chép (vì số $N$ có $\lfloor \log_2 N \rfloor + 1$ bit), trong đó số lần lặp đúng bằng $N$.
- **Độ phức tạp không gian:** $O(N \log N)$ để lưu trữ các chuỗi trung gian trong hàng đợi và mảng kết quả (hàng đợi chứa tối đa khoảng $N + 1$ chuỗi).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Giá trị cơ bản | `N = 5` | `["1", "10", "11", "100", "101"]` |
| 2 | Trường hợp tối thiểu | `N = 1` | `["1"]` |
| 3 | Qua mốc lũy thừa của 2 | `N = 8` | `["1", "10", "11", "100", "101", "110", "111", "1000"]` |
| 4 | Trường hợp biên $N \le 0$ | `N = 0` / `N = -3` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
