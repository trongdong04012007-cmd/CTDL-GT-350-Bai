# Bài 226: Find two numbers with maximum sum formed by array digits (Tìm hai số có tổng lớn nhất tạo từ các chữ số trong mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_226_find_two_numbers_with_maximum_sum_formed_by_array_digit_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chỉ gồm các chữ số từ `0` đến `9`. Hãy sử dụng **tất cả** các chữ số trong mảng để ghép thành **hai số nguyên** sao cho tổng của hai số này đạt giá trị lớn nhất có thể.

- **Đầu vào (Input):** Mảng các chữ số nguyên `digits` ($0 \le digits[i] \le 9$).
- **Đầu ra (Output):** Cặp hai số `(num1, num2)` có tổng `num1 + num2` lớn nhất.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Tham lam kết hợp Sắp xếp):**
  - Để tổng hai số lớn nhất, các chữ số có giá trị lớn hơn phải được đặt ở các hàng có trọng số cao hơn (hàng lớn nhất của cả hai số).
  - Vì vậy, ta **sắp xếp mảng chữ số giảm dần**.
  - Lần lượt lấy từng cặp chữ số từ lớn đến nhỏ chia đều xen kẽ vào vị trí tiếp theo của `num1` (chỉ số chẵn) và `num2` (chỉ số lẻ).
  - Nếu tổng số chữ số là lẻ, chữ số cuối cùng (nhỏ nhất) được ghép vào cuối `num1`, giúp hàng cao nhất của `num1` có trọng số lớn hơn hẳn (vì chứa chữ số lớn nhất toàn mảng).
  - Các chữ số `0` tự động rơi về cuối (hàng đơn vị) nên không làm giảm giá trị các hàng cao.
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu các chữ số và `std::pair<long long, long long>` lưu cặp số kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `digits` rỗng, trả về cặp `(0, 0)`.
2. **Bước 2:** Sắp xếp mảng `digits` theo thứ tự giảm dần bằng `std::sort` với `std::greater<int>()`.
3. **Bước 3:** Khởi tạo `num1 = 0`, `num2 = 0`.
4. **Bước 4:** Duyệt chỉ số `i` từ `0` đến `digits.size() - 1`:
   - Nếu `i` chẵn (`i % 2 == 0`): cập nhật `num1 = num1 * 10 + digits[i]`.
   - Nếu `i` lẻ (`i % 2 == 1`): cập nhật `num2 = num2 * 10 + digits[i]`.
5. **Bước 5:** Trả về cặp `(num1, num2)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ — Chi phí chủ yếu đến từ bước sắp xếp `n` chữ số; vòng lặp ghép số chỉ mất $O(n)$. (Có thể tối ưu thành $O(n)$ bằng Counting Sort vì chữ số chỉ từ `0..9`, tuy nhiên `std::sort` tổng quát và gọn gàng cho tuần Sorting).
- **Độ phức tạp không gian:** $O(n)$ (cho bản sao mảng đầu vào) hoặc $O(1)$ phụ nếu sắp xếp tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Số lượng chữ số chẵn | `[4, 6, 2, 7, 9, 8]` | `(974, 862)`, tổng = `1836` |
| 2 | Số lượng chữ số lẻ và có số `0` | `[9, 2, 5, 6, 0, 4, 7]` | `(9640, 752)`, tổng = `10392` |
| 3 | Trường hợp biên (toàn số `0` và mảng 1 phần tử) | `[0, 0, 0, 0]` và `[5]` | `(0, 0)` và `(5, 0)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
