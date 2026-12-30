# Bài 041: Print all Triplets in an array with sum less than or equal to given number (In tất cả bộ ba phần tử có tổng nhỏ hơn hoặc bằng một số cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_041_print_all_triplets_in_an_array_with_sum_less_than_or_eq_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử (chưa được sắp xếp) và một số nguyên `target`. Yêu cầu tìm và in ra tất cả các bộ ba phần tử phân biệt $(a, b, c)$ trong mảng (theo thứ tự không giảm) sao cho:
$$a + b + c \le \text{target}$$

- **Input:** Mảng số nguyên `nums` và số nguyên `target`.
- **Output:** Danh sách các bộ ba $(a, b, c)$ thỏa mãn điều kiện tổng nhỏ hơn hoặc bằng `target`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt trâu 3 vòng lặp lồng nhau, độ phức tạp sẽ là $O(n^3)$ ngay cả khi không có bộ ba nào thỏa mãn. Để tối ưu hơn, ta kết hợp **Sắp xếp (Sorting)** và **Kỹ thuật hai con trỏ (Two Pointers)**:
- Sau khi sắp xếp mảng `nums` tăng dần, với mỗi phần tử cố định `nums[i]`, ta dùng hai con trỏ `low = i + 1` và `high = n - 1`.
- Nếu `nums[i] + nums[low] + nums[high] > target`, vì `nums[high]` quá lớn nên ta giảm `high`.
- Ngược lại, nếu `nums[i] + nums[low] + nums[high] <= target`, nhờ tính đơn điệu của mảng đã sắp xếp, mọi phần tử `nums[k]` với `low + 1 <= k <= high` đều thỏa mãn `nums[i] + nums[low] + nums[k] <= target`.
- Để tránh sinh bộ ba trùng lặp khi mảng có phần tử giống nhau, ta bỏ qua các giá trị trùng ở vị trí `i`, `low`, và `k`.
- **Cấu trúc dữ liệu:** `std::vector<int>` để lưu mảng đầu vào, `struct Triplet` và `std::vector<Triplet>` để lưu các bộ ba kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên; nếu kích thước mảng $n < 3$, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `nums` theo thứ tự tăng dần bằng `std::sort`.
3. **Bước 3:** Duyệt chỉ số `i` từ `0` đến `n - 3`:
   - Nếu `i > 0` và `nums[i] == nums[i - 1]`, bỏ qua để tránh bộ ba trùng lặp.
   - Khởi tạo `low = i + 1` và `high = n - 1`.
4. **Bước 4:** Trong khi `low < high`:
   - Tính `currentSum = (long long)nums[i] + nums[low] + nums[high]`.
   - Nếu `currentSum > target`, giảm `high` đi `1`.
   - Ngược lại (`currentSum <= target`):
     - Duyệt `k` từ `low + 1` đến `high`, ghi nhận bộ ba `(nums[i], nums[low], nums[k])` (bỏ qua nếu `k > low + 1` và `nums[k] == nums[k - 1]`).
     - Tăng `low` vượt qua tất cả các phần tử có giá trị bằng `nums[low]`.
5. **Bước 5:** Trả về danh sách `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2 + K)$, trong đó $n$ là số phần tử của mảng và $K$ là số lượng bộ ba thỏa mãn được sinh ra (trường hợp xấu nhất $K = O(n^3)$ nếu hầu hết mọi bộ ba đều thỏa mãn; khi ít kết quả hoặc kiểm tra tồn tại thì đạt $O(n^2)$). Sắp xếp tốn $O(n \log n)$.
- **Độ phức tạp không gian:** $O(n)$ (do hàm nhận bản sao mảng để không làm thay đổi dữ liệu gốc; nếu sắp xếp trực tiếp tại chỗ thì không gian phụ trợ của thuật toán là $O(\log n)$ cho stack đệ quy của `std::sort`), chưa tính không gian lưu danh sách kết quả $O(K)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản chưa sắp xếp | `nums = [2, 7, 4, 9, 5, 1, 3]`, `target = 10` | `[(1, 2, 3), (1, 2, 4), (1, 2, 5), (1, 2, 7), (1, 3, 4), (1, 3, 5), (1, 4, 5), (2, 3, 4), (2, 3, 5)]` |
| 2 | Không có bộ ba nào thỏa mãn | `nums = [5, 6, 7]`, `target = 10` | `[]` |
| 3 | Mảng có số âm và phần tử trùng lặp | `nums = [-2, 0, 1, 1, 2, -2]`, `target = 1` | `[(-2, -2, 0), (-2, -2, 1), (-2, -2, 2), (-2, 0, 1), (-2, 0, 2), (-2, 1, 1), (-2, 1, 2)]` |
| 4 | Trường hợp biên ít hơn 3 phần tử | `nums = [1, 2]`, `target = 5` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
