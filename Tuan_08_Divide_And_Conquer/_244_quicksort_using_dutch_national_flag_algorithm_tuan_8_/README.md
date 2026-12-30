# Bài 244: Quicksort using Dutch National Flag Algorithm (QuickSort 3 đường bằng thuật toán Quốc kỳ Hà Lan)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_244_quicksort_using_dutch_national_flag_algorithm_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
QuickSort 2 đường (Lomuto hoặc Hoare) bị suy giảm hiệu năng xuống $O(N^2)$ khi mảng đầu vào có rất nhiều phần tử trùng lặp. Giải pháp là áp dụng thuật toán **Dutch National Flag (3-way partitioning)** để chia mảng thành 3 vùng: nhỏ hơn pivot, bằng pivot, và lớn hơn pivot.

**Yêu cầu:**
- **Input:** Mảng số nguyên `arr` có $N$ phần tử (có thể chứa nhiều giá trị trùng nhau).
- **Output:** Mảng `arr` được sắp xếp tăng dần (không giảm) tại chỗ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phân hoạch 3 đường (3-way Partitioning):** Sử dụng 3 con trỏ chỉ số `lt`, `i`, `gt` trên đoạn `[low .. high]` với bất biến (invariant):
  - `arr[low .. lt - 1] < pivot`
  - `arr[lt .. i - 1] == pivot`
  - `arr[i .. gt]` là vùng chưa xét
  - `arr[gt + 1 .. high] > pivot`
- Sau khi phân hoạch xong, toàn bộ các phần tử bằng `pivot` nằm trọn trong `[lt .. gt]` và đã ở đúng vị trí cuối cùng, không cần tham gia vào lời gọi đệ quy tiếp theo. Nếu toàn bộ mảng giống nhau, thuật toán kết thúc chỉ sau đúng **1 lần duyệt $O(N)$**.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu `low >= high`, kết thúc nhánh đệ quy.
2. **Bước 2 (Chọn pivot):** Đổi chỗ phần tử giữa `mid` về `low` và gán `pivot = arr[low]`. Khởi tạo `lt = low`, `i = low + 1`, `gt = high`.
3. **Bước 3 (Duyệt và phân vùng):** Trong khi `i <= gt`:
   - Nếu `arr[i] < pivot`: hoán đổi `arr[lt]` với `arr[i]`, tăng cả `lt` và `i`.
   - Nếu `arr[i] > pivot`: hoán đổi `arr[i]` với `arr[gt]`, giảm `gt` (giữ nguyên `i` để kiểm tra phần tử vừa chuyển về).
   - Nếu `arr[i] == pivot`: tăng `i`.
4. **Bước 4 (Đệ quy 2 đầu):** Gọi đệ quy cho `[low .. lt - 1]` và `[gt + 1 .. high]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Trung bình: $O(N \log N)$.
  - Trường hợp nhiều phần tử trùng (hoặc tất cả bằng nhau): tiệm cận $O(N)$ (tốt hơn hẳn QuickSort 2 đường).
  - Trường hợp xấu nhất (tất cả phần tử phân biệt và chọn pivot cực đoan): $O(N^2)$.
- **Độ phức tạp không gian:** $O(\log N)$ trung bình (tối đa $O(N)$) cho ngăn xếp đệ quy; thao tác phân hoạch diễn ra tại chỗ $O(1)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng chứa nhiều phần tử trùng lặp | `[4, 9, 4, 4, 1, 9, 4, 4, 9, 4, 4, 1, 4]` | `[1, 1, 4, 4, 4, 4, 4, 4, 4, 4, 9, 9, 9]` |
| 2 | Mảng hỗn hợp số âm, số 0 và số dương | `[-5, 10, 0, -5, 3, 2, 10, -1, 0]` | `[-5, -5, -1, 0, 0, 2, 3, 10, 10]` |
| 3 | Mảng rỗng, 1 phần tử và toàn giá trị giống nhau | `[]`, `[99]`, `[5, 5, 5, 5, 5]` | `[]`, `[99]`, `[5, 5, 5, 5, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
