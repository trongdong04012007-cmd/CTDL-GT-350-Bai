# Bài 332: Heap Sort (Sắp xếp vun đống)

- **Tuần:** Tuần 11 — Heap (Heap, Sorting)
- **Thư mục:** `_332_heap_sort_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp gồm $N$ phần tử. Yêu cầu cài đặt thuật toán **Heap Sort** để sắp xếp mảng tại chỗ (*in-place*) theo thứ tự tăng dần.

- **Input:** Mảng số nguyên `arr` có $N$ phần tử.
- **Output:** Mảng `arr` sau khi được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Heap Sort biểu diễn mảng dưới dạng một cây nhị phân hoàn chỉnh (Max-Heap), trong đó mỗi nút cha tại chỉ số $i$ luôn lớn hơn hoặc bằng hai nút con tại $2i + 1$ và $2i + 2$:
- Đầu tiên, biến đổi mảng ban đầu thành một Max-Heap hợp lệ để phần tử lớn nhất nằm tại gốc `arr[0]`.
- Sau đó, lặp lại việc hoán đổi `arr[0]` với phần tử cuối của vùng Heap hiện tại, thu hẹp kích thước Heap đi 1, và gọi thao tác vun đống `siftDown` từ gốc để khôi phục tính chất Max-Heap.
- Sử dụng `siftDown` dạng vòng lặp thay cho đệ quy giúp thuật toán đạt bộ nhớ phụ $O(1)$ tuyệt đối.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng $N \le 1$, kết thúc ngay.
2. **Bước 2 (Xây dựng Max-Heap):** Duyệt ngược các nút không phải lá từ $i = \lfloor N/2 \rfloor - 1$ về $0$, thực hiện `siftDown(arr, N, i)` để đẩy các giá trị lớn hơn lên trên.
3. **Bước 3 (Trích xuất phần tử lớn nhất):** Duyệt `end` từ $N - 1$ về $1$:
   - Hoán đổi `arr[0]` và `arr[end]` (đưa giá trị lớn nhất của Heap hiện tại về đúng vị trí cuối).
   - Gọi `siftDown(arr, end, 0)` trên vùng Heap kích thước `end` để khôi phục Max-Heap.
4. **Bước 4:** Toàn bộ mảng `arr` đã được sắp xếp tăng dần tại chỗ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N)$ trong mọi trường hợp (tốt nhất, trung bình và xấu nhất). Giai đoạn xây dựng Max-Heap tốn $O(N)$, và $N - 1$ lần `siftDown` ở giai đoạn rút đỉnh tốn tổng cộng $O(N \log N)$.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ do sắp xếp tại chỗ và hàm `siftDown` được cài đặt bằng vòng lặp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số âm | `[6, 4, 7, 1, 9, -2]` | `[-2, 1, 4, 6, 7, 9]` |
| 2 | Mảng có nhiều phần tử trùng lặp và số âm | `[5, 2, 5, 1, 2, 9, 0, -4, -4]` | `[-4, -4, 0, 1, 2, 2, 5, 5, 9]` |
| 3 | Mảng đã sắp xếp sẵn (và kiểm tra 1 phần tử, rỗng) | `[1, 2, 3, 4, 5]` | `[1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
