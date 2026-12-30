# Bài 036: Quickselect Algorithm (Thuật toán Quickselect tìm phần tử nhỏ thứ k)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_036_quickselect_algorithm_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp `arr` gồm $n$ phần tử và một số nguyên dương $k$ ($1 \le k \le n$). Hãy tìm phần tử nhỏ thứ $k$ trong mảng (tức phần tử ở chỉ số `k - 1` nếu mảng được sắp xếp tăng dần) một cách hiệu quả mà không cần sắp xếp toàn bộ mảng.

- **Input:** Mảng số nguyên `arr` và vị trí thứ tự `k` ($1 \le k \le n$).
- **Output:** Giá trị của phần tử nhỏ thứ $k$ trong mảng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán **Quickselect** dựa trên ý tưởng chia để trị của Quicksort nhưng chỉ đi tiếp vào **một nhánh** chứa vị trí `targetIdx = k - 1`:
- Ta sử dụng bộ sinh số ngẫu nhiên `std::mt19937` để chọn **pivot ngẫu nhiên** trong đoạn `[left, right]` nhằm tránh trường hợp xấu nhất trên dữ liệu đã sắp xếp sẵn.
- Ta dùng **phân hoạch 3 đường (3-way Partition / Dutch National Flag)** chia mảng thành 3 phần: `< pivotVal`, `== pivotVal`, và `> pivotVal`. Cách phân hoạch này đặc biệt tối ưu khi mảng có nhiều phần tử trùng lặp.
- Cài đặt bằng vòng lặp `while` (lặp thay cho đệ quy đuôi) giúp không tốn thêm stack đệ quy.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra tính hợp lệ của `k` ($1 \le k \le n$), đặt `targetIdx = k - 1`, `left = 0`, `right = n - 1`.
2. **Bước 2:** Trong khi `left <= right`:
   - Nếu `left == right`, trả về `arr[left]`.
   - Chọn ngẫu nhiên một phần tử làm `pivotVal` trong đoạn `[left, right]`.
3. **Bước 3:** Phân hoạch 3 đường đoạn `[left, right]` theo `pivotVal` với 3 chỉ số `lt`, `i`, `gt`:
   - `arr[left .. lt - 1]` nhỏ hơn `pivotVal`.
   - `arr[lt .. gt]` bằng `pivotVal`.
   - `arr[gt + 1 .. right]` lớn hơn `pivotVal`.
4. **Bước 4:** So sánh `targetIdx` với đoạn `[lt, gt]`:
   - Nếu `targetIdx < lt`: thu hẹp khoảng tìm kiếm sang trái (`right = lt - 1`).
   - Nếu `targetIdx > gt`: thu hẹp khoảng tìm kiếm sang phải (`left = gt + 1`).
   - Ngược lại (`lt <= targetIdx <= gt`): trả về `arr[targetIdx]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Trung bình $O(n)$ (do kích thước đoạn cần xét giảm theo cấp số nhân: $n + n/2 + n/4 + \dots = 2n$); trường hợp xấu nhất theo lý thuyết là $O(n^2)$ nhưng xác suất xảy ra cực thấp nhờ chọn pivot ngẫu nhiên và phân hoạch 3 đường.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (khi thao tác trên mảng đầu vào hoặc $O(n)$ nếu sao chép mảng để giữ nguyên mảng gốc như trong hàm minh họa).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản chưa sắp xếp | `arr = [7, 4, 6, 3, 9, 1], k = 2` | `3` |
| 2 | Trường hợp biên 1 phần tử | `arr = [99], k = 1` | `99` |
| 3 | Mảng có số âm và nhiều phần tử trùng lặp (kết hợp kiểm tra toàn bộ `k` từ `1..n`) | `arr = [-5, 2, 2, -10, 7, 2, 0, -5, 12], k = 5` | `2` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
