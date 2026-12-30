# Bài 021: Find maximum sum path involving elements of given arrays (Tìm đường đi có tổng lớn nhất qua hai mảng đã sắp xếp)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_021_find_maximum_sum_path_involving_elements_of_given_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên đã được sắp xếp tăng dần `X` (kích thước $m$) và `Y` (kích thước $n$).
- **Quy tắc di chuyển:** Có thể bắt đầu từ đầu của `X` hoặc `Y`, đi lần lượt sang phải. Tại bất kỳ vị trí nào có phần tử giống nhau ở cả hai mảng (`X[i] == Y[j]`), được phép chuyển nhánh sang mảng còn lại (và tiếp tục đi từ phần tử kế tiếp).
- **Đầu vào (Input):** Hai mảng đã sắp xếp `X` và `Y`.
- **Đầu ra (Output):** Tổng lớn nhất có thể đạt được trên một đường đi hợp lệ từ đầu đến cuối.

## 2. Ý tưởng & Cấu trúc dữ liệu
Mỗi cặp phần tử chung `X[i] == Y[j]` đóng vai trò như một **nút giao cắt** chia hai mảng thành các đoạn độc lập. Giữa hai nút giao cắt liên tiếp, ta chỉ có thể đi trọn đoạn trên `X` hoặc trọn đoạn trên `Y`, nên hiển nhiên ta luôn chọn đoạn có tổng lớn hơn.
Ta sử dụng kỹ thuật **Hai con trỏ (Two Pointers)** giống bước trộn (Merge) trong Merge Sort:
- Duyệt song song chỉ số `i` trên `X` và `j` trên `Y`.
- Dùng `sumX` và `sumY` tích lũy tổng trên từng đoạn giữa các điểm chung.
- Khi gặp phần tử nhỏ hơn ở một mảng, cộng dồn vào tổng đoạn của mảng đó và tiến con trỏ lên.
- Khi `X[i] == Y[j]`, cộng `max(sumX, sumY) + X[i]` vào kết quả tổng `maxSum`, đặt lại `sumX = 0`, `sumY = 0` rồi tăng cả `i` và `j`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `i = 0`, `j = 0`, `sumX = 0`, `sumY = 0`, `maxSum = 0`.
2. **Bước 2:** Lặp khi `i < m` và `j < n`:
   - Nếu `X[i] < Y[j]`: cộng `sumX += X[i]`, tăng `i`.
   - Ngược lại nếu `Y[j] < X[i]`: cộng `sumY += Y[j]`, tăng `j`.
   - Ngược lại (`X[i] == Y[j]`): cộng `maxSum += max(sumX, sumY) + X[i]`, đặt `sumX = 0`, `sumY = 0`, tăng cả `i` và `j`.
3. **Bước 3:** Cộng tiếp các phần tử còn lại của `X` vào `sumX` (nếu `i < m`) và của `Y` vào `sumY` (nếu `j < n`).
4. **Bước 4:** Cộng đoạn cuối cùng `maxSum += max(sumX, sumY)` và trả về `maxSum`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(m + n)$ vì ở mỗi bước lặp, ít nhất một trong hai con trỏ `i` hoặc `j` tăng lên $1$.
- **Độ phức tạp không gian:** $\mathcal{O}(1)$ do chỉ dùng các biến đếm và biến tích lũy cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có nhiều giao điểm | `X = [3, 6, 7, 8, 10, 12, 15, 18, 100]`, `Y = [1, 2, 3, 5, 7, 9, 10, 11, 15, 16, 18, 25, 50]` | `199` |
| 2 | Hai mảng không có phần tử chung | `X = [1, 5, 10]`, `Y = [2, 3, 4]` | `16` |
| 3 | Hai mảng có chứa số âm | `X = [-5, -1, 4]`, `Y = [-2, -1, 3]` | `1` (`-2 + (-1) + 4`) |
| 4 | Trường hợp biên — một mảng rỗng | `X = []`, `Y = [1, 2, 3]` | `6` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
