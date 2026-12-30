# Bài 218: Find maximum product of two integers in an array (Tìm tích lớn nhất của hai số nguyên trong mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_218_find_maximum_product_of_two_integers_in_an_array_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` có ít nhất 2 phần tử (có thể chứa số dương, số âm, số `0` và các giá trị trùng lặp). Hãy tìm cặp hai phần tử ở hai chỉ số khác nhau sao cho tích của chúng là lớn nhất, và trả về giá trị tích lớn nhất đó cùng cặp số tương ứng.

**Đầu vào (Input):** Mảng số nguyên `nums` có kích thước $n \ge 2$.  
**Đầu ra (Output):** Giá trị tích lớn nhất (kiểu `long long` để tránh tràn số 32-bit) và cặp hai số nguyên tạo nên tích đó.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một cách trực quan là sắp xếp mảng rồi lấy tích của hai phần tử cuối hoặc hai phần tử đầu ($O(n \log n)$). Tuy nhiên, ta chỉ cần quan tâm đến **hai số lớn nhất** (`max1 >= max2`) và **hai số nhỏ nhất** (`min1 <= min2`) vì tích hai số âm cũng tạo thành số dương rất lớn:
- Tích ứng cử viên 1: `max1 * max2` (trường hợp cặp số dương lớn nhất hoặc mảng toàn số không âm).
- Tích ứng cử viên 2: `min1 * min2` (trường hợp cặp hai số âm có trị tuyệt đối lớn nhất).
- Chỉ cần dùng 4 biến theo dõi trong một lần duyệt tuyến tính, không cần sắp xếp toàn bộ mảng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện hợp lệ `nums.size() >= 2`. Khởi tạo `max1 = max2 = INT_MIN` và `min1 = min2 = INT_MAX`.
2. **Bước 2:** Duyệt từng phần tử `val` trong `nums`:
   - Nếu `val > max1`, cập nhật `max2 = max1`, `max1 = val`; ngược lại nếu `val > max2`, cập nhật `max2 = val`.
   - Nếu `val < min1`, cập nhật `min2 = min1`, `min1 = val`; ngược lại nếu `val < min2`, cập nhật `min2 = val`.
3. **Bước 3:** Ép kiểu sang `long long` và tính `prodMax = max1 * max2`, `prodMin = min1 * min2`.
4. **Bước 4:** So sánh hai tích và trả về cặp có tích lớn hơn.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với chỉ một lượt duyệt mảng duy nhất (nhanh hơn cách sắp xếp $O(n \log n)$).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng các biến đơn lưu giá trị cực trị.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có số âm lớn tạo tích dương lớn hơn | `[-10, -4, 5, 6, -2]` | `product = 40, pair = (-10, -4)` |
| 2 | Toàn số dương có phần tử trùng lặp | `[4, 7, 2, 7, 1]` | `product = 49, pair = (7, 7)` |
| 3 | Trường hợp biên đúng 2 phần tử trái dấu | `[-5, 4]` | `product = -20, pair = (-5, 4)` |
| 4 | Giá trị lớn kiểm tra tràn số `int` 32-bit | `[100000, -100000, 100000, 0]` | `product = 10000000000, pair = (100000, 100000)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
