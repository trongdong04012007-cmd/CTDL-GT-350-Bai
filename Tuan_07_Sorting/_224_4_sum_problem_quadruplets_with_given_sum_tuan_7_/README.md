# Bài 224: 4 sum problem | Quadruplets with given sum (Bài toán tổng 4 số | Bộ tứ có tổng cho trước)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_224_4_sum_problem_quadruplets_with_given_sum_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên chưa sắp xếp `nums` gồm `n` phần tử và một số nguyên `target`. Hãy kiểm tra xem trong mảng có tồn tại ít nhất một bộ 4 phần tử tại 4 chỉ số phân biệt `(i, j, k, l)` sao cho:
$$nums[i] + nums[j] + nums[k] + nums[l] = target$$
Nếu tồn tại, trả về `true` cùng một bộ tứ hợp lệ; ngược lại trả về `false`.

- **Đầu vào (Input):** Mảng số nguyên `nums` và giá trị tổng mục tiêu `target`.
- **Đầu ra (Output):** Giá trị boolean cho biết có tồn tại bộ tứ thỏa mãn hay không (kèm bộ tứ tìm được nếu có).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Sắp xếp + Hai con trỏ):**
  - Cách vét cạn dùng 4 vòng lặp lồng nhau mất thời gian $O(n^4)$.
  - Bằng cách **sắp xếp mảng tăng dần** trước ($O(n \log n)$), ta cố định 2 phần tử đầu `nums[i]` và `nums[j]` ($i < j$), bài toán còn lại trở thành tìm cặp 2 số trong đoạn `[j + 1, n - 1]` có tổng bằng `target - nums[i] - nums[j]`.
  - Vì đoạn con đã được sắp xếp, ta dùng **hai con trỏ (`left`, `right`)** di chuyển từ hai đầu vào giữa trong $O(n)$ để tìm cặp thỏa mãn, giảm độ phức tạp tổng xuống $O(n^3)$ mà chỉ dùng $O(1)$ bộ nhớ phụ (trên bản sao mảng).
  - Kết hợp kỹ thuật cắt tỉa (pruning) theo tổng nhỏ nhất và lớn nhất có thể với `nums[i]` để tăng tốc thực tế, đồng thời dùng kiểu `long long` khi cộng để tránh tràn số.
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu mảng đầu vào và bộ tứ kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên; nếu kích thước mảng `n < 4` thì trả về `false` ngay lập tức.
2. **Bước 2:** Sắp xếp mảng `nums` theo thứ tự không giảm bằng `std::sort`.
3. **Bước 3:** Duyệt chỉ số thứ nhất `i` từ `0` đến `n - 4`:
   - Nếu tổng 4 phần tử nhỏ nhất bắt đầu từ `i` lớn hơn `target` thì dừng vòng lặp (cắt tỉa).
   - Nếu tổng `nums[i]` với 3 phần tử lớn nhất cuối mảng nhỏ hơn `target` thì bỏ qua `i` hiện tại.
4. **Bước 4:** Với mỗi `i`, duyệt chỉ số thứ hai `j` từ `i + 1` đến `n - 3`, khởi tạo `left = j + 1` và `right = n - 1`.
5. **Bước 5:** Trong khi `left < right`, tính `sum = nums[i] + nums[j] + nums[left] + nums[right]`:
   - Nếu `sum == target`: lưu 4 phần tử vào `out` và trả về `true`.
   - Nếu `sum < target`: tăng `left` lên `1` để tăng tổng.
   - Nếu `sum > target`: giảm `right` đi `1` để giảm tổng.
6. **Bước 6:** Nếu duyệt hết các cặp `(i, j)` mà không tìm thấy, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^3)$ — Sắp xếp mất $O(n \log n)$, sau đó có 2 vòng lặp lồng nhau cho `i`, `j` và vòng lặp hai con trỏ mất $O(n)$ cho mỗi cặp `(i, j)`.
- **Độ phức tạp không gian:** $O(n)$ nếu tạo bản sao mảng để giữ nguyên mảng gốc (hoặc $O(\log n)$ bộ nhớ ngăn xếp của `std::sort` nếu sắp xếp trực tiếp tại chỗ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản có bộ tứ thỏa mãn | `nums = [2, 7, 4, 0, 9, 5, 1, 3]`, `target = 20` | `true` (ví dụ `[0, 4, 7, 9]`, tổng = `20`) |
| 2 | Không tồn tại bộ tứ có tổng bằng target | `nums = [1, 2, 3, 4, 5]`, `target = 50` | `false` |
| 3 | Trường hợp biên có ít hơn 4 phần tử | `nums = [5, 5, 5]`, `target = 15` | `false` |
| 4 | Mảng chứa số âm và phần tử trùng lặp | `nums = [-5, -1, 0, 2, 2, -3, 4]`, `target = -4` | `true` (ví dụ `[-5, -3, 0, 4]`, tổng = `-4`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
