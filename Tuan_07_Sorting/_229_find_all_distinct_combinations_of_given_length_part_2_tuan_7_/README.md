# Bài 229: Find all distinct combinations of given length — Part 2 (Tìm tất cả tổ hợp phân biệt có độ dài cho trước — Phần 2)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_229_find_all_distinct_combinations_of_given_length_part_2_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử (có thể chưa sắp xếp và chứa giá trị trùng lặp) cùng một số nguyên không âm `k`. Hãy tìm và trả về **tất cả các tổ hợp phân biệt** có đúng `k` phần tử (mỗi phần tử tại một chỉ số chỉ được chọn tối đa một lần, không sinh ra các tổ hợp trùng lặp về giá trị).

- **Đầu vào (Input):** Mảng số nguyên `arr` và độ dài tổ hợp `k`.
- **Đầu ra (Output):** Danh sách tất cả các tổ hợp phân biệt độ dài `k`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tư duy giải thuật (Sắp xếp + Đệ quy Chọn / Bỏ qua theo mô hình 0/1 Knapsack — Part 2):**
  - Khác với Part 1 (dùng vòng lặp `for` chọn phần tử tiếp theo), **Part 2** tiếp cận theo cây quyết định nhị phân **Include / Exclude** (chọn hoặc không chọn phần tử tại vị trí `idx`).
  - Trước tiên, **sắp xếp mảng `arr` tăng dần** để các giá trị giống nhau nằm liên tiếp nhau.
  - Ở nhánh **Include**: thêm `arr[idx]` vào tổ hợp hiện tại và đệ quy sang `idx + 1` với `k - 1`.
  - Ở nhánh **Exclude**: bỏ qua `arr[idx]` và **nhảy qua toàn bộ các phần tử trùng lặp liền kề** (`while (idx + 1 < n && arr[idx] == arr[idx + 1]) ++idx;`) trước khi gọi đệ quy sang `idx + 1` với `k`. Nhờ bước sắp xếp và nhảy trùng này, mọi tổ hợp sinh ra đều đảm bảo **duy nhất** mà không cần tốn thêm bộ nhớ cho `std::set`.
  - Cắt tỉa nhánh vô nghiệm nếu số phần tử còn lại nhỏ hơn `k` (`n - idx < k`).
- **Cấu trúc dữ liệu:** `std::vector<int>` cho tổ hợp đang xét và `std::vector<std::vector<int>>` lưu toàn bộ kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `k < 0` hoặc `k > arr.size()`, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp mảng `arr` tăng dần bằng `std::sort`.
3. **Bước 3:** Gọi hàm đệ quy `findCombinationsHelper(arr, 0, k, current, result)`:
   - Nếu `k == 0`: thêm `current` vào `result` và quay lui.
   - Nếu `idx >= n` hoặc `n - idx < k`: quay lui ngay.
   - **Nhánh chọn (`Include`):** đưa `arr[idx]` vào `current`, gọi đệ quy với `(idx + 1, k - 1)`, sau đó `pop_back()` để trả trạng thái.
   - **Nhánh bỏ qua (`Exclude`):** tăng `idx` qua hết các phần tử bằng `arr[idx]`, rồi gọi đệ quy với `(idx + 1, k)`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log n + C(n, k) \cdot k)$ trong trường hợp xấu nhất khi các phần tử phân biệt — Sắp xếp mất $O(n \log n)$ và sinh tối đa $\binom{n}{k}$ tổ hợp, mỗi tổ hợp có độ dài `k`.
- **Độ phức tạp không gian:** $O(k)$ cho ngăn xếp đệ quy và mảng tạm `current` (chưa tính bộ nhớ lưu danh sách kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có phần tử trùng lặp | `arr = [1, 2, 1]`, `k = 2` | `[[1, 1], [1, 2]]` |
| 2 | Mảng có các phần tử phân biệt chưa sắp xếp | `arr = [4, 1, 3, 2]`, `k = 2` | `[[1, 2], [1, 3], [1, 4], [2, 3], [2, 4], [3, 4]]` |
| 3 | Trường hợp biên (`k = 0` và `k > n`) | `arr = [2, 2, 2]`, `k = 0` và `k = 5` | `[[]]` và `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
