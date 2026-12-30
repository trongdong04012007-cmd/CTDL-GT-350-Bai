# Bài 320: Introduction to Priority Queues using Binary Heaps (Giới thiệu Hàng đợi ưu tiên bằng Binary Heap)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_320_introduction_to_priority_queues_using_binary_heaps_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Hàng đợi ưu tiên (Priority Queue)** sử dụng **Binary Max-Heap** lưu trữ trên mảng động (`std::vector<int>`), hỗ trợ đầy đủ các thao tác cơ bản:
- `insert(p)`: Thêm một phần tử có độ ưu tiên `p`.
- `extractMax()`: Lấy và xóa phần tử có độ ưu tiên lớn nhất.
- `getMax()`: Xem phần tử lớn nhất hiện tại mà không xóa.
- `changePriority(i, newPriority)`: Thay đổi độ ưu tiên của phần tử tại chỉ số `i`.
- `removeAt(i)`: Xóa phần tử tại chỉ số `i`.
- **Đầu vào (Input):** Chuỗi các thao tác chèn, lấy cực đại, thay đổi ưu tiên và xóa trên hàng đợi ưu tiên.
- **Đầu ra (Output):** Kết quả trả về từ các thao tác truy vấn/lấy phần tử và trạng thái hợp lệ của Max-Heap sau mỗi bước.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cây nhị phân đầy đủ được biểu diễn bằng mảng 0-indexed (`std::vector<int> heap`):
  - Cha của nút `i`: `(i - 1) / 2`
  - Con trái của nút `i`: `2 * i + 1`
  - Con phải của nút `i`: `2 * i + 2`
- **Ý tưởng giải thuật:** Duy trì bất biến Max-Heap (`heap[parent] >= heap[child]`) thông qua hai thao tác cơ sở:
  - `siftUp(i)`: Đẩy phần tử tăng giá trị đi lên về phía gốc cho đến khi nhỏ hơn hoặc bằng cha.
  - `siftDown(i)`: Đẩy phần tử giảm giá trị đi xuống về phía lá bằng cách đổi chỗ với con lớn hơn.
  - Khi `removeAt(i)`, thay thế phần tử tại `i` bằng phần tử cuối mảng (`heap.back()`), xóa cuối mảng rồi gọi `siftUp(i)` hoặc `siftDown(i)` tùy giá trị mới lớn hơn hay nhỏ hơn giá trị cũ, giúp tránh hoàn toàn nguy cơ tràn số so với cách gán `INT_MAX`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Insert):** Đưa phần tử mới `p` vào cuối `vector` và gọi `siftUp(size - 1)` để khôi phục thứ tự Max-Heap.
2. **Bước 2 (ExtractMax):** Lưu `heap[0]`, đưa phần tử cuối lên `heap[0]`, gọi `pop_back()`, và gọi `siftDown(0)` nếu heap chưa rỗng.
3. **Bước 3 (ChangePriority):** Cập nhật `heap[i] = newPriority`; nếu giá trị tăng thì gọi `siftUp(i)`, nếu giảm thì gọi `siftDown(i)`.
4. **Bước 4 (RemoveAt):** Đưa phần tử cuối lên vị trí `i`, xóa cuối mảng, rồi cân bằng lại tại `i` bằng `siftUp(i)` hoặc `siftDown(i)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `getMax()`, `empty()`, `size()`: `O(1)`.
  - `insert()`, `extractMax()`, `changePriority()`, `removeAt()`: `O(log N)` do chiều cao của Binary Heap với `N` phần tử là `⌊log₂ N⌋`.
- **Độ phức tạp không gian:** `O(N)` để lưu trữ `N` phần tử trong `std::vector<int>`, và `O(1)` bộ nhớ phụ cho mỗi thao tác (dùng vòng lặp thay cho đệ quy).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn và rút liên tiếp | Chèn `[45, 20, 14, 12, 31, 7, 11, 13, 7]`, gọi `extractMax()` hết | `[45, 31, 20, 14, 13, 12, 11, 7, 7]` |
| 2 | Thay đổi ưu tiên và xóa | Chèn `[10, 20, 30, 40, 50]`, `changePriority(2, 60)`, `removeAt(1)`, gọi `extractMax()` | `60` (còn lại 4 phần tử hợp lệ) |
| 3 | Biên: rỗng, 1 phần tử, âm & trùng | Chèn `[-5, 0, -5, 10, 10]`, rút hết | `[10, 10, 0, -5, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
