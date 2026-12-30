# Bài 254: Count occurrences of a number in a sorted array with duplicates (Đếm số lần xuất hiện của một số trong mảng đã sắp xếp có trùng lặp)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_254_count_occurrences_of_a_number_in_a_sorted_array_with_du_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử đã được sắp xếp tăng dần (cho phép phần tử trùng lặp) và một giá trị `target`. Hãy đếm số lần xuất hiện của `target` trong mảng `arr`.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Số lần xuất hiện của `target` trong `arr` (`0` nếu không xuất hiện).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu trữ mảng đã sắp xếp.
- **Ý tưởng:** Vì mảng đã được sắp xếp, mọi phần tử có giá trị bằng `target` đều nằm liên tiếp nhau tạo thành một đoạn `[first, last]`.
  - Ta sử dụng tìm kiếm nhị phân biến thể để tìm chỉ số đầu tiên `first` của `target`.
  - Nếu `first == -1`, chứng tỏ `target` không có trong mảng $\rightarrow$ trả về `0` ngay mà không cần tìm tiếp.
  - Ngược lại, ta tìm chỉ số cuối cùng `last` của `target`. Khi đó số lần xuất hiện chính là `last - first + 1`.
  - Cách này đạt độ phức tạp $O(\log n)$, tối ưu hơn hẳn cách duyệt tuyến tính $O(n)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Gọi `first = findOccurrence(arr, target, true)` để tìm vị trí xuất hiện đầu tiên bằng tìm kiếm nhị phân.
2. **Bước 2:** Nếu `first == -1`, trả về `0`.
3. **Bước 3:** Gọi `last = findOccurrence(arr, target, false)` để tìm vị trí xuất hiện cuối cùng bằng tìm kiếm nhị phân.
4. **Bước 4:** Trả về số lượng phần tử bằng công thức `last - first + 1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$ — Thực hiện tối đa 2 lần tìm kiếm nhị phân.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng một số lượng biến cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Phần tử xuất hiện nhiều lần | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 5` | `3` |
| 2 | Phần tử xuất hiện 2 lần | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 6` | `2` |
| 3 | Phần tử xuất hiện 1 lần | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 8` | `1` |
| 4 | Phần tử không có trong mảng | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 7` | `0` |
| 5 | Toàn bộ mảng là số âm giống nhau | `arr = [-3, -3, -3, -3, -3], target = -3` | `5` |
| 6 | Mảng rỗng | `arr = [], target = 1` | `0` |
| 7 | Mảng 1 phần tử | `arr = [42], target = 42` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
