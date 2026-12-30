# Bài 033: Maximum Product Subset Problem (Bài toán tích lớn nhất của tập con)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_033_maximum_product_subset_problem_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chứa số dương, số âm và số `0`). Hãy tìm tích lớn nhất có thể tạo được từ một **tập con khác rỗng** bất kỳ của mảng `nums`.

- **Đầu vào:** Mảng số nguyên `nums`.
- **Đầu ra:** Một số nguyên (`long long`) là tích lớn nhất của một tập con khác rỗng trong `nums`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Các số `0` luôn kéo tích về `0`, nên nói chung ta bỏ qua các số `0` khi nhân các phần tử khác `0`.
- Mọi số dương đều làm tăng độ lớn tích và không đổi dấu, nên luôn chọn toàn bộ số dương.
- Với các số âm:
  - Nếu có **số lượng chẵn** số âm, tích của tất cả chúng là số dương nên chọn hết.
  - Nếu có **số lượng lẻ** số âm, ta cần loại bỏ đúng **1 số âm có giá trị tuyệt đối nhỏ nhất** (tức số âm lớn nhất, gần `0` nhất) để các số âm còn lại tạo thành tích dương lớn nhất.
- Cần xử lý đặc biệt các trường hợp biên:
  - Mảng chỉ có 1 phần tử: bắt buộc chọn phần tử đó (kể cả khi âm).
  - Toàn bộ mảng là `0`, hoặc chỉ có đúng 1 số âm kèm các số `0` (không có số dương): khi đó chọn `{0}` cho tích `0` lớn hơn số âm.
- **Cấu trúc dữ liệu:** Duyệt tuyến tính trên `std::vector<int>` với các biến đếm và tích `long long`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra biên: nếu mảng rỗng trả về `0`; nếu $n = 1$ trả về `nums[0]`.
2. **Bước 2:** Khởi tạo `zeros = 0`, `negatives = 0`, `positives = 0`, `maxNegative = INT_MIN`, `product = 1`.
3. **Bước 3:** Duyệt từng phần tử `val` trong `nums`:
   - Nếu `val == 0`: tăng `zeros` và bỏ qua.
   - Nếu `val < 0`: tăng `negatives`, cập nhật `maxNegative = max(maxNegative, val)`.
   - Nếu `val > 0`: tăng `positives`.
   - Nhân `product *= val`.
4. **Bước 4:** Nếu `zeros == n` hoặc `(negatives == 1 && positives == 0 && zeros > 0)`, trả về `0`.
5. **Bước 5:** Nếu `negatives % 2 == 1`, chia `product /= maxNegative` để loại bỏ số âm gần `0` nhất, rồi trả về `product`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Chỉ cần duyệt mảng đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng hằng số biến đếm và biến tích.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số lượng lẻ số âm và số 0 | `[-6, 4, -5, 8, -10, 0, 8]` | `15360` |
| 2 | Mảng có 1 số âm, các số dương và số 0 | `[4, -8, 0, 8]` | `32` |
| 3 | Trường hợp biên (1 số âm kèm số 0) | `[-5, 0]` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
