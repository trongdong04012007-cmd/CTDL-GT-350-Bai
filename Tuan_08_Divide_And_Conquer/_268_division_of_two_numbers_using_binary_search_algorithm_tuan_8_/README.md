# Bài 268: Division of Two Numbers using Binary Search Algorithm (Phép chia hai số bằng thuật toán Tìm kiếm nhị phân)

- **Tuần:** Tuần 8 — Divide & Conquer (Divide & Conquer)
- **Thư mục:** `_268_division_of_two_numbers_using_binary_search_algorithm_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai số thực `x` (số bị chia) và `y` (số chia). Hãy tính giá trị phép chia `x / y` **không sử dụng toán tử chia `/` hay chia lấy dư `%`**, bằng thuật toán Tìm kiếm nhị phân (Binary Search). Nếu `y = 0`, báo phép chia không hợp lệ (`false`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Phép chia $q = |x| / |y|$ tương đương với việc tìm giá trị $q \ge 0$ thỏa mãn phương trình $q \cdot |y| = |x|$.
- Vì hàm $f(q) = q \cdot |y|$ đơn điệu tăng trên $[0, +\infty)$, ta có thể dùng **Tìm kiếm nhị phân** để xấp xỉ $q$ với độ chính xác cực cao của kiểu `double`.
- Để không dùng toán tử `/` khi tìm cận trên `high` (đặc biệt khi $|y| < 1$ làm cho thương lớn hơn $|x|$), ta khởi tạo `high = 1.0` và nhân đôi liên tiếp (`high *= 2.0`) cho tới khi `high * |y| >= |x|`.
- Việc tính điểm giữa cũng dùng `low + (high - low) * 0.5` thay cho phép chia `/ 2`.
- Thực hiện cố định 100 bước lặp tìm kiếm nhị phân giúp thu hẹp khoảng sai số đi $2^{100} \approx 10^{30}$ lần, đảm bảo hội tụ tới độ chính xác tối đa của `double` mà không bị lặp vô hạn do sai số dấu phẩy động.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `y == 0.0`: nếu đúng, trả về `false`. Nếu `x == 0.0`, gán `result = 0.0` và trả về `true`.
2. **Bước 2:** Xác định dấu kết quả `sign` dựa trên dấu của `x` và `y`, đồng thời lấy `absX = |x|`, `absY = |y|`.
3. **Bước 3:** Tìm cận trên `high`: đặt `low = 0.0`, `high = 1.0`; trong khi `high * absY < absX`, nhân đôi `high *= 2.0`.
4. **Bước 4:** Lặp 100 lần tìm kiếm nhị phân:
   - Tính `mid = low + (high - low) * 0.5`.
   - Nếu `mid * absY <= absX`, cập nhật `low = mid`; ngược lại cập nhật `high = mid`.
5. **Bước 5:** Gán `result = sign * (low + (high - low) * 0.5)` và trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log(\max(1, |x/y|)) + K)$ với $K = 100$ bước lặp cố định (coi như $O(1)$ cho miền giá trị `double` thông thường).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng một vài biến `double` và `int`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chia số dương (chia có dư và chia hết) | `22.0 / 7.0` và `100.0 / 4.0` | `3.142857143` và `25.000000000` |
| 2 | Số âm và tử số bằng 0 | `-22.0 / 7.0`, `-15.0 / -3.0`, `0.0 / 5.0` | `-3.142857143`, `5.000000000`, `0.000000000` |
| 3 | Mẫu số `< 1`, tử số `<` mẫu số, chia cho 0 | `10.0 / 0.25`, `1.0 / 8.0`, `10.0 / 0.0` | `40.000000000`, `0.125000000`, `valid = false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
