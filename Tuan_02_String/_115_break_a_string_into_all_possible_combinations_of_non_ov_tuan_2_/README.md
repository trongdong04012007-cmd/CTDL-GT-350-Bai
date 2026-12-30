# Bài 115: Break a string into all possible combinations of non-overlapping substrings (Phân hoạch chuỗi thành tất cả các tổ hợp chuỗi con không chồng chéo)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_115_break_a_string_into_all_possible_combinations_of_non_ov_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $N$. Hãy tìm tất cả các cách chia chuỗi `s` thành các chuỗi con liên tiếp **không chồng chéo** (khi ghép lại theo đúng thứ tự sẽ thu được chuỗi `s` ban đầu).

- **Input:** Chuỗi `s`.
- **Output:** Danh sách các cách phân hoạch chuỗi `s`. Với chuỗi độ dài $N \ge 1$, có đúng $2^{N-1}$ cách chia (tương ứng với việc chọn hoặc không chọn vết cắt tại $N - 1$ vị trí giữa các ký tự). Nếu `s` rỗng, trả về danh sách rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán phân hoạch toàn phần được giải quyết hiệu quả bằng **Đệ quy quay lui (Backtracking)**:
- Tại vị trí bắt đầu `start`, ta thử mọi độ dài cắt `len` từ `1` đến `N - start`.
- Lấy chuỗi con `s.substr(start, len)`, đưa vào danh sách tạm `current`, rồi đệ quy xử lý phần còn lại bắt đầu từ `start + len`.
- Sau khi nhánh đệ quy hoàn tất, thực hiện `current.pop_back()` để quay lui và thử độ dài cắt tiếp theo.
- Cấu trúc dữ liệu sử dụng: `std::vector<std::string>` cho cấu hình hiện tại và `std::vector<std::vector<std::string>>` cho tập kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi `s` rỗng, trả về danh sách kết quả rỗng ngay lập tức.
2. **Bước 2:** Khởi tạo mảng `current` rỗng và gọi `findCombinations(s, 0, current, result)`.
3. **Bước 3:** Trong hàm `findCombinations`:
   - Kiểm tra điều kiện dừng: nếu `start == s.size()`, đẩy bản sao của `current` vào `result` và `return`.
   - Duyệt `len` từ `1` đến `s.size() - start`:
     - Thêm `s.substr(start, len)` vào cuối `current`.
     - Gọi đệ quy `findCombinations(s, start + len, current, result)`.
     - Xóa phần tử cuối khỏi `current` để khôi phục trạng thái trước khi thử `len` kế tiếp.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot 2^N)$ — có $2^{N-1}$ cách phân hoạch, mỗi cách phân hoạch có tổng độ dài các chuỗi con là $N$ cần được trích xuất và sao chép.
- **Độ phức tạp không gian:** $O(N \cdot 2^N)$ để lưu toàn bộ $2^{N-1}$ kết quả đầu ra (ngăn xếp đệ quy và danh sách `current` tiêu tốn $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản độ dài 3 | `"ABC"` | `[["A", "B", "C"], ["A", "BC"], ["AB", "C"], ["ABC"]]` |
| 2 | Chuỗi 1 ký tự | `"Z"` | `[["Z"]]` |
| 3 | Chuỗi rỗng và chuỗi có ký tự trùng lặp | `""` và `"AA"` | `[]` và `[["A", "A"], ["AA"]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
