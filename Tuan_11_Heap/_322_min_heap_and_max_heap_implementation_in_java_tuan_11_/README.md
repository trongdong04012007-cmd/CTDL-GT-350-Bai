# Bài 322: Min Heap and Max Heap Implementation in Java (Cài đặt Min Heap và Max Heap theo mô hình Java bằng C++11)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_322_min_heap_and_max_heap_implementation_in_java_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11, mô phỏng sát thiết kế lớp Heap trong Java)

## 1. Mô tả bài toán
Cài đặt đầy đủ cấu trúc dữ liệu **Min Heap** và **Max Heap** với giao diện phương thức đặc trưng trong Java (`insert`, `peek`, `poll`, `isEmpty`, `size`, `heapifyUp`, `heapifyDown`, `hasLeftChild`, `hasRightChild`, `hasParent`), được hiện thực bằng ngôn ngữ C++11 chuẩn theo quy chuẩn biên dịch của dự án.
- **Đầu vào (Input):** Các thao tác thêm phần tử (`insert`), xem đầu (`peek`) và lấy đầu (`poll`).
- **Đầu ra (Output):** Giá trị trả về từ `peek()` và thứ tự phần tử rút ra từ `poll()` (tăng dần với `MinHeap`, giảm dần với `MaxHeap`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ghi chú chuyển ngữ Java → C++11:** Trong Java, `MinHeap`/`MaxHeap` thường dùng mảng `int[] items` kèm các hàm helper `getLeftChildIndex`, `getRightChildIndex`, `getParentIndex`, `hasLeftChild`, `hasRightChild`, `hasParent`, `ensureExtraCapacity`, cùng API `peek()` và `poll()`. Phiên bản C++11 này ánh xạ 1-1 thiết kế đó vào lớp `ArrayBinaryHeap<Compare>` dùng `std::vector<int> items` (tự động cấp phát mở rộng tương đương `Arrays.copyOf`), tách biệt hai biến thể qua comparator:
  - `JavaStyleMinHeap = ArrayBinaryHeap<std::less<int>>`
  - `JavaStyleMaxHeap = ArrayBinaryHeap<std::greater<int>>`
- **Ý tưởng giải thuật:** Duy trì bất biến Heap qua `heapifyUp()` khi thêm phần tử mới và `heapifyDown()` sau khi rút phần tử gốc.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Insert):** Đưa phần tử mới vào cuối `items` (`push_back`), sau đó gọi `heapifyUp()`.
2. **Bước 2 (HeapifyUp):** Khi phần tử hiện tại còn cha và có độ ưu tiên cao hơn cha (`hasHigherPriority(items[index], items[parent])`), hoán đổi hai vị trí và cập nhật `index = parent`.
3. **Bước 3 (Poll):** Lấy `items[0]`, dời phần tử cuối mảng lên `items[0]`, xóa phần tử cuối (`pop_back()`), và gọi `heapifyDown()` nếu mảng chưa rỗng.
4. **Bước 4 (HeapifyDown):** Lặp khi còn con trái; chọn con có độ ưu tiên cao hơn giữa con trái và con phải (`preferredChildIndex`), nếu con đó ưu tiên hơn nút hiện tại thì hoán đổi và tiếp tục đi xuống.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `peek()`, `isEmpty()`, `size()`: `O(1)`.
  - `insert()`, `poll()`: `O(log N)` do độ cao tối đa của cây nhị phân đầy đủ là `⌊log₂ N⌋`.
- **Độ phức tạp không gian:** `O(N)` cho mảng lưu `N` phần tử, và `O(1)` bộ nhớ phụ cho `heapifyUp`/`heapifyDown`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn và `poll()` toàn bộ | `[3, 1, 6, 5, 2, 4]` | MinHeap: `[1, 2, 3, 4, 5, 6]`; MaxHeap: `[6, 5, 4, 3, 2, 1]` |
| 2 | Xen kẽ `insert` và `poll` | `insert(10,4,15) -> poll -> insert(2,20) -> poll -> poll` | Các lần `poll()` trả về `[4, 2, 10]` |
| 3 | Biên: rỗng, 1 phần tử, số âm & trùng | MaxHeap `[-1, -5, -1, 0, 3]` | MaxHeap `poll()`: `[3, 0, -1, -1, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
