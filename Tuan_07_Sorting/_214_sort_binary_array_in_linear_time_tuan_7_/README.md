# Bài 214: Sort binary array in linear time (Sắp xếp mảng nhị phân trong thời gian tuyến tính)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_214_sort_binary_array_in_linear_time_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` chỉ chứa các phần tử có giá trị `0` và `1`. Hãy sắp xếp mảng tăng dần (tất cả số `0` đứng trước, tất cả số `1` đứng sau) tại chỗ (in-place) với thời gian tuyến tính $O(n)$ và không gian phụ hằng số $O(1)$.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Áp dụng kỹ thuật **phân hoạch (Partitioning)** tương tự QuickSort với giá trị chốt `pivot = 1` trong đúng **1 lần duyệt**:
  - Duy trì con trỏ `j` đánh dấu vị trí tiếp theo dành cho số `0` (mọi phần tử trước `j` đều là `0`).
  - Khi con trỏ `i` gặp một số `0` (`nums[i] < 1`), ta hoán đổi `nums[i]` với `nums[j]` và tăng `j`.
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::vector<int>` với hai biến chỉ số nguyên `i` và `j`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo biến `j = 0`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `nums.size() - 1`:
   - Nếu `nums[i] < 1` (tức `nums[i] == 0`), thực hiện hoán đổi `std::swap(nums[i], nums[j])` và tăng `j` thêm `1`.
3. **Bước 3:** Kết thúc vòng lặp, toàn bộ số `0` đã nằm ở đoạn `[0, j - 1]` và toàn bộ số `1` nằm ở đoạn `[j, n - 1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — chỉ duyệt mảng đúng 1 lần duy nhất.
- **Độ phức tạp không gian:** $O(1)$ — sắp xếp tại chỗ, chỉ dùng thêm vài biến chỉ số.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng nhị phân xen kẽ | `[1, 0, 1, 0, 1, 0, 0, 1]` | `[0, 0, 0, 0, 1, 1, 1, 1]` |
| 2 | Mảng giảm dần (`1` trước `0` sau) | `[1, 1, 1, 0, 0]` | `[0, 0, 1, 1, 1]` |
| 3 | Trường hợp biên: rỗng, 1 phần tử, toàn `0` | `[]`, `[1]`, `[0, 0, 0]` | `[]`, `[1]`, `[0, 0, 0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
