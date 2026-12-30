# Bài 010: Find equilibrium index of an array (Tìm chỉ số cân bằng của mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_010_find_equilibrium_index_of_an_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử. Một chỉ số `i` ($0 \le i < n$) được gọi là **chỉ số cân bằng (equilibrium index)** nếu tổng các phần tử đứng trước `i` bằng tổng các phần tử đứng sau `i`:
$$\sum_{k=0}^{i-1} nums[k] = \sum_{k=i+1}^{n-1} nums[k]$$
(Quy ước tổng bên trái của `i = 0` bằng `0`, và tổng bên phải của `i = n - 1` bằng `0`).

- **Input:** Mảng số nguyên `nums` có $n$ phần tử.
- **Output:** Danh sách tất cả các chỉ số cân bằng của mảng (theo thứ tự tăng dần), hoặc danh sách rỗng `[]` nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì dùng mảng phụ lưu tổng tiền tố/hậu tố mất $O(n)$ bộ nhớ, ta có thể tối ưu không gian xuống **$O(1)$**:
- Tính trước tổng toàn bộ mảng `total_sum` (dùng `long long` để tránh tràn số).
- Duyệt qua từng chỉ số `i` từ trái sang phải, đồng thời duy trì tổng các phần tử bên trái `left_sum`.
- Tại chỉ số `i`, tổng các phần tử bên phải được tính trực tiếp bằng `right_sum = total_sum - left_sum - nums[i]`.
- Nếu `left_sum == right_sum`, ghi nhận `i` là một chỉ số cân bằng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Tính `total_sum` bằng cách cộng toàn bộ các phần tử trong mảng `nums`.
2. **Bước 2:** Khởi tạo `left_sum = 0` và danh sách kết quả `indices` rỗng.
3. **Bước 3:** Duyệt `i` từ `0` đến `n - 1`:
   - Tính `right_sum = total_sum - left_sum - nums[i]`.
   - Nếu `left_sum == right_sum`, thêm `i` vào `indices`.
   - Cập nhật `left_sum += nums[i]`.
4. **Bước 4:** Trả về danh sách `indices`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì chỉ cần hai lượt duyệt tuyến tính độc lập qua mảng.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ trợ (không tính mảng `indices` dùng để chứa kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều chỉ số cân bằng | `[0, -3, 5, -4, -2, 3, 1, 0]` | `[0, 3, 7]` |
| 2 | Mảng không có chỉ số cân bằng | `[1, 2, 3]` | `[]` |
| 3 | Mảng rỗng (trường hợp biên) | `[]` | `[]` |
| 4 | Mảng có 1 phần tử | `[42]` | `[0]` |
| 5 | Mảng kinh điển có số âm và dương | `[-7, 1, 5, 2, -4, 3, 0]` | `[3, 6]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
