# Bài 108: In-place remove all adjacent duplicates from the given string (Loại bỏ tại chỗ các ký tự trùng lặp liền kề)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_108_in_place_remove_all_adjacent_duplicates_from_the_given_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy thực hiện **tại chỗ (in-place)** việc loại bỏ tất cả các ký tự trùng lặp đứng liền kề nhau — tức là với mỗi đoạn các ký tự giống nhau liên tiếp, chỉ giữ lại đúng một ký tự đại diện.
- **Đầu vào:** Chuỗi `s` (truyền tham chiếu để chỉnh sửa trực tiếp).
- **Đầu ra:** Chuỗi `s` sau khi đã loại bỏ các ký tự trùng lặp liền kề.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Kỹ thuật hai con trỏ (Read/Write Pointers):** Dùng một con trỏ đọc `i` duyệt từ đầu đến cuối chuỗi và một con trỏ ghi `writeIdx` đánh dấu độ dài phần kết quả hợp lệ ở đầu chuỗi.
- Lưu ký tự hợp lệ gần nhất vào biến `prev` (hoặc so sánh với `s[writeIdx - 1]`). Chỉ khi `s[i]` khác ký tự vừa giữ lại, ta mới ghi `s[i]` vào vị trí `writeIdx` và tăng `writeIdx`. Cuối cùng dùng `s.resize(writeIdx)` để cắt phần dư mà không cần cấp phát chuỗi mới.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra trường hợp biên: nếu `s.length() <= 1`, trả về ngay vì không có ký tự trùng liền kề.
2. **Bước 2:** Khởi tạo `writeIdx = 0` và `prev = '\0'`.
3. **Bước 3:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Nếu `writeIdx == 0` hoặc `s[i] != prev`: ghi `s[writeIdx] = s[i]`, cập nhật `prev = s[i]`, và tăng `writeIdx`.
   - Ngược lại (`s[i] == prev`), bỏ qua ký tự trùng lặp.
4. **Bước 4:** Gọi `s.resize(writeIdx)` để thu gọn kích thước chuỗi về đúng độ dài kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi, do mỗi ký tự được duyệt đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (thực hiện hoàn toàn tại chỗ trên chuỗi gốc).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều nhóm ký tự trùng liền kề | `"AABBBCDDD"` | `"ABCD"` |
| 2 | Toàn bộ chuỗi là một ký tự lặp | `"AAAA"` | `"A"` |
| 3 | Không có ký tự trùng liền kề | `"ABCDE"` | `"ABCDE"` |
| 4 | Chuỗi rỗng (trường hợp biên) | `""` | `""` |
| 5 | Ký tự lặp xuất hiện lại ở đoạn sau | `"aabbccaa"` | `"abca"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
