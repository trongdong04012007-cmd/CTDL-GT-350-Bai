# Bài 029: Find Triplet with given sum in an array (Tìm bộ ba có tổng cho trước trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_029_find_triplet_with_given_sum_in_an_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp `nums` gồm $n$ phần tử và một số nguyên mục tiêu `target`. Hãy tìm tất cả các bộ ba phần tử $(a, b, c)$ duy nhất (theo giá trị, ở các chỉ số khác nhau trong mảng) sao cho:
$$a + b + c = \text{target}$$

- **Đầu vào:** Mảng số nguyên `nums` và giá trị tổng mục tiêu `target`.
- **Đầu ra:** Danh sách các bộ ba tăng dần không trùng lặp có tổng bằng `target` (trả về danh sách rỗng nếu không có bộ ba nào hoặc mảng có ít hơn 3 phần tử).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu duyệt 3 vòng lặp lồng nhau sẽ tốn thời gian $O(n^3)$.
- Để tối ưu, ta **sắp xếp mảng tăng dần** trước, sau đó cố định một phần tử `nums[i]` và chuyển bài toán về tìm cặp hai số còn lại có tổng bằng `target - nums[i]` trên đoạn `[i + 1, n - 1]` bằng **kỹ thuật hai con trỏ (Two Pointers)**.
- Việc sắp xếp giúp dễ dàng bỏ qua các phần tử trùng lặp tại cả 3 vị trí (`i`, `left`, `right`) để đảm bảo các bộ ba trả về là duy nhất, đồng thời dùng kiểu `long long` khi cộng để tránh tràn số `int`.
- **Cấu trúc dữ liệu:** `std::vector<int>` và `std::vector<std::vector<int>>`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên; nếu kích thước mảng $n < 3$, trả về danh sách kết quả rỗng.
2. **Bước 2:** Sắp xếp mảng `nums` theo thứ tự không giảm bằng `std::sort`.
3. **Bước 3:** Duyệt chỉ số `i` từ `0` đến `n - 3`:
   - Nếu `i > 0` và `nums[i] == nums[i - 1]`, bỏ qua để tránh tạo bộ ba trùng lặp.
   - Khởi tạo hai con trỏ `left = i + 1` và `right = n - 1`.
4. **Bước 4:** Khi `left < right`, tính `currentSum = (long long)nums[i] + nums[left] + nums[right]`:
   - Nếu `currentSum == target`: lưu bộ ba `{nums[i], nums[left], nums[right]}` vào kết quả, sau đó dịch `left` sang phải và `right` sang trái qua hết các giá trị trùng lặp.
   - Nếu `currentSum < target`: tăng `left` lên 1 để tăng tổng.
   - Nếu `currentSum > target`: giảm `right` đi 1 để giảm tổng.
5. **Bước 5:** Trả về danh sách các bộ ba tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ — Sắp xếp mảng mất $O(n \log n)$, vòng lặp ngoài chạy $O(n)$ lần và vòng lặp hai con trỏ bên trong chạy tối đa $O(n)$ bước cho mỗi `i`.
- **Độ phức tạp không gian:** $O(\log n)$ không gian phụ cho ngăn xếp đệ quy của `std::sort` (không tính bộ nhớ lưu danh sách kết quả đầu ra và bản sao mảng đầu vào).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có nhiều bộ ba hợp lệ | `nums = [2, 7, 4, 0, 9, 5, 1, 3]`, `target = 6` | `[[0, 1, 5], [0, 2, 4], [1, 2, 3]]` |
| 2 | Mảng chứa số âm và phần tử trùng lặp | `nums = [-1, 0, 1, 2, -1, -4]`, `target = 0` | `[[-1, -1, 2], [-1, 0, 1]]` |
| 3 | Trường hợp biên (mảng ít hơn 3 phần tử) | `nums = [1, 2]`, `target = 3` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
