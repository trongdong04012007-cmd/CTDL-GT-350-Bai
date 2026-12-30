# Bài 323: Check if given array represents min heap or not (Kiểm tra mảng có phải Min Heap hợp lệ hay không)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_323_check_if_given_array_represents_min_heap_or_not_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `N` phần tử (đánh số từ `0`). Hãy kiểm tra xem mảng này có biểu diễn một **Binary Min-Heap** hợp lệ hay không.
- **Đầu vào (Input):** Mảng số nguyên `arr` kích thước `N`.
- **Đầu ra (Output):** `true` nếu mọi nút cha đều nhỏ hơn hoặc bằng các nút con của nó, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng 0-indexed `std::vector<int>` biểu diễn cây nhị phân đầy đủ.
- **Ý tưởng giải thuật:**
  - Trong cây nhị phân đầy đủ `N` phần tử, các nút lá nằm từ chỉ số `⌊N / 2⌋` đến `N - 1` (không có con, luôn thỏa mãn tính chất Heap).
  - Các nút trong (nút có ít nhất một con) chỉ nằm từ chỉ số `0` đến `(N - 2) / 2` (khi `N >= 2`).
  - Do đó chỉ cần duyệt các nút trong `i` từ `0` đến `(N - 2) / 2` và kiểm tra điều kiện:
    - Nếu `2 * i + 1 < N` thì phải có `arr[i] <= arr[2 * i + 1]`.
    - Nếu `2 * i + 2 < N` thì phải có `arr[i] <= arr[2 * i + 2]`.
  - Trường hợp biên `N <= 1` (mảng rỗng hoặc 1 phần tử) luôn là Min-Heap hợp lệ (`true`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Lấy kích thước `n = arr.size()`. Nếu `n <= 1`, trả về `true`.
2. **Bước 2:** Duyệt `i` từ `0` đến `(n - 2) / 2`:
   - Tính `left = 2 * i + 1` và `right = 2 * i + 2`.
   - Nếu `left < n` và `arr[i] > arr[left]`, trả về `false`.
   - Nếu `right < n` và `arr[i] > arr[right]`, trả về `false`.
3. **Bước 3:** Nếu toàn bộ các nút trong đều thỏa mãn, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(N)` — chỉ duyệt tối đa `⌊N / 2⌋` nút trong, mỗi nút kiểm tra tối đa 2 nút con trong `O(1)`.
- **Độ phức tạp không gian:** `O(1)` — chỉ dùng các biến chỉ số cục bộ, không cấp phát thêm bộ nhớ hay ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1a | Min-Heap hợp lệ (đầy đủ) | `[1, 3, 2, 7, 6, 4, 5]` | `true` |
| 1b | Min-Heap hợp lệ | `[10, 15, 14, 25, 30]` | `true` |
| 2a | Vi phạm ngay tại gốc | `[90, 15, 10, 7, 12, 2]` | `false` |
| 2b | Vi phạm ở con phải nút trong | `[1, 3, 2, 7, 6, 4, 0]` | `false` |
| 3a | Mảng rỗng | `[]` | `true` |
| 3b | Mảng 1 phần tử | `[5]` | `true` |
| 3c | Mảng 2 phần tử không hợp lệ | `[5, 3]` | `false` |
| 3d | Có số âm và phần tử trùng lặp | `[-5, -5, -2, 0, -1]` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
