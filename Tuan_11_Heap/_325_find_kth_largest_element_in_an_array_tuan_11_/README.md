# Bài 325: Find K’th largest element in an array (Tìm phần tử lớn thứ K trong mảng)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_325_find_kth_largest_element_in_an_array_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `N` phần tử và một số nguyên `K` (`1 <= K <= N`). Hãy tìm **phần tử lớn thứ K** trong mảng (tính theo thứ tự sắp xếp giảm dần, có xét phần tử trùng lặp).
- **Đầu vào (Input):** Mảng `nums` và số nguyên `K`.
- **Đầu ra (Output):** Giá trị của phần tử lớn thứ `K`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** **Min-Heap** kích thước cố định tối đa `K`, sử dụng `std::priority_queue<int, std::vector<int>, std::greater<int>>`.
- **Ý tưởng giải thuật:**
  - Nếu sắp xếp toàn bộ mảng rồi lấy `nums[N - K]` sẽ mất `O(N log N)`.
  - Với Min-Heap có kích thước tối đa `K`: ta duy trì tập hợp `K` phần tử lớn nhất đã gặp tính đến thời điểm hiện tại.
  - Đỉnh của Min-Heap luôn là phần tử nhỏ nhất trong top `K` phần tử lớn nhất đó — tức là khi duyệt hết mảng, đỉnh của Min-Heap chính là **phần tử lớn thứ K** của toàn mảng.
  - Cách này đặc biệt tối ưu khi `K << N` và không làm thay đổi mảng đầu vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện hợp lệ `1 <= K <= N`. Khởi tạo một `minHeap` rỗng.
2. **Bước 2:** Duyệt từng phần tử `x` trong `nums`:
   - Đẩy `x` vào `minHeap`.
   - Nếu `minHeap.size() > K`, loại bỏ phần tử nhỏ nhất ở đỉnh (`minHeap.pop()`).
3. **Bước 3:** Sau khi duyệt xong toàn bộ mảng, trả về `minHeap.top()`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(N log K)` — với mỗi trong `N` phần tử, thao tác `push` và `pop` trên Min-Heap kích thước tối đa `K` tốn `O(log K)`.
- **Độ phức tạp không gian:** `O(K)` — tại mọi thời điểm, `minHeap` chỉ lưu nhiều nhất `K + 1` phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `nums = [7, 4, 6, 3, 9, 1]`, `K = 2` | `7` |
| 2a | Biên `K = 1` (lớn nhất) | `nums = [3, 2, 1, 5, 6, 4]`, `K = 1` | `6` |
| 2b | Biên `K = N` (nhỏ nhất) | `nums = [3, 2, 1, 5, 6, 4]`, `K = 6` | `1` |
| 2c | Mảng 1 phần tử | `nums = [42]`, `K = 1` | `42` |
| 3a | Có phần tử trùng lặp | `nums = [3, 2, 3, 1, 2, 4, 5, 5, 6]`, `K = 4` | `4` |
| 3b | Toàn số âm | `nums = [-10, -3, -7, -1, -5]`, `K = 3` | `-5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
