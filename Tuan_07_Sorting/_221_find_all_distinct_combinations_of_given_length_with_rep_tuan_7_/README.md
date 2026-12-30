# Bài 221: Find all distinct combinations of given length with repetition allowed (Tìm tất cả tổ hợp phân biệt có độ dài cho trước cho phép lặp lại)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_221_find_all_distinct_combinations_of_given_length_with_rep_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chứa giá trị trùng lặp) và một số nguyên không âm `k`. Hãy tìm tất cả các tổ hợp phân biệt có độ dài `k` với quy tắc **cho phép lặp lại phần tử** (mỗi giá trị có thể xuất hiện nhiều lần trong cùng một tổ hợp, và các tổ hợp chỉ khác thứ tự như `[1, 2]` và `[2, 1]` được xem là giống nhau).

**Đầu vào (Input):** Mảng số nguyên `nums` và độ dài `k`.  
**Đầu ra (Output):** Danh sách tất cả các tổ hợp có lặp độ dài `k` theo thứ tự không giảm.

## 2. Ý tưởng & Cấu trúc dữ liệu
Do mỗi giá trị trong mảng được phép chọn lặp lại nhiều lần, việc một giá trị xuất hiện nhiều lần trong mảng đầu vào không tạo thêm lựa chọn mới mà chỉ dễ gây sinh tổ hợp trùng:
- Ta **sắp xếp mảng (`std::sort`)** rồi **loại bỏ phần tử trùng (`std::unique`)** để thu được tập các giá trị duy nhất `uniqueNums` (kích thước `u`).
- Sau đó dùng **Quay lui (Backtracking)**: ở mỗi bước, khi chọn phần tử tại chỉ số `i`, ta gọi đệ quy với chỉ số bắt đầu vẫn là `i` (thay vì `i + 1`) để cho phép chọn lại chính phần tử đó, đồng thời vẫn đảm bảo dãy sinh ra luôn không giảm nhằm tránh trùng hoán vị.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra trường hợp biên: nếu `k < 0` trả về `[]`; nếu `k == 0` trả về `[[]]`; nếu `nums` rỗng và `k > 0` trả về `[]`.
2. **Bước 2:** Sắp xếp `nums` tăng dần bằng `std::sort`, sau đó dùng `std::unique` + `erase` để giữ lại các giá trị phân biệt `uniqueNums`.
3. **Bước 3:** Gọi hàm đệ quy `backtrackWithRepetition(uniqueNums, k, start=0, current, result)`:
   - Nếu `current.size() == k`, lưu `current` vào `result` và quay lui.
   - Duyệt `i` từ `start` đến `uniqueNums.size() - 1`:
     - Đưa `uniqueNums[i]` vào `current`.
     - Gọi đệ quy với `start = i` (cho phép chọn lặp lại `uniqueNums[i]`).
     - Pop `uniqueNums[i]` khỏi `current`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left(n \log n + k \cdot \binom{u + k - 1}{k}\right)$, với $u \le n$ là số giá trị phân biệt trong mảng. Tổng số tổ hợp có lặp độ dài $k$ từ $u$ giá trị là $\binom{u + k - 1}{k}$.
- **Độ phức tạp không gian:** $O(k)$ cho ngăn xếp đệ quy và mảng tạm `current` (không tính danh sách kết quả).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng cơ bản gồm 3 phần tử phân biệt | `nums = [1, 2, 3], k = 2` | `[[1, 1], [1, 2], [1, 3], [2, 2], [2, 3], [3, 3]]` |
| 2 | Mảng có phần tử trùng lặp và `k > n` | `nums = [1, 2, 1], k = 3` | `[[1, 1, 1], [1, 1, 2], [1, 2, 2], [2, 2, 2]]` |
| 3 | Trường hợp biên mảng rỗng | `nums = [], k = 2` | `[]` |
| 4 | Trường hợp biên `k = 0` | `nums = [5, 6], k = 0` | `[[]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
