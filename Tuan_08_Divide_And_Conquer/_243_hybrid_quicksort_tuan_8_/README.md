# Bài 243: Hybrid QuickSort (Sắp xếp nhanh lai ghép với Insertion Sort)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_243_hybrid_quicksort_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Thuật toán QuickSort truyền thống có chi phí gọi hàm đệ quy đáng kể trên các mảng con kích thước nhỏ. **Hybrid QuickSort** tối ưu hiệu năng thực tế bằng cách kết hợp **QuickSort** cho các phân đoạn lớn và chuyển sang **Insertion Sort** khi kích thước mảng con nhỏ hơn một ngưỡng nhất định (ở đây chọn `THRESHOLD = 10`).

**Yêu cầu:**
- **Input:** Mảng số nguyên `arr` có $N$ phần tử.
- **Output:** Mảng `arr` được sắp xếp tại chỗ theo thứ tự không giảm.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Kết hợp Chia để trị & Insertion Sort:** Insertion Sort có hằng số ẩn rất nhỏ và chạy gần như $O(k)$ trên các mảng nhỏ hoặc gần có thứ tự, nhanh hơn hẳn việc phân hoạch và gọi đệ quy QuickSort.
- **Chọn phần tử chốt (Pivot) ở giữa:** Đưa `arr[mid]` về cuối trước khi phân hoạch Lomuto giúp tránh suy biến $O(N^2)$ trên mảng đã sắp xếp sẵn hoặc sắp xếp ngược.
- **Khử đệ quy đuôi (Tail Recursion Elimination):** Luôn gọi đệ quy cho mảng con có kích thước **nhỏ hơn**, còn mảng con lớn hơn xử lý bằng vòng lặp `while (low < high)` để đảm bảo độ sâu ngăn xếp không bao giờ vượt quá $O(\log N)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên):** Nếu mảng có tối đa 1 phần tử, dừng ngay.
2. **Bước 2 (Kiểm tra ngưỡng):** Trong vòng lặp `while (low < high)`:
   - Nếu kích thước đoạn `high - low + 1 < 10`, gọi `insertionSort(arr, low, high)` và thoát vòng lặp (`break`).
3. **Bước 3 (Phân hoạch):** Chọn phần tử giữa `mid` đưa về `high` làm pivot, phân hoạch đoạn `[low .. high]` thành 2 phần quanh vị trí `pivot`.
4. **Bước 4 (Đệ quy có chọn lọc):**
   - Nếu đoạn trái `[low .. pivot - 1]` ngắn hơn đoạn phải `[pivot + 1 .. high]`, gọi đệ quy đoạn trái rồi cập nhật `low = pivot + 1`.
   - Ngược lại, gọi đệ quy đoạn phải rồi cập nhật `high = pivot - 1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình: $O(N \log N)$ (nhanh hơn QuickSort thuần về thời gian thực thi nhờ giảm số lần gọi đệ quy).
  - Trường hợp xấu nhất: $O(N^2)$ nếu liên tục chọn phải pivot lệch cực đại (đã được giảm thiểu nhờ chọn phần tử giữa).
- **Độ phức tạp không gian:** $O(\log N)$ cho ngăn xếp đệ quy nhờ khử đệ quy đuôi trên nửa lớn hơn (với Insertion Sort chạy tại chỗ $O(1)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng 20 phần tử ($\ge 10$) gồm số âm, dương và trùng lặp | `[15, -3, 9, 0, 15, 7, 2, -8, 4, 11, 6, 1, 19, -1, 3, 8, 5, 12, 10, -5]` | `[-8, -5, -3, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 15, 15, 19]` |
| 2 | Mảng nhỏ hơn ngưỡng ($< 10$) chạy hoàn toàn bằng Insertion Sort | `[5, 2, 4, 1, 3]` | `[1, 2, 3, 4, 5]` |
| 3 | Mảng rỗng, 1 phần tử và mảng giảm dần | `[]`, `[42]`, `[10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0]` | `[]`, `[42]`, `[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
