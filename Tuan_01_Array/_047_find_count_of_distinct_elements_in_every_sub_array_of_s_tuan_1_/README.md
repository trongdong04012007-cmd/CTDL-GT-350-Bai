# Bài 047: Find count of distinct elements in every sub-array of size k (Đếm số phần tử phân biệt trong mọi mảng con kích thước k)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_047_find_count_of_distinct_elements_in_every_sub_array_of_s_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử và một số nguyên dương `k`. Hãy tìm số lượng phần tử phân biệt trong mỗi mảng con liên tiếp (cửa sổ) có kích thước `k` khi trượt từ trái sang phải.

- **Đầu vào (Input):** Mảng số nguyên `nums` và số nguyên `k`.
- **Đầu ra (Output):** Mảng gồm `n - k + 1` số nguyên (hoặc mảng rỗng nếu `k <= 0` hoặc `k > n`), trong đó phần tử thứ `i` là số lượng giá trị phân biệt trong đoạn `nums[i ... i + k - 1]`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt lại từng cửa sổ kích thước `k`, độ phức tạp sẽ là $O(n \cdot k)$. Để tối ưu xuống tuyến tính, ta áp dụng kỹ thuật **Cửa sổ trượt (Sliding Window)** kết hợp với **Bảng băm (`std::unordered_map<int, int>`)** để lưu tần suất xuất hiện của các phần tử hiện có trong cửa sổ:
- Số lượng phần tử phân biệt trong cửa sổ hiện tại chính là kích thước `freq.size()` của bảng băm.
- Khi trượt cửa sổ sang phải 1 vị trí, ta chỉ cần giảm tần suất của phần tử rời khỏi cửa sổ (xóa khỏi map nếu tần suất về `0`) và tăng tần suất của phần tử mới đi vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `k <= 0` hoặc `k > n`, trả về mảng kết quả rỗng.
2. **Bước 2:** Khởi tạo bảng băm `freq`. Duyệt `k` phần tử đầu tiên (`0` đến `k - 1`) để đếm tần suất và thêm `freq.size()` vào mảng kết quả.
3. **Bước 3:** Lặp `i` từ `k` đến `n - 1`:
   - Giảm tần suất của `nums[i - k]`; nếu tần suất bằng `0`, gọi `freq.erase(nums[i - k])`.
   - Tăng tần suất của `nums[i]` trong `freq`.
   - Ghi nhận `freq.size()` vào mảng kết quả.
4. **Bước 4:** Trả về mảng kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình vì mỗi phần tử được thêm vào và xóa khỏi `unordered_map` tối đa 1 lần (trường hợp xấu nhất băm đụng độ là $O(n \cdot k)$).
- **Độ phức tạp không gian:** $O(k)$ để lưu bảng băm tần suất chứa tối đa `k` phần tử phân biệt trong một cửa sổ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `nums = [2, 1, 2, 3, 2, 1, 4, 5]`, `k = 5` | `[3, 3, 4, 5]` |
| 2 | Các phần tử giống nhau | `nums = [7, 7, 7, 7]`, `k = 2` | `[1, 1, 1]` |
| 3 | Chứa số âm và `k = n` | `nums = [-1, -2, -1, 0, 5]`, `k = 5` | `[4]` |
| 4 | Trường hợp biên `k > n` | `nums = [1, 2]`, `k = 4` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
