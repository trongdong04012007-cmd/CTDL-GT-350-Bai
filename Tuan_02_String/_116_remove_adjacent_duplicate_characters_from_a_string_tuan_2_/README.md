# Bài 116: Remove adjacent duplicate characters from a string (Xóa các ký tự trùng lặp liền kề khỏi chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_116_remove_adjacent_duplicate_characters_from_a_string_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy xóa bỏ các ký tự trùng lặp nằm liền kề nhau sao cho mỗi đoạn các ký tự giống nhau liên tiếp chỉ giữ lại đúng một ký tự đại diện. Các ký tự giống nhau nhưng không đứng kề nhau vẫn được giữ nguyên.

- **Input:** Chuỗi `s` ban đầu.
- **Output:** Chuỗi sau khi rút gọn các ký tự trùng lặp liên tiếp.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng kỹ thuật **Hai con trỏ tại chỗ (In-place Two Pointers)** trên chính mảng ký tự của `std::string`:
- Con trỏ ghi `writeIdx` đại diện cho độ dài phần chuỗi kết quả hợp lệ đã xây dựng tính đến thời điểm hiện tại.
- Con trỏ đọc `readIdx` duyệt từ đầu đến cuối chuỗi. Nếu ký tự `s[readIdx]` khác với ký tự cuối cùng vừa ghi (`s[writeIdx - 1]`), ta ghi `s[readIdx]` vào vị trí `writeIdx` và tăng `writeIdx`. Nếu giống thì bỏ qua.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu độ dài chuỗi `n <= 1`, trả về nguyên vẹn chuỗi `s`.
2. **Bước 2:** Khởi tạo `writeIdx = 1` (ký tự đầu tiên `s[0]` luôn được giữ lại).
3. **Bước 3:** Duyệt `readIdx` từ `1` đến `n - 1`:
   - Nếu `s[readIdx] != s[writeIdx - 1]`, gán `s[writeIdx] = s[readIdx]` và tăng `writeIdx` lên 1.
4. **Bước 4:** Thu gọn chuỗi bằng `s.resize(writeIdx)` và trả về `s`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là độ dài chuỗi, do chỉ duyệt qua chuỗi đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ nhờ xử lý trực tiếp tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều nhóm ký tự trùng lặp liên tiếp | `"AABBBCDDD"` | `"ABCD"` |
| 2 | Chuỗi rỗng và chuỗi toàn ký tự giống nhau | `""` và `"ZZZZZZ"` | `""` và `"Z"` |
| 3 | Ký tự trùng nhưng không liền kề và chuỗi không trùng | `"ABBCCBA"` và `"ABCDEF"` | `"ABCBA"` và `"ABCDEF"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
