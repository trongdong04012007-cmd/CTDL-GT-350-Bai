# Bài 002: Print all sub-arrays with 0 sum (In tất cả các mảng con có tổng bằng 0)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_002_print_all_sub_arrays_with_0_sum_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa số âm, số dương và số `0`). Hãy tìm và in ra tất cả các mảng con liên tiếp (khác rỗng) có tổng các phần tử bằng `0`.
- **Đầu vào (Input):** Mảng số nguyên `nums`.
- **Đầu ra (Output):** Danh sách tất cả các cặp chỉ số `[start, end]` và các mảng con tương ứng có tổng bằng `0`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán mở rộng từ bài 001: thay vì chỉ dừng lại khi thấy tổng tiền tố lặp lại lần đầu, ta cần liệt kê **mọi** mảng con có tổng bằng `0`.
Ta sử dụng kỹ thuật **Tổng tiền tố (Prefix Sum)** kết hợp bảng băm **`std::unordered_map<long long, std::vector<int>>`**:
- Khóa (key) là giá trị tổng tiền tố `prefixSum` (kiểu `long long` để tránh tràn số).
- Giá trị (value) là danh sách (`std::vector<int>`) chứa tất cả các chỉ số `j` mà tổng tiền tố từ `0` đến `j` bằng `prefixSum`.
- Khi đang ở chỉ số `i`, nếu `prefixSum` đã xuất hiện trước đó tại các chỉ số `j`, thì với mỗi `j` trong danh sách, mảng con liên tiếp từ `j + 1` đến `i` đều có tổng bằng `0`.
- Khởi tạo `prefixIndices[0] = {-1}` để xử lý tự nhiên các mảng con có tổng bằng `0` bắt đầu từ chỉ số `0`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `result` (danh sách các cặp chỉ số `(start, end)`) và bảng băm `std::unordered_map<long long, std::vector<int>> prefixIndices`.
2. **Bước 2:** Thêm `-1` vào `prefixIndices[0]` để đại diện cho tổng tiền tố bằng `0` trước phần tử đầu tiên.
3. **Bước 3:** Khởi tạo `long long prefixSum = 0`. Duyệt từng phần tử `nums[i]` với `i` từ `0` đến `n - 1`:
   - Cập nhật `prefixSum += nums[i]`.
   - Kiểm tra xem `prefixSum` đã có trong `prefixIndices` chưa. Nếu có, duyệt qua từng chỉ số `prevIdx` trong `prefixIndices[prefixSum]` và ghi nhận cặp chỉ số `(prevIdx + 1, i)` vào `result`.
   - Thêm chỉ số `i` vào danh sách `prefixIndices[prefixSum]`.
4. **Bước 4:** Trả về `result` và in ra toàn bộ các mảng con tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + k)$ trung bình, trong đó $n$ là số phần tử của mảng và $k$ là tổng số mảng con có tổng bằng `0` tìm được (trường hợp xấu nhất như mảng toàn số `0` thì $k = \frac{n(n+1)}{2}$, do đó là $O(n^2)$ vì bản thân việc liệt kê đầu ra đòi hỏi $O(k)$ thao tác).
- **Độ phức tạp không gian:** $O(n)$ cho bảng băm `prefixIndices` lưu tất cả $n + 1$ vị trí tổng tiền tố (không tính bộ nhớ lưu kết quả đầu ra $O(k)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều mảng con tổng bằng 0 chồng chéo | `[3, 4, -7, 3, 1, 3, 1, -4, -2, -2]` | `(0..2), (1..3), (2..5), (5..7), (0..9), (3..9)` |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `[]` (0 mảng con) |
| 3 | Mảng toàn số 0 | `[0, 0, 0]` | `(0..0), (0..1), (1..1), (0..2), (1..2), (2..2)` |
| 4 | Mảng không có mảng con tổng bằng 0 | `[1, 2, 3, 4]` | `[]` (0 mảng con) |
| 5 | Mảng hỗn hợp số dương và số âm | `[6, 3, -1, -3, 4, -2, 2, 4, 6, -12, -7]` | `(2..4), (2..6), (5..6), (6..9), (0..10)` |

## 6. Hướng dẫn biên dịch và chạy
```bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
```
