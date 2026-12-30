# Bài 018: Find minimum sum subarray of given size k (Tìm mảng con kích thước k có tổng nhỏ nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_018_find_minimum_sum_subarray_of_given_size_k_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` có $n$ phần tử và một số nguyên dương `k`.
- **Đầu vào (Input):** Mảng số nguyên `nums` và kích thước cửa sổ `k`.
- **Đầu ra (Output):** Mảng con liên tiếp gồm đúng `k` phần tử có tổng nhỏ nhất (gồm trạng thái hợp lệ `valid`, giá trị tổng `minSum` và khoảng chỉ số `[startIdx, endIdx]`). Nếu `k <= 0` hoặc `k > n`, báo không hợp lệ (`valid = false`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì tính lại tổng của từng đoạn độ dài `k` từ đầu (mất $\mathcal{O}(n \cdot k)$), ta dùng kỹ thuật **Cửa sổ trượt kích thước cố định (Fixed-size Sliding Window)** trên mảng `std::vector<int>`:
- Tổng của đoạn `[i - k + 1, i]` thu được trực tiếp từ tổng đoạn trước đó `[i - k, i - 1]` bằng cách cộng thêm phần tử mới đi vào `nums[i]` và trừ đi phần tử vừa rời khỏi cửa sổ `nums[i - k]`.
- Sử dụng kiểu `long long` để lưu tổng nhằm tránh tràn số khi các phần tử có giá trị lớn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện hợp lệ: nếu `k <= 0` hoặc `k > n`, trả về kết quả `valid = false`, `minSum = 0`, `[-1, -1]`.
2. **Bước 2:** Tính tổng `windowSum` cho `k` phần tử đầu tiên từ chỉ số `0` đến `k - 1`. Khởi tạo `minSum = windowSum`, `startIdx = 0`, `endIdx = k - 1`, `valid = true`.
3. **Bước 3:** Duyệt `i` từ `k` đến `n - 1`:
   - Cập nhật `windowSum = windowSum + nums[i] - nums[i - k]`.
   - Nếu `windowSum < minSum`, cập nhật `minSum = windowSum`, `startIdx = i - k + 1`, `endIdx = i`.
4. **Bước 4:** Trả về kết quả tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ vì mỗi phần tử của mảng được cộng vào cửa sổ đúng một lần và trừ ra tối đa một lần.
- **Độ phức tạp không gian:** $\mathcal{O}(1)$ do chỉ sử dụng một số biến lưu tổng và chỉ số.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản với số dương | `nums = [10, 4, 2, 5, 6, 3, 8, 1]`, `k = 3` | `valid = true`, `minSum = 11`, `range = [1, 3]` |
| 2 | Mảng có chứa số âm | `nums = [-4, 2, -5, 1, 3, -7, 2]`, `k = 2` | `valid = true`, `minSum = -5`, `range = [5, 6]` |
| 3 | Trường hợp biên `k == n` | `nums = [3, -1, 4]`, `k = 3` | `valid = true`, `minSum = 6`, `range = [0, 2]` |
| 4 | Trường hợp không hợp lệ `k > n` | `nums = [1, 2]`, `k = 5` | `valid = false`, `minSum = 0`, `range = [-1, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
