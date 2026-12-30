# Bài 023: Trapping Rain Water within given set of bars (Tính lượng nước mưa đọng lại giữa các cột)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_023_trapping_rain_water_within_given_set_of_bars_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên không âm `heights` gồm `n` phần tử biểu diễn bản đồ độ cao của các cột liên tiếp (mỗi cột có chiều rộng bằng `1`). Hãy tính tổng lượng nước mưa tối đa có thể đọng lại giữa các cột sau khi trời mưa.

- **Đầu vào (Input):** Mảng số nguyên không âm `heights` có kích thước `n`.
- **Đầu ra (Output):** Một số nguyên (`long long`) là tổng lượng nước mưa có thể giữ lại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Tại vị trí `i`, lượng nước có thể đọng trên đỉnh cột `i` bằng:
$$\min(\text{maxLeft}[i], \text{maxRight}[i]) - \text{heights}[i]$$
(nếu giá trị này dương), trong đó `maxLeft[i]` là chiều cao lớn nhất bên trái `i` và `maxRight[i]` là chiều cao lớn nhất bên phải `i`.

Thay vì dùng 2 mảng phụ tốn $O(n)$ bộ nhớ, ta dùng kỹ thuật **Hai con trỏ (Two Pointers)** với `left` bắt đầu từ `0` và `right` bắt đầu từ `n - 1`, cùng hai biến `leftMax` và `rightMax`:
- Nếu `heights[left] <= heights[right]`, thì mực nước tại `left` chắc chắn bị giới hạn bởi `leftMax` (vì phía phải đã có `heights[right] >= heights[left]` và các phần tử chặn lớn hơn hoặc bằng `leftMax`).
- Tương tự, nếu `heights[left] > heights[right]`, mực nước tại `right` bị giới hạn bởi `rightMax`.

**Cấu trúc dữ liệu:** `std::vector<int>` lưu độ cao các cột và các biến nguyên đơn giản.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu kích thước mảng `n < 3`, không thể tạo thành hố chứa nước nên trả về `0`.
2. **Bước 2:** Khởi tạo `left = 0`, `right = n - 1`, `leftMax = 0`, `rightMax = 0`, `water = 0`.
3. **Bước 3:** Lặp khi `left < right`:
   - Nếu `heights[left] <= heights[right]`:
     - Nếu `heights[left] >= leftMax`, cập nhật `leftMax = heights[left]`.
     - Ngược lại, cộng thêm `leftMax - heights[left]` vào `water`.
     - Tăng `left` lên `1`.
   - Ngược lại (`heights[left] > heights[right]`):
     - Nếu `heights[right] >= rightMax`, cập nhật `rightMax = heights[right]`.
     - Ngược lại, cộng thêm `rightMax - heights[right]` vào `water`.
     - Giảm `right` đi `1`.
4. **Bước 4:** Kết thúc vòng lặp, trả về `water`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Mỗi phần tử được duyệt qua đúng một lần khi hai con trỏ tiến về phía nhau.
- **Độ phức tạp không gian:** $O(1)$ — Chỉ sử dụng một số lượng hằng số các biến nguyên phụ trợ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản nhiều hố nước | `[7, 0, 4, 2, 5, 0, 6, 4, 0, 5]` | `25` |
| 2 | Nhiều đỉnh và thung lũng xen kẽ | `[0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1]` | `6` |
| 3 | Mảng rỗng | `[]` | `0` |
| 4 | Mảng có 1 phần tử | `[5]` | `0` |
| 5 | Dãy tăng đơn điệu (không đọng nước) | `[1, 2, 3, 4, 5]` | `0` |
| 6 | Hai thành biên cao chứa các cột thấp | `[4, 2, 0, 3, 2, 5]` | `9` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
