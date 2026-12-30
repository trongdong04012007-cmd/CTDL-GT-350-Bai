# Bài 232: Insertion sort | Iterative & Recursive (Sắp xếp chèn — Lặp & Đệ quy)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_232_insertion_sort_iterative_recursive_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Yêu cầu sắp xếp mảng theo thứ tự tăng dần bằng thuật toán **Insertion Sort (Sắp xếp chèn)** theo cả hai cách tiếp cận:
- **Iterative (Lặp):** Dùng vòng lặp.
- **Recursive (Đệ quy):** Dùng đệ quy.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` đã được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` thao tác trực tiếp tại chỗ (in-place).
- **Ý tưởng:**
  - Chia mảng thành 2 phần: phần bên trái đã được sắp xếp và phần bên phải chưa được sắp xếp.
  - Ở mỗi bước, lấy phần tử đầu tiên của phần chưa sắp xếp (`key`), dịch chuyển các phần tử lớn hơn `key` ở phần bên trái sang phải 1 vị trí để tạo chỗ trống, rồi chèn `key` vào đúng vị trí.
  - Với phiên bản **đệ quy**, giả sử `n - 1` phần tử đầu đã được sắp xếp nhờ lời gọi đệ quy, sau đó chèn phần tử thứ `n - 1` vào đúng vị trí của nó.

## 3. Các bước thực hiện giải thuật
### Cách 1: Phiên bản Lặp (Iterative)
1. **Bước 1:** Nếu `n <= 1`, mảng đã được sắp xếp.
2. **Bước 2:** Duyệt `i` từ `1` đến `n - 1`, gán `key = arr[i]` và `j = i - 1`.
3. **Bước 3:** Trong khi `j >= 0` và `arr[j] > key`, gán `arr[j + 1] = arr[j]` và giảm `j`.
4. **Bước 4:** Đặt `arr[j + 1] = key`. Lặp lại đến hết mảng.

### Cách 2: Phiên bản Đệ quy (Recursive)
1. **Bước 1:** Điều kiện dừng: nếu `n <= 1`, kết thúc hàm.
2. **Bước 2:** Gọi đệ quy sắp xếp `n - 1` phần tử đầu tiên: `insertionSortRecursive(arr, n - 1)`.
3. **Bước 3:** Lưu `key = arr[n - 1]`, dịch chuyển các phần tử `arr[j] > key` (`j` từ `n - 2` về `0`) sang phải 1 vị trí và chèn `key` vào `arr[j + 1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trường hợp tốt nhất (mảng đã sắp xếp): $O(n)$.
  - Trường hợp trung bình & xấu nhất (mảng đảo ngược): $O(n^2)$.
- **Độ phức tạp không gian:**
  - Phiên bản Lặp: $O(1)$ (sắp xếp tại chỗ).
  - Phiên bản Đệ quy: $O(n)$ cho ngăn xếp lời gọi đệ quy (call stack).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số âm | `[3, 8, 5, 4, 1, 9, -2]` | `[-2, 1, 3, 4, 5, 8, 9]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng có 1 phần tử | `[42]` | `[42]` |
| 4 | Mảng giảm dần có phần tử trùng lặp | `[5, 5, 4, 3, 2, 1, 1]` | `[1, 1, 2, 3, 4, 5, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
