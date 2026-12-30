# Bài 183: Stack Implementation (Cài đặt cấu trúc dữ liệu Ngăn xếp bằng Mảng)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Stack)
- **Thư mục:** `_183_stack_implementation_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Ngăn xếp (Stack)** sử dụng mảng cấp phát động với sức chứa xác định (`capacity`), tuân theo nguyên tắc **LIFO (Last-In, First-Out)**. Lớp `ArrayStack` hỗ trợ các thao tác:
- `push(x)`: Thêm phần tử `x` vào đỉnh ngăn xếp (ném `std::overflow_error` nếu đầy).
- `pop()`: Lấy và xóa phần tử ở đỉnh ngăn xếp (ném `std::underflow_error` nếu rỗng).
- `peek()`: Đọc phần tử ở đỉnh ngăn xếp (ném `std::underflow_error` nếu rỗng).
- `isEmpty()`, `isFull()`, `size()`, `capacity()`: Kiểm tra trạng thái và kích thước.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng một mảng động `int* arr_` kích thước `capacity_` và chỉ số `int topIndex_` lưu vị trí phần tử trên đỉnh ngăn xếp.
- Quy ước `topIndex_ = -1` khi ngăn xếp rỗng, và `topIndex_ == capacity_ - 1` khi ngăn xếp đầy.
- Khi `push(x)`, tăng `topIndex_` rồi ghi `arr_[topIndex_] = x`. Khi `pop()`, đọc `arr_[topIndex_]` rồi giảm `topIndex_`. Vì chỉ thao tác trên chỉ số cuối mảng nên tốc độ rất nhanh và tối ưu bộ nhớ liên tiếp (cache-friendly).

## 3. Các bước thực hiện giải thuật
1. **Khởi tạo (`ArrayStack(capacity)`):** Kiểm tra `capacity > 0`, cấp phát `arr_ = new int[capacity]` và gán `topIndex_ = -1`.
2. **Kiểm tra trạng thái:**
   - `isEmpty()`: trả về `topIndex_ == -1`.
   - `isFull()`: trả về `topIndex_ == capacity_ - 1`.
   - `size()`: trả về `topIndex_ + 1`.
3. **`push(x)`:** Nếu `isFull()` thì ném `std::overflow_error`; ngược lại gán `arr_[++topIndex_] = x`.
4. **`peek()`:** Nếu `isEmpty()` thì ném `std::underflow_error`; ngược lại trả về `arr_[topIndex_]`.
5. **`pop()`:** Nếu `isEmpty()` thì ném `std::underflow_error`; ngược lại trả về `arr_[topIndex_--]`.
6. **Quản lý tài nguyên:** Cài đặt Destructor (`delete[] arr_`), Copy Constructor và Copy Assignment Operator để tránh rò rỉ hoặc lỗi giải phóng bộ nhớ trùng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(1)$ cho tất cả các thao tác `push`, `pop`, `peek`, `isEmpty`, `isFull`, `size`.
- **Độ phức tạp không gian:** $O(C)$ với $C = \text{capacity}$ là kích thước mảng được cấp phát trước cho ngăn xếp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Thao tác cơ bản trên ngăn xếp sức chứa 5 | `push(1, 2, 3)`, `pop()`, `push(4)`, `pop` hết | `firstPop = 3`, các phần tử còn lại: `[4, 2, 1]` |
| 2 | Trường hợp biên: Underflow & Overflow (`capacity = 1`) | Rỗng gọi `pop`/`peek`; `push(77)` rồi `push(88)` | Bắt đủ `underflow_error`, `overflow_error`, `top = 77` |
| 3 | Lấp đầy -> làm rỗng -> tái sử dụng với số âm & trùng lặp | Đẩy `[-10, 0, -10]`, xóa hết, đẩy lại `[5, 5]` | `size = 2`, `top = 5`, `isFull = 0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
