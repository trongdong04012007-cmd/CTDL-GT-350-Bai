# Bài 032: Reverse every consecutive m elements of the given subarray (Đảo ngược mỗi nhóm m phần tử liên tiếp trong mảng con cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_032_reverse_every_consecutive_m_elements_of_the_given_subar_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr`, hai chỉ số giới hạn mảng con `[beg, end]` (chỉ số từ 0, bao gồm cả hai đầu) và một số nguyên dương `m`. Hãy đảo ngược tại chỗ mọi nhóm gồm đúng `m` phần tử liên tiếp nằm trong đoạn `[beg, end]`. Nếu phần cuối của đoạn `[beg, end]` còn dư ít hơn `m` phần tử thì giữ nguyên thứ tự phần dư đó.

- **Đầu vào:** Mảng `arr`, các chỉ số `beg`, `end` và kích thước nhóm `m`.
- **Đầu ra:** Mảng `arr` được cập nhật tại chỗ sau khi đảo ngược từng cụm `m` phần tử liên tiếp trong đoạn `[beg, end]`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Chia đoạn `[beg, end]` thành các khối liên tiếp có độ dài `m` bắt đầu từ `beg`: `[beg, beg + m - 1]`, `[beg + m, beg + 2m - 1]`, ...
- Với mỗi khối nằm trọn trong `[beg, end]` (tức `i + m - 1 <= end`), dùng hai con trỏ từ hai đầu khối hoán đổi đối xứng để đảo ngược đoạn đó tại chỗ.
- Kiểm tra chặt điều kiện biên (`m <= 1`, `beg > end`, `m > end - beg + 1`, hoặc mảng rỗng) để hàm luôn an toàn.
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::vector<int>` với hai con trỏ chỉ số.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu mảng rỗng hoặc `m <= 1`, kết thúc ngay.
2. **Bước 2:** Chuẩn hóa biên `[leftBound, rightBound]` vào phạm vi hợp lệ `[0, n - 1]`. Nếu `leftBound >= rightBound` hoặc `m > rightBound - leftBound + 1`, kết thúc ngay.
3. **Bước 3:** Cho chỉ số `i` chạy từ `leftBound` đến `rightBound`, mỗi lần nhảy `m` đơn vị (`i += m`):
   - Kiểm tra nếu `i + m - 1 <= rightBound` thì gọi hàm đảo ngược đoạn `[i, i + m - 1]`.
4. **Bước 4:** Hàm đảo ngược đoạn `[left, right]` lặp khi `left < right`: hoán đổi `arr[left]` và `arr[right]`, tăng `left` và giảm `right`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ (chính xác là $O(\text{end} - \text{beg} + 1)$) — Mỗi phần tử trong mảng con `[beg, end]` được hoán đổi tối đa một lần.
- **Độ phức tạp không gian:** $O(1)$ — Đảo ngược hoàn toàn tại chỗ, chỉ dùng thêm các biến chỉ số.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng con có phần dư cuối ít hơn `m` phần tử | `arr = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]`, `beg = 1`, `end = 8`, `m = 3` | `[1, 4, 3, 2, 7, 6, 5, 8, 9, 10]` |
| 2 | Độ dài đoạn con chia hết cho `m` | `arr = [1, 2, 3, 4, 5, 6, 7, 8]`, `beg = 0`, `end = 7`, `m = 4` | `[4, 3, 2, 1, 8, 7, 6, 5]` |
| 3 | Trường hợp biên (`m > end - beg + 1`) | `arr = [10, 20, 30, 40]`, `beg = 1`, `end = 2`, `m = 5` | `[10, 20, 30, 40]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
