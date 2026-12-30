# Bài 255: Find smallest missing element from a sorted array (Tìm phần tử nhỏ nhất còn thiếu trong mảng đã sắp xếp)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_255_find_smallest_missing_element_from_a_sorted_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên không âm `nums` đã được sắp xếp tăng dần và các phần tử phân biệt nhau. Hãy tìm số nguyên không âm nhỏ nhất bị thiếu trong mảng.
- **Input:** Mảng số nguyên không âm `nums` đã sắp xếp tăng dần (các phần tử đôi một khác nhau).
- **Output:** Số nguyên không âm nhỏ nhất không xuất hiện trong `nums`. Nếu mảng rỗng hoặc `nums[0] > 0`, kết quả là `0`. Nếu mảng chứa đầy đủ `0, 1, ..., n - 1`, kết quả là `n`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>`.
- **Ý tưởng giải thuật (Chia để trị / Tìm kiếm nhị phân):**
  - Trong một mảng không âm có các phần tử phân biệt và sắp xếp tăng dần, nếu không có phần tử nào bị thiếu từ `0` đến `i`, ta luôn có tính chất `nums[i] == i`.
  - Ngay tại vị trí đầu tiên có phần tử bị thiếu, mọi chỉ số từ vị trí đó trở đi sẽ thỏa mãn `nums[i] > i`.
  - Nhờ tính chất đơn điệu này, tại vị trí giữa `mid`:
    - Nếu `nums[mid] == mid`, toàn bộ đoạn `[left..mid]` đều khớp chỉ số nên phần tử thiếu nhỏ nhất chắc chắn nằm ở nửa phải `[mid + 1..right]`.
    - Nếu `nums[mid] != mid` (tức `nums[mid] > mid`), phần tử thiếu nhỏ nhất có thể là `mid` hoặc nằm ở nửa trái `[left..mid - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu mảng `nums` rỗng thì trả về `0`. Ngược lại khởi tạo biên tìm kiếm `left = 0`, `right = n - 1`.
2. **Bước 2:** Kiểm tra điều kiện dừng đệ quy: nếu `left > right`, trả về `left` (chính là số nhỏ nhất bị thiếu).
3. **Bước 3:** Tính chỉ số giữa `mid = left + (right - left) / 2`.
4. **Bước 4:** So sánh `nums[mid]` với `mid`:
   - Nếu `nums[mid] == mid`, gọi đệ quy tìm kiếm trên nửa phải `[mid + 1, right]`.
   - Ngược lại (`nums[mid] > mid`), gọi đệ quy tìm kiếm trên nửa trái `[left, mid - 1]`.
5. **Bước 5:** Trả về kết quả từ lời gọi đệ quy.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — mỗi bước đệ quy loại bỏ một nửa không gian tìm kiếm.
- **Độ phức tạp không gian:** `O(log n)` — do chi phí ngăn xếp lời gọi đệ quy của thuật toán Chia để trị có độ sâu tối đa `log2(n)` (ngoài mảng đầu vào).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có khoảng trống ở giữa | `[0, 1, 2, 6, 9, 11, 15]` | `3` |
| 2 | Thiếu ngay phần tử đầu tiên `0` | `[1, 2, 3, 4, 6, 9, 11, 15]` | `0` |
| 3 | Không thiếu phần tử nào trong đoạn `0..n-1` | `[0, 1, 2, 3, 4, 5, 6]` | `7` |
| 4 | Trường hợp biên: mảng rỗng | `[]` | `0` |
| 5 | Trường hợp biên: mảng 1 phần tử | `[0]` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
