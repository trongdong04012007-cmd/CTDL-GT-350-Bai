# Bài 225: Print all quadruplets with given sum | 4-sum problem extended (In tất cả các bộ tứ có tổng cho trước | Bài toán 4-sum mở rộng)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_225_print_all_quadruplets_with_given_sum_4_sum_problem_exte_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa phần tử trùng lặp và số âm) và một số nguyên `target`. Hãy tìm và liệt kê **tất cả các bộ 4 phần tử phân biệt** (không trùng lặp giữa các bộ kết quả) ở 4 vị trí khác nhau trong mảng sao cho tổng của chúng bằng `target`.

- **Đầu vào (Input):** Mảng số nguyên `nums` và tổng mục tiêu `target`.
- **Đầu ra (Output):** Danh sách các bộ tứ `[a, b, c, d]` duy nhất (được sắp xếp tăng dần trong mỗi bộ và theo thứ tự từ điển) có `a + b + c + d = target`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Sắp xếp + Hai con trỏ + Khử trùng lặp):**
  - Để tránh sinh ra các bộ tứ giống hệt nhau mà không cần dùng thêm bảng băm/tập hợp (`std::set`), ta sắp xếp `nums` tăng dần trước.
  - Khi các phần tử bằng nhau đứng cạnh nhau, tại mỗi vị trí chọn (`i`, `j`, `left`, `right`), ta chỉ xét giá trị đầu tiên và bỏ qua các phần tử trùng lặp liền kề.
  - Hai phần tử đầu cố định bằng 2 vòng lặp (`i`, `j`), 2 phần tử còn lại tìm bằng kỹ thuật hai con trỏ (`left = j + 1`, `right = n - 1`).
  - Áp dụng cắt tỉa cận trên/cận dưới bằng `long long` để bỏ qua các nhánh không thể đạt `target`.
- **Cấu trúc dữ liệu:** `std::vector<std::vector<int>>` để lưu danh sách các bộ tứ hợp lệ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums.size() < 4`, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `nums` tăng dần.
3. **Bước 3:** Duyệt `i` từ `0` đến `n - 4`:
   - Nếu `i > 0` và `nums[i] == nums[i - 1]` thì bỏ qua để tránh bộ tứ trùng lặp.
   - Kiểm tra cận nhỏ nhất và lớn nhất cho `nums[i]` để cắt tỉa sớm.
4. **Bước 4:** Duyệt `j` từ `i + 1` đến `n - 3`:
   - Nếu `j > i + 1` và `nums[j] == nums[j - 1]` thì bỏ qua.
   - Kiểm tra cận nhỏ nhất và lớn nhất cho cặp `(nums[i], nums[j])`.
5. **Bước 5:** Đặt `left = j + 1`, `right = n - 1`. Khi `left < right`:
   - Tính `sum = nums[i] + nums[j] + nums[left] + nums[right]`.
   - Nếu `sum == target`: thêm `{nums[i], nums[j], nums[left], nums[right]}` vào kết quả, sau đó đẩy `left` qua tất cả phần tử bằng `nums[left]` và kéo `right` qua tất cả phần tử bằng `nums[right]`.
   - Nếu `sum < target`: tăng `left`.
   - Nếu `sum > target`: giảm `right`.
6. **Bước 6:** Trả về danh sách các bộ tứ tìm được.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^3)$ — Sắp xếp mất $O(n \log n)$, hai vòng lặp `i`, `j` kết hợp hai con trỏ chạy trong $O(n^3)$.
- **Độ phức tạp không gian:** $O(n)$ (cho bản sao mảng đầu vào nếu không sửa trực tiếp) và $O(k)$ cho không gian lưu `k` bộ tứ kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có số âm, dương và số 0 lặp lại | `nums = [1, 0, -1, 0, -2, 2]`, `target = 0` | `[[-2, -1, 1, 2], [-2, 0, 0, 2], [-1, 0, 0, 1]]` |
| 2 | Mảng gồm toàn phần tử giống nhau | `nums = [2, 2, 2, 2, 2]`, `target = 8` | `[[2, 2, 2, 2]]` |
| 3 | Không có bộ tứ nào đạt tổng target | `nums = [1, 2, 3, 4]`, `target = 20` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
