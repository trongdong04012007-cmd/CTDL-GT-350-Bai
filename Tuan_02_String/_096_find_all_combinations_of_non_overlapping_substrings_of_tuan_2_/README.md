# Bài 096: Find all combinations of non-overlapping substrings of a string (Tìm tất cả tổ hợp các chuỗi con không giao nhau của một chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_096_find_all_combinations_of_non_overlapping_substrings_of_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự $S$ có độ dài $N$. Hãy tìm tất cả các cách phân hoạch (tổ hợp) chuỗi $S$ thành các chuỗi con liên tiếp không giao nhau sao cho khi ghép lại theo đúng thứ tự thì thu được chuỗi $S$ ban đầu.
- **Input:** Chuỗi ký tự `s`.
- **Output:** Danh sách các tổ hợp chuỗi con (với $N \ge 1$, có đúng $2^{N-1}$ tổ hợp; nếu chuỗi rỗng trả về danh sách rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán tương đương với việc chọn các điểm cắt giữa $N - 1$ khoảng trống giữa các ký tự liên tiếp của chuỗi $S$. Ta áp dụng kỹ thuật **Quay lui (Backtracking)**:
- Tại chỉ số bắt đầu `start`, ta lần lượt cắt một tiền tố `s[start..end]` với `end` chạy từ `start` đến `N - 1`.
- Đưa chuỗi con vừa cắt vào danh sách hiện tại `current`, rồi đệ quy xử lý phần hậu tố còn lại từ `end + 1`.
- Khi `start == N`, ta đã phân hoạch trọn vẹn chuỗi và lưu lại kết quả.
- **Cấu trúc dữ liệu:** `std::vector<std::string>` lưu một tổ hợp đang xét và `std::vector<std::vector<std::string>>` lưu toàn bộ kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu chuỗi `s` rỗng thì trả về danh sách kết quả rỗng.
2. **Bước 2:** Khởi tạo `current` rỗng và gọi hàm đệ quy `partitionSubstrings(s, 0, current, result)`.
3. **Bước 3:** Trong hàm đệ quy:
   - Nếu `start == s.size()`, thêm bản sao của `current` vào `result` và trả về.
   - Duyệt `end` từ `start` đến `s.size() - 1`:
     - Trích xuất chuỗi con `s.substr(start, end - start + 1)` và đẩy vào `current`.
     - Gọi đệ quy cho vị trí `end + 1`.
     - Bỏ chuỗi con vừa thêm khỏi `current` (`pop_back()`) để thử độ dài tiếp theo.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot 2^N)$, vì có tổng cộng $2^{N-1}$ cách phân hoạch và mỗi cách phân hoạch chứa tổng độ dài ký tự là $N$ cần được sao chép vào kết quả.
- **Độ phức tạp không gian:** $O(N \cdot 2^N)$ để lưu tất cả các tổ hợp đầu ra; chiều sâu ngăn xếp đệ quy là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi 4 ký tự phân biệt | `"ABCD"` | `[A B C D], [A B CD], [A BC D], [A BCD], [AB C D], [AB CD], [ABC D], [ABCD]` |
| 2 | Chuỗi 1 ký tự | `"X"` | `[X]` |
| 3 | Chuỗi rỗng | `""` | `(empty)` |
| 4 | Chuỗi có ký tự trùng lặp | `"AAB"` | `[A A B], [A AB], [AA B], [AAB]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
