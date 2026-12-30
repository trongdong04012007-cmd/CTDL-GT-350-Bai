# Bài #012: Replace each element of array with product of every other element without using / operator (Thay mỗi phần tử bằng tích các phần tử còn lại không dùng phép chia)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_012_replace_each_element_of_array_with_product_of_every_oth_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Hãy thay thế mỗi phần tử tại vị trí `i` bằng **tích của tất cả các phần tử khác trong mảng** (tức các phần tử ở chỉ số `j != i`) mà **không được sử dụng toán tử chia (`/`)**.
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n` (dùng kiểu `long long` để tránh tràn số khi nhân).
- **Đầu ra (Output):** Mảng `nums` đã được cập nhật sao cho `nums[i]` bằng tích các phần tử còn lại (với mảng 1 phần tử thì tích rỗng bằng `1`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì tính tổng tích rồi chia cho `nums[i]` (vừa vi phạm đề bài vừa lỗi khi có phần tử `0`), ta tách tích cần tìm tại vị trí `i` thành hai phần:
`ProductExceptSelf[i] = (Tích các phần tử bên trái i) × (Tích các phần tử bên phải i)`.
- Sử dụng một mảng `result` kích thước `n` để lưu tích tiền tố (bên trái `i`) ở lượt duyệt xuôi.
- Ở lượt duyệt ngược từ phải sang trái, chỉ cần một biến tích luỹ `rightProduct` nhân dồn vào `result[i]` và cập nhật `rightProduct *= nums[i]`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu mảng rỗng (`n == 0`), kết thúc ngay.
- **Bước 2:** Khởi tạo mảng `result` kích thước `n` với giá trị ban đầu `1`, và biến `leftProduct = 1`.
- **Bước 3 (Duyệt từ trái sang phải):** Với `i` từ `0` đến `n - 1`:
  - Gán `result[i] = leftProduct`.
  - Cập nhật `leftProduct *= nums[i]`.
- **Bước 4 (Duyệt từ phải sang trái):** Khởi tạo `rightProduct = 1`. Với `i` từ `n - 1` về `0`:
  - Cập nhật `result[i] *= rightProduct`.
  - Cập nhật `rightProduct *= nums[i]`.
- **Bước 5:** Gán `nums = result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Duyệt mảng 2 lần độc lập (mỗi lần `n` bước).
- **Độ phức tạp không gian:** `O(n)` — Do sử dụng mảng `result` để lưu kết quả trung gian trước khi ghi đè lại `nums` (nếu chỉ trả về mảng kết quả mới thì bộ nhớ phụ ngoài output là `O(1)`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng số dương cơ bản | `[1, 2, 3, 4, 5]` | `[120, 60, 40, 30, 24]` |
| 2 | Mảng chứa 1 phần tử `0` và số âm | `[-1, 2, 0, -3, 4]` | `[0, 0, 24, 0, 0]` |
| 3 | Mảng chứa từ 2 phần tử `0` trở lên | `[0, 2, 0, 4]` | `[0, 0, 0, 0]` |
| 4 | Mảng có 1 phần tử | `[7]` | `[1]` |
| 5 | Mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
