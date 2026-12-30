# Bài 080: Inplace remove all occurrences of ‘AB’ and ‘C’ from the string (Xóa tại chỗ tất cả các lần xuất hiện của 'AB' và 'C' khỏi chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_080_inplace_remove_all_occurrences_of_ab_and_c_from_the_str_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy xóa tại chỗ (in-place, không dùng chuỗi phụ) tất cả các lần xuất hiện của chuỗi con `"AB"` và ký tự `'C'` ra khỏi `s`. Lưu ý rằng sau khi xóa `'C'` hoặc `"AB"`, các ký tự còn lại ghép vào nhau có thể tạo thành cặp `"AB"` mới và cũng phải bị xóa tiếp cho đến khi không còn `'C'` hay `"AB"` nào trong chuỗi.

- **Đầu vào (Input):** Chuỗi `s` (truyền tham chiếu để chỉnh sửa trực tiếp).
- **Đầu ra (Output):** Chuỗi `s` sau khi đã xóa hết `'C'` và `"AB"`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Kỹ thuật hai con trỏ kết hợp mô phỏng ngăn xếp ngay trên chuỗi gốc (In-place Two Pointers):**
  - Con trỏ đọc `readIdx` duyệt từ trái sang phải.
  - Con trỏ ghi `writeIdx` đại diện cho đỉnh ngăn xếp ngay trên vùng đầu của chuỗi `s` (`s[0 .. writeIdx - 1]`).
  - Nhờ mô phỏng ngăn xếp tại chỗ, mọi cặp `"AB"` lồng nhau hoặc mới sinh ra sau khi bỏ `'C'` (ví dụ `"AABB"` hay `"ACB"`) đều được phát hiện và triệt tiêu chỉ trong **một lần duyệt duy nhất**.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Đặt `writeIdx = 0`.
2. **Bước 2 (Duyệt từng ký tự bằng `readIdx` từ `0` đến `s.size() - 1`):**
   - Nếu `s[readIdx] == 'C'`: bỏ qua, không ghi vào `writeIdx`.
   - Nếu `s[readIdx] == 'B'` và `writeIdx > 0` và `s[writeIdx - 1] == 'A'`: giảm `writeIdx` đi `1` để loại bỏ cặp `"AB"` vừa khớp.
   - Ngược lại: ghi `s[writeIdx++] = s[readIdx]`.
3. **Bước 3 (Cắt chuỗi):** Gọi `s.resize(writeIdx)` để giữ lại phần chuỗi kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$, với $N$ là độ dài chuỗi `s` (mỗi ký tự chỉ được đọc và ghi tối đa 1 lần).
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (thực hiện hoàn toàn tại chỗ trên chuỗi đầu vào).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản có cả `'C'` và `"AB"` | `"CBAABCAB"` | `"BA"` |
| 2 | Xóa dây chuyền tạo `"AB"` lồng nhau | `"AABBCCAB"` | `""` |
| 3 | Biên - chuỗi rỗng và 1 ký tự | `""`, `"C"`, `"A"` | `""`, `""`, `"A"` |
| 4 | Đặc biệt - chỉ có `'C'`, không có `"AB"` | `"CBBAA"` | `"BBAA"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
