# Bài 035: Find pairs with given difference k in the array | Constant space solution (Tìm các cặp có hiệu bằng k với không gian hằng số)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_035_find_pairs_with_given_difference_k_in_the_array_constan_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa được sắp xếp `arr` gồm $n$ phần tử và một số nguyên không âm `k`. Hãy tìm tất cả các cặp phần tử **duy nhất** $(a, b)$ trong mảng sao cho $|a - b| = k$, với ràng buộc sử dụng **không gian bộ nhớ phụ hằng số $O(1)$** (không dùng bảng băm hay tập hợp phụ).

- **Input:** Mảng số nguyên `arr` và số nguyên `k`.
- **Output:** Danh sách các cặp số $(a, b)$ với $a \le b$ thỏa mãn $b - a = k$, không chứa cặp trùng lặp.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì dùng `unordered_set` tốn $O(n)$ bộ nhớ phụ, ta **sắp xếp mảng tại chỗ** bằng `std::sort` rồi áp dụng kỹ thuật **hai con tro (Two Pointers)** `i` và `j`:
- Khi mảng đã tăng dần, hiệu `arr[j] - arr[i]` có tính đơn điệu theo từng con trỏ:
  - Nếu `arr[j] - arr[i] < k`, ta tăng `j` để tăng hiệu.
  - Nếu `arr[j] - arr[i] > k`, ta tăng `i` để giảm hiệu.
  - Nếu `arr[j] - arr[i] == k`, ta ghi nhận cặp `(arr[i], arr[j])` và bỏ qua toàn bộ các phần tử trùng giá trị với `arr[i]` và `arr[j]` để tránh lặp kết quả.
- Cách làm này không sử dụng thêm mảng hay cấu trúc băm phụ nào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu số lượng phần tử $n < 2$ hoặc $k < 0$, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `arr` tăng dần tại chỗ bằng `std::sort`.
3. **Bước 3:** Khởi tạo hai con trỏ `i = 0`, `j = 1`.
4. **Bước 4:** Lặp trong khi `i < n` và `j < n`:
   - Nếu `i == j`, tăng `j` lên `1` rồi tiếp tục vòng lặp (đảm bảo hai vị trí khác nhau).
   - Tính `diff = (long long)arr[j] - arr[i]` (ép kiểu `long long` để tránh tràn số).
   - Nếu `diff == k`: lưu cặp `(arr[i], arr[j])`, sau đó tăng `i` qua hết các phần tử bằng `arr[i]` cũ và tăng `j` qua hết các phần tử bằng `arr[j]` cũ.
   - Nếu `diff < k`: tăng `j` lên `1`.
   - Ngược lại (`diff > k`): tăng `i` lên `1`.
5. **Bước 5:** Trả về danh sách các cặp duy nhất tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n)$ do bước sắp xếp mảng; vòng lặp hai con trỏ sau đó chỉ duyệt qua mảng trong $O(n)$.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ cho thuật toán hai con trỏ (tính trên mô hình sắp xếp tại chỗ; không tính vùng nhớ chứa danh sách kết quả trả về và stack đệ quy $O(\log n)$ nội bộ của `std::sort`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng chưa sắp xếp có phần tử trùng lặp | `arr = [1, 5, 2, 2, 2, 5, 5, 4], k = 3` | `[(1, 4), (2, 5)]` |
| 2 | Trường hợp `k = 0` (cặp hai số bằng nhau) | `arr = [3, 1, 3, 5, 5, 5, 2], k = 0` | `[(3, 3), (5, 5)]` |
| 3 | Mảng có số âm và kiểm tra mảng 1 phần tử / rỗng | `arr = [-4, -1, 0, 2, -4, 3], k = 3` | `[(-4, -1), (-1, 2), (0, 3)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
