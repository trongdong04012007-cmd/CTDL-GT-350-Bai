# Bài 326: Sort a K-Sorted Array (Sắp xếp mảng gần đúng / K-Sorted Array)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_326_sort_a_k_sorted_array_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `N` phần tử là một **K-Sorted Array** (mảng gần sắp xếp): mỗi phần tử ban đầu chỉ cách vị trí đúng của nó sau khi sắp xếp tối đa `K` vị trí (về bên trái hoặc bên phải). Hãy sắp xếp mảng tăng dần hiệu quả hơn `O(N log N)`.
- **Đầu vào (Input):** Mảng số nguyên `arr` và số nguyên `K >= 0`.
- **Đầu ra (Output):** Mảng `arr` đã được sắp xếp theo thứ tự tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** **Min-Heap** kích thước tối đa `K + 1` (`std::priority_queue<int, std::vector<int>, std::greater<int>>`).
- **Ý tưởng giải thuật:**
  - Vì mọi phần tử chỉ lệch khỏi vị trí đúng tối đa `K` bước, nên phần tử nhỏ nhất toàn cục (đáng lẽ đứng ở chỉ số `0`) chắc chắn phải nằm trong `K + 1` phần tử đầu tiên (từ chỉ số `0` đến `min(N - 1, K)`).
  - Tương tự, sau khi đặt phần tử nhỏ nhất vào vị trí `0`, phần tử đứng ở vị trí `1` chắc chắn nằm trong cửa sổ trượt `K + 1` phần tử tiếp theo chưa được đặt!
  - Dùng một Min-Heap làm cửa sổ trượt kích thước `K + 1` giúp tìm và trích xuất phần tử nhỏ nhất ở mỗi bước chỉ trong `O(log K)` thay vì `O(log N)`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `N <= 1` hoặc `K <= 0`, trả về `arr` ngay.
2. **Bước 2:** Đẩy `initialCount = min(N, K + 1)` phần tử đầu tiên của `arr` vào `minHeap`. Đặt `writeIdx = 0`.
3. **Bước 3:** Duyệt `i` từ `initialCount` đến `N - 1`:
   - Gán `arr[writeIdx++] = minHeap.top()` và gọi `minHeap.pop()`.
   - Đẩy `arr[i]` vào `minHeap`.
4. **Bước 4:** Khi đã duyệt hết mảng, lần lượt lấy các phần tử còn lại từ `minHeap` ghi vào `arr[writeIdx++]` cho đến khi `minHeap` rỗng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(N log K)` (cụ thể hơn là `O(N log(min(N, K + 1)))`) — mỗi phần tử được đưa vào và lấy ra khỏi Min-Heap kích thước tối đa `K + 1` đúng một lần. Khi `K` nhỏ hoặc hằng số, độ phức tạp tiệm cận `O(N)`.
- **Độ phức tạp không gian:** `O(min(N, K + 1))` (tức `O(K)`) cho Min-Heap lưu cửa sổ phần tử đang xét.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng K-sorted chuẩn (`K = 2`) | `[1, 4, 5, 2, 3, 7, 8, 6, 10, 9]`, `K = 2` | `[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]` |
| 2a | Biên `K = 0` (đã sắp xếp) | `[1, 2, 3, 4]`, `K = 0` | `[1, 2, 3, 4]` |
| 2b | Biên `K >= N` | `[5, 1, 4, 2, 3]`, `K = 10` | `[1, 2, 3, 4, 5]` |
| 2c | Mảng rỗng | `[]`, `K = 3` | `[]` |
| 2d | Mảng 1 phần tử | `[7]`, `K = 2` | `[7]` |
| 3 | Số âm và giá trị trùng lặp | `[-1, -5, -3, 2, 0, 2]`, `K = 2` | `[-5, -3, -1, 0, 2, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
