# Bài 253: Find first or last occurrence of a given number in a sorted array (Tìm vị trí xuất hiện đầu tiên hoặc cuối cùng của một số trong mảng đã sắp xếp)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_253_find_first_or_last_occurrence_of_a_given_number_in_a_so_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` đã được sắp xếp tăng dần (có thể chứa các phần tử trùng lặp) và một giá trị `target`. Hãy tìm chỉ số xuất hiện **đầu tiên (first occurrence)** và chỉ số xuất hiện **cuối cùng (last occurrence)** của `target` trong mảng. Nếu không tìm thấy, cả hai trả về `-1`.

- **Đầu vào (Input):** Mảng đã sắp xếp `arr` và số nguyên `target`.
- **Đầu ra (Output):** Hai chỉ số `first` và `last` (hoặc `-1, -1` nếu không tồn tại).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu mảng đã sắp xếp.
- **Ý tưởng:** Biến thể của Tìm kiếm nhị phân (Binary Search). Trong tìm kiếm nhị phân chuẩn, ta dừng ngay khi gặp `arr[mid] == target`. Để tìm vị trí đầu tiên hoặc cuối cùng, khi gặp `arr[mid] == target`:
  - Ta lưu tạm `result = mid`.
  - Nếu đang tìm vị trí **đầu tiên**, ta không dừng lại mà tiếp tục thu hẹp sang nửa trái (`high = mid - 1`) để kiểm tra xem còn phần tử `target` nào đứng trước không.
  - Nếu đang tìm vị trí **cuối cùng**, ta tiếp tục thu hẹp sang nửa phải (`low = mid + 1`) để tìm phần tử `target` ở xa hơn về bên phải.
  - Hai trường hợp được gộp chung vào một hàm `findOccurrence(arr, target, findFirst)` để tránh lặp mã nguồn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `low = 0`, `high = n - 1` và `result = -1`.
2. **Bước 2:** Lặp trong khi `low <= high`:
   - Tính `mid = low + (high - low) / 2`.
   - Nếu `arr[mid] == target`: ghi nhận `result = mid`. Nếu `findFirst == true` thì gán `high = mid - 1`; ngược lại gán `low = mid + 1`.
   - Nếu `arr[mid] < target`, gán `low = mid + 1`.
   - Nếu `arr[mid] > target`, gán `high = mid - 1`.
3. **Bước 3:** Trả về `result`. Gọi `findOccurrence(..., true)` để lấy vị trí đầu và `findOccurrence(..., false)` để lấy vị trí cuối.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$ cho mỗi lần tìm (tổng 2 lần vẫn là $O(\log n)$).
- **Độ phức tạp không gian:** $O(1)$ do chỉ dùng các biến chỉ số cục bộ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Phần tử trùng lặp ở giữa | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 5` | `first = 1, last = 3` |
| 2 | Phần tử trùng lặp ở cuối mảng | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 9` | `first = 7, last = 9` |
| 3 | Phần tử xuất hiện duy nhất 1 lần | `arr = [2, 5, 5, 5, 6, 6, 8, 9, 9, 9], target = 8` | `first = 6, last = 6` |
| 4 | Không tìm thấy trong mảng có số âm | `arr = [-5, -5, -2, 0, 3, 3], target = 1` | `first = -1, last = -1` |
| 5 | Tất cả phần tử đều bằng `target` | `arr = [4, 4, 4, 4], target = 4` | `first = 0, last = 3` |
| 6 | Mảng rỗng | `arr = [], target = 5` | `first = -1, last = -1` |
| 7 | Mảng 1 phần tử | `arr = [10], target = 10` | `first = 0, last = 0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
