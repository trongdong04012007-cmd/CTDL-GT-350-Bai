# Bài 005: Find maximum length sub-array having given sum (Tìm mảng con có độ dài lớn nhất có tổng cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_005_find_maximum_length_sub_array_having_given_sum_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chứa số dương, số âm và số `0`) và một giá trị tổng mục tiêu `target`. Hãy tìm mảng con liên tiếp (contiguous sub-array) có độ dài lớn nhất sao cho tổng các phần tử của nó đúng bằng `target`.

- **Input:** Mảng số nguyên `nums` có $n$ phần tử và số nguyên `target`.
- **Output:** Cặp chỉ số `[start, end]` (và độ dài tương ứng) của mảng con liên tiếp dài nhất có tổng bằng `target`, hoặc `[-1, -1]` (độ dài `0`) nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu mảng chỉ toàn số dương, ta có thể dùng kỹ thuật hai con trỏ (Sliding Window). Tuy nhiên, khi mảng chứa số âm và số `0`, tổng cộng dồn không còn đơn điệu nên kỹ thuật **Prefix Sum kết hợp Hash Map (`std::unordered_map`)** là tối ưu nhất:

- Gọi `prefix_sum` là tổng các phần tử từ chỉ số `0` đến `i`.
- Nếu tại vị trí `i` tồn tại một vị trí `j < i` trước đó có tổng tiền tố bằng `prefix_sum - target`, thì đoạn `[j + 1, i]` có tổng đúng bằng `target`.
- Để thu được mảng con **dài nhất**, với mỗi giá trị `prefix_sum`, ta chỉ lưu **chỉ số xuất hiện đầu tiên** của nó vào bảng băm `first_seen`.
- Khởi tạo `first_seen[0] = -1` để xử lý trường hợp mảng con bắt đầu ngay từ chỉ số `0`. Dùng kiểu `long long` cho tổng để tránh tràn số.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `first_seen` với `first_seen[0] = -1`, `prefix_sum = 0`, `max_len = 0`, `best_start = -1`, `best_end = -1`.
2. **Bước 2:** Duyệt từng phần tử `nums[i]` với `i` từ `0` đến `n - 1`:
   - Cập nhật `prefix_sum += nums[i]`.
   - Tính `needed = prefix_sum - target`.
   - Nếu `needed` đã có trong `first_seen` tại chỉ số `j`, tính `len = i - j`. Nếu `len > max_len`, cập nhật `max_len = len`, `best_start = j + 1`, `best_end = i`.
   - Nếu `prefix_sum` chưa tồn tại trong `first_seen`, lưu `first_seen[prefix_sum] = i`.
3. **Bước 3:** Trả về cặp chỉ số `{best_start, best_end}`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình vì mỗi phần tử chỉ duyệt qua một lần và các thao tác tra cứu/chèn trên `std::unordered_map` mất $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ trong trường hợp xấu nhất để lưu tối đa $n + 1$ giá trị tổng tiền tố khác nhau trong bảng băm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có số dương, âm và 0 | `nums = [5, 6, -5, 5, 3, 5, 3, -2, 0], target = 8` | `range = [2, 5], length = 4` (`[-5, 5, 3, 5]`) |
| 2 | Mảng rỗng (trường hợp biên) | `nums = [], target = 5` | `range = [-1, -1], length = 0` |
| 3 | Mảng toàn số 0 với target = 0 | `nums = [0, 0, 0, 0], target = 0` | `range = [0, 3], length = 4` |
| 4 | Không tồn tại mảng con thỏa mãn | `nums = [-3, -2, -1], target = 10` | `range = [-1, -1], length = 0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
