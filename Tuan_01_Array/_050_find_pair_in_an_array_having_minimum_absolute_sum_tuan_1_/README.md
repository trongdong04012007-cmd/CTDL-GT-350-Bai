# Bài 050: Find pair in an array having minimum absolute sum (Tìm cặp phần tử có giá trị tuyệt đối tổng nhỏ nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_050_find_pair_in_an_array_having_minimum_absolute_sum_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể đã sắp xếp hoặc chưa). Hãy tìm một cặp phần tử tại hai vị trí khác nhau `(a, b)` sao cho giá trị tuyệt đối của tổng `|a + b|` là nhỏ nhất.

- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Cặp số `(a, b)` có `|a + b|` nhỏ nhất (hoặc thông báo không có cặp hợp lệ nếu mảng có ít hơn 2 phần tử).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để xử lý tổng quát cho cả mảng chưa sắp xếp lẫn đã sắp xếp, ta sắp xếp một bản sao của mảng theo thứ tự tăng dần rồi dùng kỹ thuật **Hai con trỏ (Two Pointers)**:
- Đặt `low = 0` ở đầu mảng và `high = n - 1` ở cuối mảng.
- Tính `sum = nums[low] + nums[high]` (dùng kiểu `long long` để tránh tràn số khi cộng).
- Nếu `|sum|` nhỏ hơn kỷ lục hiện tại thì cập nhật cặp kết quả.
- Nếu `sum == 0`, dừng ngay vì `0` là giá trị tuyệt đối nhỏ nhất có thể.
- Nếu `sum < 0`, tăng `low` để tổng tăng lên gần `0` hơn; ngược lại giảm `high` để tổng giảm xuống gần `0` hơn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `nums.size() < 2` thì trả về `false`.
2. **Bước 2:** Sắp xếp mảng tăng dần bằng `std::sort`.
3. **Bước 3:** Khởi tạo `low = 0`, `high = n - 1`, `minAbsSum = LLONG_MAX`.
4. **Bước 4:** Trong khi `low < high`:
   - Tính `sum = (long long)nums[low] + nums[high]` và `absSum = |sum|`.
   - Nếu `absSum < minAbsSum`, cập nhật `minAbsSum = absSum` và `bestPair = {nums[low], nums[high]}`.
   - Nếu `sum == 0`, thoát vòng lặp. Nếu `sum < 0`, tăng `low`; ngược lại giảm `high`.
5. **Bước 5:** Trả về `true` cùng cặp `bestPair`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ do bước sắp xếp (nếu mảng đầu vào đã được sắp xếp sẵn và bỏ qua bước `sort`, độ phức tạp chỉ còn $O(n)$).
- **Độ phức tạp không gian:** $O(n)$ do truyền bản sao mảng để không làm thay đổi dữ liệu gốc của người gọi (hoặc $O(1)$ phụ nếu sắp xếp trực tiếp trên mảng đầu vào).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng tăng dần âm & dương | `[-6, -5, -3, 0, 2, 4, 9]` | Cặp có `\|sum\| = 1` (ví dụ `(-5, 4)`) |
| 2 | Mảng chưa sắp xếp có cặp đối nhau | `[1, -4, 7, 4, -9]` | `(-4, 4)` với `\|sum\| = 0` |
| 3 | Toàn số âm | `[-10, -7, -3, -1]` | `(-3, -1)` với `\|sum\| = 4` |
| 4 | Trường hợp biên 1 phần tử | `[42]` | Không có cặp hợp lệ |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
