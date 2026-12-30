# Bài 263: Find Floor and Ceil of a number in a sorted array (Recursive solution) (Tìm Floor và Ceil của một số trong mảng đã sắp xếp bằng đệ quy)

- **Tuần:** Tuần 8 — Divide & Conquer (Array, Divide & Conquer)
- **Thư mục:** `_263_find_floor_and_ceil_of_a_number_in_a_sorted_array_recur_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` đã được sắp xếp theo thứ tự tăng dần và một số nguyên `x`. Hãy tìm bằng phương pháp đệ quy:
- **Floor** của `x`: phần tử lớn nhất trong mảng nhỏ hơn hoặc bằng `x` (nếu không tồn tại thì trả về `None`).
- **Ceil** của `x`: phần tử nhỏ nhất trong mảng lớn hơn hoặc bằng `x` (nếu không tồn tại thì trả về `None`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Vì mảng `arr` đã sắp xếp tăng dần, ta áp dụng kỹ thuật **Chia để trị (Binary Search đệ quy)** trên đoạn chỉ số `[low, high]`.
- Sử dụng cấu trúc `FloorCeilResult` gồm các cờ `hasFloor`, `hasCeil` và giá trị `floorVal`, `ceilVal` để biểu diễn chính xác trường hợp không tìm thấy kể cả khi mảng chứa số âm như `-1`.
- Tại mỗi bước chia đôi tại `mid`, nếu `arr[mid] < x` thì `arr[mid]` là ứng viên tốt hơn cho Floor (vì ta đang dịch sang phải nơi các phần tử lớn hơn) và thu hẹp vùng tìm kiếm sang `[mid + 1, high]`. Tương tự, nếu `arr[mid] > x` thì `arr[mid]` là ứng viên tốt hơn cho Ceil và thu hẹp sang `[low, mid - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `res` với `hasFloor = false`, `hasCeil = false`. Nếu mảng rỗng thì trả về ngay `res`.
2. **Bước 2:** Gọi hàm đệ quy `findFloorAndCeilRec(arr, 0, n - 1, x, res)`.
3. **Bước 3:** Kiểm tra điều kiện dừng: nếu `low > high`, kết thúc nhánh đệ quy hiện tại.
4. **Bước 4:** Tính chỉ số giữa `mid = low + (high - low) / 2`.
5. **Bước 5:** So sánh `arr[mid]` với `x`:
   - Nếu `arr[mid] == x`: gán cả `floorVal` và `ceilVal` bằng `arr[mid]`, bật cả hai cờ thành `true` rồi dừng đệ quy.
   - Nếu `arr[mid] < x`: cập nhật `hasFloor = true`, `floorVal = arr[mid]` và đệ quy sang nửa phải `[mid + 1, high]`.
   - Nếu `arr[mid] > x`: cập nhật `hasCeil = true`, `ceilVal = arr[mid]` và đệ quy sang nửa trái `[low, mid - 1]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$, vì sau mỗi bước đệ quy kích thước đoạn tìm kiếm giảm đi một nửa.
- **Độ phức tạp không gian:** $O(\log n)$ cho ngăn xếp lời gọi đệ quy (call stack) theo chiều sâu của tìm kiếm nhị phân.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản (`x` nằm giữa, nhỏ hơn min, lớn hơn max) | `arr = [1, 4, 6, 8, 9]`, `x = 5 / 0 / 10` | `x=5`: Floor=4, Ceil=6; `x=0`: Floor=None, Ceil=1; `x=10`: Floor=9, Ceil=None |
| 2 | Trường hợp biên (mảng rỗng và mảng 1 phần tử) | `arr = [], x = 5` và `arr = [7], x = 7` | `[]`: Floor=None, Ceil=None; `[7]`: Floor=7, Ceil=7 |
| 3 | Mảng chứa số âm và phần tử trùng lặp | `arr = [-10, -3, -3, 0, 5, 5, 12]`, `x = -4 / 5` | `x=-4`: Floor=-10, Ceil=-3; `x=5`: Floor=5, Ceil=5 |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
