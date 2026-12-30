# Bài 025: Find maximum product subarray in a given array (Tìm dãy con liên tiếp có tích lớn nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_025_find_maximum_product_subarray_in_a_given_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa số dương, số âm và số `0`). Hãy tìm tích lớn nhất có thể đạt được của một mảng con liên tiếp (chứa ít nhất một phần tử khi mảng không rỗng).

- **Đầu vào (Input):** Mảng số nguyên `nums` gồm `n` phần tử.
- **Đầu ra (Output):** Số nguyên (`long long`) là tích lớn nhất của một dãy con liên tiếp (trả về `0` nếu mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Khác với bài toán tổng lớn nhất (Kadane), phép nhân có tính chất đặc biệt với số âm và số `0`:
- Một tích rất nhỏ (âm sâu) khi nhân với một số âm tiếp theo sẽ đổi dấu trở thành một tích rất lớn (dương).
- Số `0` sẽ ngắt mạch tích trước đó và đặt lại tích về `0`.

Vì vậy, tại mỗi bước `i`, ta duy trì đồng thời 2 trạng thái:
- `maxEnding`: tích lớn nhất của mảng con liên tiếp kết thúc tại `i`.
- `minEnding`: tích nhỏ nhất (âm nhất) của mảng con liên tiếp kết thúc tại `i`.

Khi gặp `nums[i] < 0`, vai trò của `maxEnding` và `minEnding` hoán đổi cho nhau trước khi nhân với `nums[i]`.

**Cấu trúc dữ liệu:** `std::vector<int>` và 3 biến `long long` (`maxEnding`, `minEnding`, `best`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu mảng rỗng thì trả về `0`.
2. **Bước 2:** Khởi tạo `maxEnding = nums[0]`, `minEnding = nums[0]` và `best = nums[0]`.
3. **Bước 3:** Duyệt `i` từ `1` đến `n - 1`:
   - Gán `curr = nums[i]`.
   - Nếu `curr < 0`, hoán đổi giá trị của `maxEnding` và `minEnding`.
   - Cập nhật `maxEnding = max(curr, maxEnding * curr)`.
   - Cập nhật `minEnding = min(curr, minEnding * curr)`.
   - Cập nhật `best = max(best, maxEnding)`.
4. **Bước 4:** Trả về `best`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Duyệt mảng đúng một lần từ trái sang phải.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng hằng số biến phụ trợ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hỗn hợp số âm, dương và số `0` | `[-6, 4, -5, 8, -10, 0, 8]` | `1600` |
| 2 | Mảng cơ bản có 1 số âm ở giữa | `[2, 3, -2, 4]` | `6` |
| 3 | Chứa số `0` và hai số âm tách rời | `[-2, 0, -1]` | `0` |
| 4 | Mảng gồm toàn số âm | `[-4, -3, -2]` | `12` |
| 5 | Mảng chỉ có 1 phần tử âm | `[-5]` | `-5` |
| 6 | Mảng rỗng | `[]` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
