# Bài 324: Convert Max Heap to Min Heap in linear time (Chuyển đổi Max Heap sang Min Heap trong thời gian tuyến tính)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_324_convert_max_heap_to_min_heap_in_linear_time_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên biểu diễn một **Max-Heap**. Hãy chuyển đổi mảng đó **tại chỗ (in-place)** thành một **Min-Heap** hợp lệ trong thời gian tuyến tính `O(N)`.
- **Đầu vào (Input):** Mảng số nguyên `arr` đang thỏa mãn tính chất Max-Heap.
- **Đầu ra (Output):** Mảng `arr` sau khi biến đổi thỏa mãn tính chất Min-Heap và giữ nguyên đa tập hợp (multiset) các phần tử ban đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên mảng `std::vector<int>` theo mô hình cây nhị phân đầy đủ 0-indexed.
- **Ý tưởng giải thuật:**
  - Nếu chèn từng phần tử vào Min-Heap mới sẽ tốn `O(N log N)`.
  - Thay vào đó, ta bỏ qua thứ tự Max-Heap hiện tại và áp dụng thuật toán **Bottom-Up Min-Heapify (Floyd's algorithm)**: duyệt ngược từ nút cha cuối cùng `i = (N / 2) - 1` về gốc `0`, gọi `minHeapify(arr, N, i)` để đẩy từng phần tử xuống đúng vị trí trong cây con.
  - Vì phần lớn các nút nằm gần tầng lá có chiều cao cây con rất nhỏ (`h = 0, 1, 2`), tổng chi phí thực tế là tuyến tính `O(N)`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xác định kích thước mảng `n = arr.size()`. Nếu `n <= 1`, mảng đã là Min-Heap hợp lệ.
2. **Bước 2:** Duyệt chỉ số `i` từ `(n / 2) - 1` giảm dần về `0`.
3. **Bước 3:** Tại mỗi `i`, chạy vòng lặp `minHeapify`:
   - Tìm chỉ số có giá trị nhỏ nhất (`smallest`) trong bộ ba `(i, 2*i + 1, 2*i + 2)` (trong phạm vi `< n`).
   - Nếu `smallest == i`, dừng vòng lặp.
   - Hoán đổi `arr[i]` với `arr[smallest]`, gán `i = smallest` và lặp tiếp.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(N)`. Ở độ cao `h` tính từ đáy cây, có tối đa `⌈N / 2^(h+1)⌉` nút và mỗi nút tốn tối đa `O(h)` phép so sánh/hoán đổi. Tổng công việc: `∑ (N / 2^(h+1)) · h <= N · ∑ (h / 2^(h+1)) = 2N = O(N)`.
- **Độ phức tạp không gian:** `O(1)` bộ nhớ phụ vì `minHeapify` được viết bằng vòng lặp (không đệ quy) và biến đổi mảng tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Max-Heap) | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Max-Heap chuẩn có số âm | `[9, 4, 7, 1, -2, 6, 5]` | Min-Heap hợp lệ, ví dụ `[-2, 1, 5, 9, 4, 6, 7]` (`isMinHeap == true`, bảo toàn phần tử) |
| 2a | Mảng rỗng | `[]` | `[]` (`isMinHeap == true`) |
| 2b | Mảng 1 phần tử | `[10]` | `[10]` (`isMinHeap == true`) |
| 3a | Nhiều phần tử trùng lặp | `[20, 18, 10, 12, 9, 9, 3, 5, 6, 8]` | Min-Heap hợp lệ bảo toàn đủ phần tử (`isMinHeap == true`) |
| 3b | Toàn số âm | `[-1, -2, -3, -4, -5]` | Min-Heap hợp lệ, ví dụ `[-5, -4, -3, -1, -2]` (`isMinHeap == true`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
