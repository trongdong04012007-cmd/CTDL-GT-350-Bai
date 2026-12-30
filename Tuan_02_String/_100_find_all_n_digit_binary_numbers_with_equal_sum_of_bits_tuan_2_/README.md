# Bài 100: Find all N-digit binary numbers with equal sum of bits in its two halves (Tìm tất cả số nhị phân N chữ số có tổng bit ở hai nửa bằng nhau)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_100_find_all_n_digit_binary_numbers_with_equal_sum_of_bits_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho số nguyên $N$. Hãy tìm tất cả các số nhị phân độ dài $N$ (cho phép số `0` đứng đầu) sao cho tổng các bit ở nửa đầu ($\lfloor N/2 \rfloor$ bit đầu) bằng tổng các bit ở nửa sau ($\lfloor N/2 \rfloor$ bit cuối). Nếu $N$ lẻ, bit chính giữa không thuộc nửa nào và có thể nhận giá trị `'0'` hoặc `'1'`.
- **Input:** Số nguyên `n`.
- **Output:** Danh sách tất cả chuỗi nhị phân độ dài `n` thỏa điều kiện, sắp xếp theo thứ tự từ điển tăng dần (trả về danh sách rỗng nếu $N \le 0$).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng kỹ thuật **Quay lui có cắt tỉa (Backtracking with Pruning)** xây dựng đồng thời nửa trái `left` và nửa phải `right` có cùng độ dài `halfLen = n / 2`:
- Duy trì biến `diff` biểu diễn hiệu số bit `1` giữa nửa trái và nửa phải.
- Tại vị trí `pos`, nếu `|diff| > halfLen - pos` thì không thể cân bằng được ở các bước còn lại nên cắt tỉa ngay.
- Khi điền xong cả `halfLen` vị trí và `diff == 0`:
  - Nếu $N$ chẵn, ghép `left + right`.
  - Nếu $N$ lẻ, chèn `'0'` và `'1'` vào giữa để tạo hai chuỗi `left + "0" + right` và `left + "1" + right`.
- Cuối cùng sắp xếp kết quả theo thứ tự từ điển.
- **Cấu trúc dữ liệu:** Hai `std::string` (`left`, `right`) độ dài `n / 2` và `std::vector<std::string>` lưu kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $N \le 0$, trả về danh sách rỗng.
2. **Bước 2:** Tính `halfLen = N / 2`, `isOdd = (N % 2 != 0)` và khởi tạo hai chuỗi `left`, `right` độ dài `halfLen`.
3. **Bước 3:** Gọi hàm đệ quy `generateEqualHalves(halfLen, 0, 0, isOdd, left, right, result)`:
   - Nếu `|diff| > halfLen - pos`, quay lui.
   - Nếu `pos == halfLen`: nếu `diff == 0`, thêm `left + right` (nếu chẵn) hoặc `left + "0" + right` và `left + "1" + right` (nếu lẻ) vào `result`.
   - Ngược lại, thử lần lượt 4 cặp `(0, 0)`, `(0, 1)`, `(1, 0)`, `(1, 1)` cho `(left[pos], right[pos])` và cập nhật `diff` tương ứng (`diff`, `diff - 1`, `diff + 1`, `diff`).
4. **Bước 4:** Sắp xếp `result` tăng dần bằng `std::sort` và trả về.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Số lượng chuỗi hợp lệ là $\binom{N}{\lfloor N/2 \rfloor}$ (khi $N$ chẵn) hoặc $2\binom{N-1}{\lfloor N/2 \rfloor}$ (khi $N$ lẻ), xấp xỉ $O(2^N / \sqrt{N})$. Tính thêm thao tác tạo chuỗi và sắp xếp kết quả $M$ phần tử tốn $O(N \cdot M + M \log M) \approx O(N \cdot 2^N / \sqrt{N})$.
- **Độ phức tạp không gian:** $O(N \cdot M)$ để lưu toàn bộ kết quả đầu ra; không gian ngăn xếp đệ quy là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | $N$ chẵn ($N = 4$) | `N = 4` | `[0000, 0101, 0110, 1001, 1010, 1111]` |
| 2 | $N$ lẻ ($N = 3$) | `N = 3` | `[000, 010, 101, 111]` |
| 3 | Trường hợp biên ($N = 1$ và $N = 0$) | `N = 1`, `N = 0` | `[0, 1], (empty)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
