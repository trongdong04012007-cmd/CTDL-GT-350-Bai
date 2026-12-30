# Bài 219: Move all zeros present in the array to the end (Đưa toàn bộ số 0 về cuối mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_219_move_all_zeros_present_in_the_array_to_the_end_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy di chuyển toàn bộ các phần tử có giá trị bằng `0` về cuối mảng ngay tại chỗ (in-place), đồng thời vẫn giữ nguyên thứ tự tương đối của tất cả các phần tử khác `0`.

**Đầu vào (Input):** Mảng số nguyên `nums`.  
**Đầu ra (Output):** Mảng `nums` đã được biến đổi tại chỗ với toàn bộ số `0` nằm ở cuối.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng kỹ thuật **phân hoạch hai con trỏ (Two-Pointer Partitioning)** giống bước phân hoạch trong Quicksort, thao tác trực tiếp trên `std::vector<int>`:
- Con trỏ `writePos` đánh dấu vị trí kế tiếp sẽ chứa phần tử khác `0` (bất biến: mọi phần tử trước `writePos` đều khác `0`, mọi phần tử từ `writePos` đến `i - 1` đều bằng `0`).
- Khi con trỏ duyệt `i` gặp phần tử khác `0`, ta hoán đổi `nums[i]` với `nums[writePos]` rồi tăng `writePos`. Cách này vừa giữ đúng thứ tự tương đối của các phần tử khác `0`, vừa đẩy toàn bộ số `0` ra sau chỉ trong một lượt duyệt.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `writePos = 0`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `nums.size() - 1`:
   - Nếu `nums[i] != 0`:
     - Nếu `i != writePos`, hoán đổi `nums[i]` và `nums[writePos]`.
     - Tăng `writePos` lên 1.
3. **Bước 3:** Khi vòng lặp kết thúc, toàn bộ phần tử khác `0` nằm từ `0` đến `writePos - 1` theo đúng thứ tự ban đầu, và toàn bộ số `0` nằm từ `writePos` đến cuối mảng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của mảng (chỉ duyệt đúng một lần).
- **Độ phức tạp không gian:** $O(1)$ vì hoán đổi tại chỗ, không dùng mảng phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có số 0 xen kẽ | `[6, 0, 8, 2, 3, 0, 4, 0, 1]` | `[6, 8, 2, 3, 4, 1, 0, 0, 0]` |
| 2 | Mảng toàn số 0 | `[0, 0, 0, 0]` | `[0, 0, 0, 0]` |
| 3 | Mảng rỗng | `[]` | `[]` |
| 4 | Mảng không có số 0, có số âm | `[-3, 5, -1, 9]` | `[-3, 5, -1, 9]` |
| 5 | Các số 0 tập trung ở đầu mảng | `[0, 0, -2, 7, 0, 4]` | `[-2, 7, 4, 0, 0, 0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
