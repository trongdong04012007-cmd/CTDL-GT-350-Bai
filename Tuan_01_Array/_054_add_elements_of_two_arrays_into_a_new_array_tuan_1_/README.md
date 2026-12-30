# Bài 054: Add elements of two arrays into a new array (Cộng phần tử hai mảng và tách chữ số vào mảng mới)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_054_add_elements_of_two_arrays_into_a_new_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai mảng số nguyên không âm `a` (kích thước $m$) và `b` (kích thước $n$). Hãy cộng từng cặp phần tử tương ứng `a[i] + b[i]` rồi đưa kết quả vào một mảng mới. Nếu tổng (hoặc phần tử còn dư ở mảng dài hơn) có nhiều hơn một chữ số, ta tách từng chữ số theo thứ tự từ trái sang phải (từ hàng lớn nhất đến hàng đơn vị) rồi chèn lần lượt vào mảng kết quả.

- **Input:** Hai mảng số nguyên không âm `a` và `b`.
- **Output:** Mảng mới chứa các chữ số sau khi cộng từng phần tử tương ứng và xử lý các phần tử dư.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng `std::vector<int>` để lưu mảng kết quả động do số lượng chữ số đầu ra phụ thuộc vào giá trị các tổng.
- Dùng kỹ thuật tách chữ số bằng phép chia lấy dư (`% 10`) và chia nguyên (`/ 10`) kết hợp đảo ngược đoạn vừa thêm (`std::reverse`) để không phải cấp phát thêm chuỗi hay mảng trung gian.
- Duyệt phần chung của hai mảng theo `min(m, n)`, sau đó tiếp tục tách chữ số cho phần còn dư của mảng dài hơn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo vector rỗng `result` và tính `minLen = min(a.size(), b.size())`.
2. **Bước 2:** Duyệt `i` từ `0` đến `minLen - 1`:
   - Tính `sum = (long long)a[i] + b[i]`.
   - Gọi hàm `appendDigits(sum, result)`: nếu `sum == 0` thì đẩy `0`; ngược lại liên tục lấy `sum % 10` đẩy vào `result` rồi chia `sum /= 10`, sau đó đảo ngược đoạn các chữ số vừa thêm để giữ đúng thứ tự từ trái sang phải.
3. **Bước 3:** Duyệt phần dư của mảng `a` từ `minLen` đến `a.size() - 1` (nếu có) và gọi `appendDigits(a[i], result)`.
4. **Bước 4:** Duyệt phần dư của mảng `b` từ `minLen` đến `b.size() - 1` (nếu có) và gọi `appendDigits(b[i], result)`.
5. **Bước 5:** Trả về vector `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(D)$, trong đó $D$ là tổng số chữ số của các tổng và phần tử dư (tương đương $O((m + n) \cdot \log_{10} V)$ với $V$ là giá trị lớn nhất của tổng hai phần tử). Vì số chữ số của kiểu nguyên 64-bit tối đa là 19, thực tế thuật toán chạy tuyến tính $O(m + n)$.
- **Độ phức tạp không gian:** $O(D)$ cho mảng kết quả đầu ra và $O(1)$ bộ nhớ phụ trợ khi tách chữ số.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản, độ dài khác nhau | `a = [23, 5, 2, 7, 87]`, `b = [4, 67, 2, 8]` | `[2, 7, 7, 2, 4, 1, 5, 8, 7]` |
| 2 | Một mảng rỗng, mảng còn lại có số `0` | `a = []`, `b = [0, 105, 9]` | `[0, 1, 0, 5, 9]` |
| 3 | Cả hai mảng đều rỗng | `a = []`, `b = []` | `[]` |
| 4 | Mảng `b` dài hơn và có tổng tạo số `0`, `100` | `a = [0, 99]`, `b = [0, 1, 42, 5]` | `[0, 1, 0, 0, 4, 2, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
