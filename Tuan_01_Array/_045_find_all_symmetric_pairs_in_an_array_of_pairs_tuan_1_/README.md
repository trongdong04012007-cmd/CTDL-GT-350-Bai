# Bài 045: Find all Symmetric Pairs in an Array of Pairs (Tìm tất cả các cặp đối xứng trong mảng các cặp số)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_045_find_all_symmetric_pairs_in_an_array_of_pairs_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng gồm $n$ cặp số nguyên $(x, y)$. Hai cặp $(a, b)$ và $(c, d)$ được gọi là **đối xứng** nếu $a == d$ và $b == c$ (tức là tồn tại cả $(x, y)$ và $(y, x)$ trong mảng). Hãy tìm và liệt kê tất cả các cặp đối xứng trong mảng đã cho.

- **Input:** Danh sách các cặp số nguyên `std::pair<int, int>`.
- **Output:** Danh sách các cặp đối xứng `{ (x, y), (y, x) }` tìm được.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu dùng bảng băm chỉ lưu khóa `x -> y`, ta sẽ bị ghi đè khi có hai cặp chung phần tử đầu (như `(1, 2)` và `(1, 3)`). Để xử lý tổng quát kể cả trường hợp trùng khóa đầu hoặc cặp tự đối xứng `(a, a)`, ta sử dụng bảng băm đếm trực tiếp từng cặp nguyên `std::unordered_map<std::pair<int, int>, int, PairHash>`:
- Với mỗi cặp `cur = (x, y)` đang xét, ta tạo cặp đảo ngược `rev = (y, x)`.
- Nếu `rev` đã từng xuất hiện trước đó (`seenCount[rev] > 0`), ta ghép đôi thành công cặp đối xứng `(rev, cur)` và giảm bộ đếm `seenCount[rev]` đi `1` (ghép 1-1).
- Ngược lại, tăng `seenCount[cur]` lên `1` để chờ cặp đối xứng phía sau.
- **Cấu trúc dữ liệu:** `std::unordered_map` với hàm băm tùy chỉnh `PairHash` cho `std::pair<int, int>`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo bảng băm `seenCount` để đếm số lượng các cặp chưa được ghép đôi và mảng `result` rỗng.
2. **Bước 2:** Duyệt từng cặp `cur = (x, y)` trong mảng đầu vào:
   - Tạo cặp đảo ngược `rev = (y, x)`.
   - Kiểm tra `rev` trong `seenCount`:
     - Nếu `seenCount[rev] > 0`: thêm `(rev, cur)` vào `result` và giảm `seenCount[rev]` đi `1`.
     - Ngược lại: tăng `seenCount[cur]` lên `1`.
3. **Bước 3:** Trả về danh sách `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ trung bình với $n$ là số cặp đầu vào, do mỗi cặp chỉ tra cứu và cập nhật bảng băm trong thời gian $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(n)$ để lưu trữ các cặp chưa ghép trong bảng băm `seenCount` và danh sách kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản có nhiều cặp đối xứng | `[(3, 4), (1, 2), (5, 2), (7, 10), (4, 3), (2, 5)]` | `[{(3, 4) \| (4, 3)}, {(5, 2) \| (2, 5)}]` |
| 2 | Không có cặp đối xứng nào | `[(1, 2), (2, 3), (3, 4)]` | `[]` |
| 3 | Số âm, trùng phần tử đầu và cặp `(a, a)` | `[(-1, 5), (-1, 6), (0, 0), (5, -1), (0, 0), (7, 7)]` | `[{(-1, 5) \| (5, -1)}, {(0, 0) \| (0, 0)}]` |
| 4 | Trường hợp biên mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
