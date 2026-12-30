# Bài 245: Quick Sort using Hoare’s Partitioning scheme (QuickSort sử dụng lược đồ phân hoạch Hoare)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_245_quick_sort_using_hoares_partitioning_scheme_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt thuật toán sắp xếp nhanh (QuickSort) bằng **lược đồ phân hoạch Hoare** (lược đồ gốc do C.A.R. Hoare đề xuất), có số lần hoán đổi (swap) trung bình ít hơn khoảng 3 lần so với lược đồ Lomuto.

**Yêu cầu:**
- **Input:** Mảng số nguyên `arr` gồm $N$ phần tử.
- **Output:** Mảng `arr` được sắp xếp theo thứ tự không giảm tại chỗ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Hai con trỏ đối đầu (`i` và `j`):** Khởi tạo `i = low - 1` (tiến từ trái sang) và `j = high + 1` (lùi từ phải về).
- **Chọn `pivot` ở giữa (`low + (high - low) / 2`):** Giúp tránh suy biến trên mảng đã sắp xếp sẵn, đồng thời đảm bảo giá trị trả về `j` luôn thỏa mãn `low <= j < high` nên hai nửa `[low .. j]` và `[j + 1 .. high]` luôn thu hẹp kích thước và không bao giờ lặp vô hạn.
- **Khác biệt với Lomuto:** Hoare không đặt `pivot` cố định tại chỉ số phân chia `p`, mà chỉ đảm bảo mọi phần tử trong `[low .. p]` đều $\le \text{pivot}$ và mọi phần tử trong `[p + 1 .. high]` đều $\ge \text{pivot}$. Vì vậy phải đệ quy trên `[low .. p]` và `[p + 1 .. high]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu `low >= high`, kết thúc nhánh đệ quy.
2. **Bước 2 (Khởi tạo phân hoạch):** Gán `pivot = arr[low + (high - low) / 2]`, `i = low - 1`, `j = high + 1`.
3. **Bước 3 (Dịch hai con trỏ):**
   - Tăng `i` liên tiếp cho đến khi `arr[i] >= pivot`.
   - Giảm `j` liên tiếp cho đến khi `arr[j] <= pivot`.
   - Nếu `i >= j`, trả về `j` làm điểm chia `p`.
   - Ngược lại, hoán đổi `arr[i]` và `arr[j]` rồi lặp lại Bước 3.
4. **Bước 4 (Đệ quy):** Gọi đệ quy `quickSortHoareRange(arr, low, p)` và `quickSortHoareRange(arr, p + 1, high)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình & tốt nhất: $O(N \log N)$.
  - Xấu nhất: $O(N^2)$ nếu `pivot` liên tục rơi vào phần tử cực tiểu hoặc cực đại.
- **Độ phức tạp không gian:** $O(\log N)$ trung bình (tối đa $O(N)$) cho ngăn xếp đệ quy; thao tác phân hoạch hoàn toàn tại chỗ $O(1)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp số âm, dương và trùng lặp | `[9, -3, 5, 2, 6, 8, -6, 1, 3, 5]` | `[-6, -3, 1, 2, 3, 5, 5, 6, 8, 9]` |
| 2 | Mảng tăng dần và mảng giảm dần | `[1, 2, 3, 4, 5]`, `[5, 4, 3, 2, 1]` | `[1, 2, 3, 4, 5]`, `[1, 2, 3, 4, 5]` |
| 3 | Mảng rỗng, 1 phần tử và toàn phần tử bằng nhau | `[]`, `[7]`, `[2, 2, 2, 2]` | `[]`, `[7]`, `[2, 2, 2, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
