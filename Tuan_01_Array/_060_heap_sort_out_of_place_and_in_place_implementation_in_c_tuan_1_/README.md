# Bài 060: Heap Sort (Out-of-place and In-place implementation in C++ and C) (Sắp xếp vun đống Out-of-place và In-place)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_060_heap_sort_out_of_place_and_in_place_implementation_in_c_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp. Hãy cài đặt thuật toán **Heap Sort (Sắp xếp vun đống)** để sắp xếp mảng theo thứ tự tăng dần theo cả hai cách tiếp cận:
1. **Out-of-place Heap Sort:** Sử dụng một cấu trúc dữ liệu Heap phụ trợ bên ngoài (Min-Heap).
2. **In-place Heap Sort:** Biến đổi trực tiếp mảng đầu vào thành Max-Heap và trích xuất phần tử lớn nhất về cuối mảng mà không cần mảng phụ.

> *Ghi chú:* Chương trình cài đặt đầy đủ cả hai phiên bản bằng C++11 chuẩn (tương đương với phiên bản C/C++ trong tiêu đề gốc).

- **Input:** Mảng số nguyên `arr`.
- **Output:** Mảng đã được sắp xếp theo thứ tự không giảm.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Out-of-place (Min-Heap):** Xây dựng cây nhị phân hoàn chỉnh dạng Min-Heap trong lớp `MinHeap` (nút cha luôn nhỏ hơn hoặc bằng hai nút con). Sau đó liên tục lấy phần tử nhỏ nhất ở gốc (`popMin()`) đưa vào mảng kết quả.
- **In-place (Max-Heap):** Coi chính mảng đầu vào là một cây nhị phân hoàn chỉnh. Xây dựng Max-Heap từ dưới lên (nút cha luôn lớn hơn hoặc bằng hai nút con). Phần tử lớn nhất nằm ở chỉ số `0`, ta hoán đổi nó với phần tử cuối của vùng heap hiện tại rồi giảm kích thước heap đi `1` và vun đống lại (`maxHeapifyDown`).

## 3. Các bước thực hiện giải thuật
### Phiên bản Out-of-place (`heapSortOutOfPlace`)
1. **Bước 1:** Khởi tạo `MinHeap` từ toàn bộ mảng đầu vào bằng cách gọi `heapifyDown` từ chỉ số `n / 2 - 1` về `0`.
2. **Bước 2:** Khởi tạo mảng `result` rỗng.
3. **Bước 3:** Lặp cho đến khi `MinHeap` rỗng: lấy phần tử gốc (nhỏ nhất) thông qua `popMin()` (đưa phần tử cuối lên gốc rồi `heapifyDown(0)`) và thêm vào `result`.
4. **Bước 4:** Trả về `result`.

### Phiên bản In-place (`heapSortInPlace`)
1. **Bước 1:** Nếu `n <= 1`, kết thúc ngay.
2. **Bước 2:** Vun đống thành Max-Heap: chạy `i` từ `n / 2 - 1` về `0`, gọi `maxHeapifyDown(arr, n, i)`.
3. **Bước 3:** Chạy `i` từ `n - 1` về `1`:
   - Hoán đổi `arr[0]` (lớn nhất trong heap) với `arr[i]`.
   - Gọi `maxHeapifyDown(arr, i, 0)` trên vùng heap có kích thước mới là `i`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Cả hai phiên bản: $O(n \log n)$ trong mọi trường hợp (tốt nhất, trung bình, xấu nhất), trong đó pha xây dựng heap tốn $O(n)$ và $n - 1$ lần vun đống tốn $O(n \log n)$.
- **Độ phức tạp không gian:**
  - **Out-of-place:** $O(n)$ do dùng thêm mảng `data_` trong `MinHeap` và mảng `result`.
  - **In-place:** $O(1)$ do `maxHeapifyDown` được cài đặt dạng vòng lặp (iterative) trực tiếp trên mảng gốc.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có số âm | `[6, 4, 7, 1, 9, -2]` | `[-2, 1, 4, 6, 7, 9]` |
| 2 | Mảng giảm dần và có phần tử trùng lặp | `[9, 5, 5, 3, 1, 1, -4, -4]` | `[-4, -4, 1, 1, 3, 5, 5, 9]` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, đã sắp xếp) | `[]`, `[42]`, `[1, 2, 3, 4, 5]` | `[]`, `[42]`, `[1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
