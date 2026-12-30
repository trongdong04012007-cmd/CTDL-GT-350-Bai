# Bài 237: Segregate positive and negative integers in linear time (Phân tách số âm và số dương trong thời gian tuyến tính)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_237_segregate_positive_and_negative_integers_in_linear_time_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chứa cả số âm và số dương (hoặc số `0`). Hãy sắp xếp lại các phần tử trong mảng sao cho toàn bộ các số âm nằm ở phía trước và toàn bộ các số không âm (`>= 0`) nằm ở phía sau, sử dụng thời gian tuyến tính $O(n)$ và bộ nhớ phụ hằng số $O(1)$.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` sau khi phân tách (tất cả số âm đứng trước, tất cả số không âm đứng sau).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` thao tác tại chỗ (in-place).
- **Ý tưởng:**
  - Áp dụng trực tiếp kỹ thuật phân hoạch **Lomuto Partition** của thuật toán Quicksort với giá trị chốt (pivot) là `0`.
  - Duy trì con trỏ `pIndex` đánh dấu ranh giới bên phải của vùng chứa các số âm.
  - Khi gặp phần tử `arr[i] < 0`, ta hoán đổi `arr[i]` với `arr[pIndex]` và tăng `pIndex` lên `1`. Nhờ vậy, chỉ với một lần duyệt tuyến tính, mọi số âm đều được đưa về nửa đầu `[0 .. pIndex - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo biến `pIndex = 0`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Nếu `arr[i] < 0`:
     - Nếu `i != pIndex`, hoán đổi `arr[i]` và `arr[pIndex]`.
     - Tăng `pIndex` lên `1`.
3. **Bước 3:** Kết thúc vòng lặp, mảng `arr` đã được phân tách xong với đoạn `[0 .. pIndex - 1]` gồm toàn bộ số âm.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì chỉ duyệt mảng đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ vì thực hiện hoán đổi trực tiếp tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp số âm và dương | `[9, -3, 5, -2, -8, -6, 1, 3]` | `[-3, -2, -8, -6, 5, 9, 1, 3]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng toàn số dương | `[1, 2, 3]` | `[1, 2, 3]` |
| 4 | Mảng có số 0 và số âm | `[0, -1, 4, -2, 0]` | `[-1, -2, 4, 0, 0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
