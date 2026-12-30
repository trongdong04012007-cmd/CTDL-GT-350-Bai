# Bài 267: Efficiently implement power function | Recursive and Iterative (Cài đặt hiệu quả hàm lũy thừa theo hướng đệ quy và lặp)

- **Tuần:** Tuần 8 — Divide & Conquer (Binary, Divide & Conquer)
- **Thư mục:** `_267_efficiently_implement_power_function_recursive_and_iter_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho số thực `x` và số nguyên `n` (có thể dương, bằng `0`, hoặc âm). Hãy cài đặt hàm tính lũy thừa $x^n$ với độ phức tạp $O(\log |n|)$ bằng cả hai phương pháp: **Đệ quy (Recursive)** và **Lặp (Iterative)**.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng kỹ thuật **Lũy thừa nhị phân (Binary Exponentiation / Exponentiation by Squaring)** dựa trên tính chất chia để trị:
  - Nếu $n$ chẵn: $x^n = (x^{n/2})^2 = (x^2)^{n/2}$.
  - Nếu $n$ lẻ: $x^n = x \cdot (x^{\lfloor n/2 \rfloor})^2$.
- Với số mũ âm ($n < 0$), ta biến đổi $x^n = (1/x)^{-n}$.
- Để tránh tràn số nguyên có dấu khi $n = \text{INT\_MIN}$ hoặc $\text{LLONG\_MIN}$, số mũ được chuyển sang kiểu không dấu `unsigned long long` bằng biểu thức `-(n + 1) + 1`.

## 3. Các bước thực hiện giải thuật
### Hướng Đệ quy (`powerRecursive`)
1. **Bước 1:** Nếu `n == 0`, trả về `1.0`. Nếu `n < 0`, gán `x = 1.0 / x` và đổi `n` sang số mũ dương `exp` kiểu `unsigned long long`.
2. **Bước 2:** Trong hàm đệ quy `powerRecHelper(x, exp)`, nếu `exp == 0` trả về `1.0`.
3. **Bước 3:** Tính `half = powerRecHelper(x, exp >> 1)`.
4. **Bước 4:** Nếu `exp` lẻ (`exp & 1`) trả về `half * half * x`, ngược lại trả về `half * half`.

### Hướng Lặp (`powerIterative`)
1. **Bước 1:** Xử lý trường hợp `n == 0` và `n < 0` tương tự như trên để thu được `x` và `exp >= 0`.
2. **Bước 2:** Khởi tạo `result = 1.0`.
3. **Bước 3:** Trong khi `exp > 0`:
   - Nếu bit cuối của `exp` bằng 1 (`exp & 1`), nhân `result` với `x`.
   - Bình phương `x *= x` và dịch phải `exp >>= 1`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log |n|)$ cho cả hai phiên bản đệ quy và lặp vì số mũ giảm một nửa sau mỗi bước.
- **Độ phức tạp không gian:**
  - Phiên bản Đệ quy: $O(\log |n|)$ cho ngăn xếp lời gọi đệ quy.
  - Phiên bản Lặp: $O(1)$ vì chỉ dùng các biến cục bộ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ số dương/âm với số mũ dương | `(2, 10)` và `(-2, 3)` | `1024` và `-8` |
| 2 | Trường hợp biên (số mũ 0, cơ số 0) | `(5, 0)` và `(0, 5)` | `1` và `0` |
| 3 | Số mũ âm và `INT_MIN` | `(2, -3)` và `(-1, INT_MIN)` | `0.125` và `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
