# Bài 213: Find pair with given sum in the array (Tìm cặp phần tử có tổng cho trước trong mảng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_213_find_pair_with_given_sum_in_the_array_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp `nums` và một số nguyên `target`. Hãy tìm một cặp chỉ số phân biệt `(i, j)` (`i < j`) sao cho `nums[i] + nums[j] == target`. Nếu không tồn tại cặp nào thỏa mãn, trả về `(-1, -1)`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng (Sắp xếp + Hai con trỏ):**
  - Nếu mảng đã được sắp xếp tăng dần, ta có thể đặt hai con trỏ `low` ở đầu mảng và `high` ở cuối mảng để hội tụ về `target` trong một lần duyệt.
  - Vì việc sắp xếp làm thay đổi vị trí ban đầu của các phần tử, ta đóng gói mỗi phần tử thành cặp `(giá_trị, chỉ_số_gốc)` trước khi sắp xếp để bảo toàn chỉ số trả về.
- **Cấu trúc dữ liệu:** `std::vector<std::pair<int, int>>` kết hợp `std::sort` và kỹ thuật hai con trỏ (`low`, `high`). Dùng kiểu `long long` khi cộng hai phần tử để tránh tràn số nguyên 32-bit.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng `n < 2`, trả về `(-1, -1)`.
2. **Bước 2:** Tạo mảng phụ `arr` gồm các cặp `(nums[i], i)` với `i` từ `0` đến `n - 1`.
3. **Bước 3:** Sắp xếp `arr` tăng dần theo giá trị phần tử bằng `std::sort`.
4. **Bước 4:** Khởi tạo `low = 0`, `high = n - 1`.
5. **Bước 5:** Trong khi `low < high`:
   - Tính `sum = (long long)arr[low].first + arr[high].first`.
   - Nếu `sum == target`, lấy hai chỉ số gốc `arr[low].second` và `arr[high].second`, sắp thứ tự nhỏ trước lớn sau và trả về.
   - Nếu `sum < target`, tăng `low` lên `1` để tăng tổng.
   - Ngược lại (`sum > target`), giảm `high` xuống `1` để giảm tổng.
6. **Bước 6:** Nếu vòng lặp kết thúc mà chưa tìm thấy, trả về `(-1, -1)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ do bước sắp xếp `std::sort`; vòng lặp hai con trỏ chỉ tốn $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ để lưu mảng cặp `(giá_trị, chỉ_số_gốc)` (nếu chỉ cần kiểm tra sự tồn tại hoặc trả về giá trị thì có thể sắp xếp trực tiếp tại chỗ với $O(1)$ bộ nhớ phụ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng dương có cặp tổng bằng `10` | `nums = [8, 7, 2, 5, 3, 1]`, `target = 10` | Cặp chỉ số hợp lệ có tổng bằng `10` (vd: `(0, 2)` ứng với `8 + 2`) |
| 2 | Mảng có số âm và giá trị trùng lặp | `nums = [-4, 5, -1, 5, 10, -6]`, `target = 10` | `(1, 3)` ứng với `5 + 5 = 10` |
| 3 | Không có cặp hợp lệ, mảng rỗng, mảng 1 phần tử | `nums = [5, 2, 6, 8, 1, 9]`, `target = 12`; `[]`; `[7]` | `(-1, -1)` cho cả ba trường hợp |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
