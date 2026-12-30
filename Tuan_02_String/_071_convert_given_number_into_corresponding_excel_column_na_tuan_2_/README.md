# Bài #071: Convert given number into corresponding excel column name (Chuyển đổi số nguyên dương thành tên cột Excel tương ứng)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_071_convert_given_number_into_corresponding_excel_column_na_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên dương $n$ biểu diễn chỉ số cột trong bảng tính Excel (đánh số từ $1$). Hãy chuyển đổi số $n$ thành tên cột Excel tương ứng sử dụng các chữ cái in hoa từ `A` đến `Z`.
- Quy ước: $1 \rightarrow \text{A}$, $2 \rightarrow \text{B}$, ..., $26 \rightarrow \text{Z}$, $27 \rightarrow \text{AA}$, $28 \rightarrow \text{AB}$, ..., $52 \rightarrow \text{AZ}$, $702 \rightarrow \text{ZZ}$, $703 \rightarrow \text{AAA}$.
- **Input:** Số nguyên `n` (kiểu `long long`). Nếu $n \le 0$, trả về chuỗi rỗng `""`.
- **Output:** Chuỗi ký tự `std::string` là tên cột Excel tương ứng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán tương tự như chuyển đổi số sang hệ cơ số 26, nhưng có điểm khác biệt quan trọng là hệ tên cột Excel là **hệ cơ số 26 song ánh (bijective base-26)** không có chữ số `0` (`A` tương ứng $1$, `Z` tương ứng $26$).
- Để quy về phép chia lấy dư thông thường (phần dư từ $0$ đến $25$), tại mỗi bước ta **giảm `n` đi 1** trước khi lấy `n % 26` và chia nguyên `n /= 26`.
- Sử dụng `std::string` để lưu các ký tự sinh ra từ phải sang trái, sau đó đảo ngược chuỗi bằng `std::reverse`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `n <= 0`, trả về chuỗi rỗng `""`.
2. **Bước 2:** Khởi tạo chuỗi `result` rỗng.
3. **Bước 3:** Lặp khi `n > 0`:
   - Giảm `n` đi 1 (`--n`) để chuyển từ đánh số `1..26` sang `0..25`.
   - Tính ký tự hiện tại: `'A' + (n % 26)` và thêm vào cuối `result`.
   - Cập nhật `n /= 26`.
4. **Bước 4:** Đảo ngược chuỗi `result` vì các ký tự được trích xuất theo thứ tự ngược (từ chữ số cuối về đầu).
5. **Bước 5:** Trả về chuỗi `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log_{26} n)$, vì ở mỗi vòng lặp giá trị $n$ giảm đi khoảng $26$ lần, và thao tác `std::reverse` cũng mất $O(\log_{26} n)$.
- **Độ phức tạp không gian:** $O(\log_{26} n)$ để lưu trữ chuỗi kết quả có độ dài xấp xỉ $\log_{26} n$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (2 ký tự) | `n = 27` | `"AA"` |
| 2 | Trường hợp biên nhỏ nhất hợp lệ | `n = 1` | `"A"` |
| 3 | Trường hợp biên chia hết cho 26 liên tiếp | `n = 702` | `"ZZ"` |
| 4 | Trường hợp nhiều chữ cái khác nhau | `n = 1000` | `"ALL"` |
| 5 | Trường hợp đầu vào không dương | `n = 0` | `""` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
