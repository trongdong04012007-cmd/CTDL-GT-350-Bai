# Bài 321: Min Heap and Max Heap Implementation in C++ (Cài đặt Min Heap và Max Heap trong C++)

- **Tuần:** Tuần 11 — Heap
- **Thư mục:** `_321_min_heap_and_max_heap_implementation_in_cpp_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt hoàn chỉnh hai cấu trúc dữ liệu **Min Heap** (gốc chứa phần tử nhỏ nhất) và **Max Heap** (gốc chứa phần tử lớn nhất) bằng ngôn ngữ C++, hỗ trợ khởi tạo rỗng, xây dựng trực tiếp từ mảng `O(N)`, thêm phần tử (`push`), xem gốc (`top`), và lấy gốc (`pop`).
- **Đầu vào (Input):** Mảng số nguyên hoặc chuỗi thao tác thêm/lấy phần tử.
- **Đầu ra (Output):** Các phần tử được lấy ra theo thứ tự tăng dần đối với `MinHeap` và giảm dần đối với `MaxHeap`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` biểu diễn cây nhị phân đầy đủ với đánh số 0-based.
- **Ý tưởng giải thuật:** Thay vì nhân đôi mã nguồn cho `MinHeap` và `MaxHeap`, ta thiết kế lớp khuôn mẫu `BinaryHeap<Compare>` nhận bộ so sánh `Compare`:
  - `MinHeap = BinaryHeap<std::less<int>>`: phần tử nhỏ hơn có độ ưu tiên cao hơn (nằm gần gốc hơn).
  - `MaxHeap = BinaryHeap<std::greater<int>>`: phần tử lớn hơn có độ ưu tiên cao hơn (nằm gần gốc hơn).
  - Ngoài phép thêm tuần tự (`push`), hàm tạo `BinaryHeap(const std::vector<int>& arr)` dùng thuật toán **Floyd (Bottom-Up Heapify)** từ chỉ số `(N / 2) - 1` về `0` để dựng Heap trong thời gian tuyến tính `O(N)`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Dựng Heap từ mảng):** Sao chép mảng vào `data`, lặp `i` từ `(n / 2) - 1` xuống `0` và gọi `siftDown(i)`.
2. **Bước 2 (Push):** Thêm phần tử vào cuối `data`, gọi `siftUp(size - 1)` để đổi chỗ lên trên nếu `higherPriority(data[idx], data[parent])` đúng.
3. **Bước 3 (Pop):** Lưu `data[0]`, gán `data[0] = data.back()`, gọi `pop_back()`, rồi gọi `siftDown(0)` để đưa phần tử mới xuống đúng vị trí.
4. **Bước 4 (Kiểm chứng):** Hàm `isValid()` kiểm tra tính chất Heap tại mọi nút cha trong `O(N)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `top()`, `empty()`, `size()`: `O(1)`.
  - `push()`, `pop()`: `O(log N)`.
  - Xây dựng Heap từ mảng `N` phần tử (`BinaryHeap(arr)`): `O(N)`.
- **Độ phức tạp không gian:** `O(N)` để lưu mảng `data`; `O(1)` bộ nhớ phụ cho mỗi thao tác `siftUp` / `siftDown` (cài đặt lặp).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Push tuần tự trên tập dương | `[10, 4, 15, 20, 0, 8]` | MinHeap: `[0, 4, 8, 10, 15, 20]`; MaxHeap: `[20, 15, 10, 8, 4, 0]` |
| 2 | Biên: Heap rỗng và 1 phần tử | Push `[42]` rồi `pop()` | `top() == 42`, `pop() == 42`, `empty() == true` |
| 3 | Build O(N) với số âm & trùng lặp | `[-3, -10, 5, -3, 0, 5]` | MinHeap: `[-10, -3, -3, 0, 5, 5]`; MaxHeap: `[5, 5, 0, -3, -3, -10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
