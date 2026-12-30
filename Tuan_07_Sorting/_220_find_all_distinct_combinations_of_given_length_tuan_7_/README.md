# Bài 220: Find all distinct combinations of given length (Tìm tất cả tổ hợp phân biệt có độ dài cho trước)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_220_find_all_distinct_combinations_of_given_length_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chưa được sắp xếp và có thể chứa phần tử trùng lặp) và một số nguyên không âm `k`. Hãy liệt kê tất cả các tổ hợp phân biệt có độ dài `k` được chọn từ các phần tử của mảng (mỗi vị trí trong mảng chỉ được chọn tối đa một lần, và các tổ hợp trùng giá trị chỉ xuất hiện một lần).

**Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n` và độ dài tổ hợp `k`.  
**Đầu ra (Output):** Danh sách tất cả các tổ hợp phân biệt độ dài `k` (theo thứ tự từ điển).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để loại bỏ tổ hợp trùng lặp khi mảng đầu vào có các phần tử giống nhau, ta kết hợp **Sắp xếp (`std::sort`)** và **Quay lui (Backtracking)**:
- Sắp xếp mảng tăng dần giúp đưa các phần tử bằng nhau đứng cạnh nhau.
- Trong mỗi tầng đệ quy bắt đầu từ chỉ số `start`, nếu gặp phần tử `nums[i] == nums[i - 1]` với `i > start`, ta bỏ qua vì nhánh bắt đầu bằng giá trị đó ở cùng tầng đã được xét trước đó.
- Ngoài ra, dùng cắt tỉa (`i <= n - (k - current.size())`) để dừng sớm khi số phần tử còn lại không đủ lấp đầy tổ hợp độ dài `k`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xử lý các trường hợp biên: nếu `k < 0` hoặc `k > n` trả về danh sách rỗng `[]`; nếu `k == 0` trả về `[[]]`.
2. **Bước 2:** Sắp xếp bản sao mảng `nums` tăng dần bằng `std::sort`.
3. **Bước 3:** Gọi hàm đệ quy `backtrackCombinations(nums, k, start=0, current, result)`:
   - Nếu `current.size() == k`, thêm `current` vào `result` và quay lui.
   - Tính số phần tử còn thiếu `needed = k - current.size()`.
   - Duyệt `i` từ `start` đến `n - needed`:
     - Nếu `i > start && nums[i] == nums[i - 1]` thì bỏ qua.
     - Thêm `nums[i]` vào `current`, gọi đệ quy với `start = i + 1`, sau đó lấy `nums[i]` ra khỏi `current`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left(n \log n + k \cdot \binom{n}{k}\right)$, trong đó $O(n \log n)$ cho bước sắp xếp và $O\left(k \cdot \binom{n}{k}\right)$ để sinh và sao chép tối đa $\binom{n}{k}$ tổ hợp độ dài $k$.
- **Độ phức tạp không gian:** $O(k)$ cho ngăn xếp đệ quy và mảng tạm `current` (không tính bộ nhớ lưu kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có các phần tử phân biệt | `nums = [1, 2, 3], k = 2` | `[[1, 2], [1, 3], [2, 3]]` |
| 2 | Mảng chưa sắp xếp và có trùng lặp | `nums = [1, 2, 1], k = 2` | `[[1, 1], [1, 2]]` |
| 3 | Trường hợp biên `k = 0` | `nums = [4, 5], k = 0` | `[[]]` |
| 4 | Trường hợp biên `k > n` | `nums = [4, 5], k = 3` | `[]` |
| 5 | Toàn bộ phần tử giống nhau | `nums = [7, 7, 7], k = 2` | `[[7, 7]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
