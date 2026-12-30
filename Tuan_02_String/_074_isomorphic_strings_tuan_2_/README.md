# Bài #074: Isomorphic Strings (Kiểm tra hai chuỗi đẳng cấu)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_074_isomorphic_strings_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi ký tự `s1` và `s2`. Hai chuỗi được gọi là **đẳng cấu (isomorphic)** nếu có thể thay thế các ký tự trong `s1` để thu được `s2` sao cho phép ánh xạ giữa các ký tự là **ánh xạ 1-1 (song ánh)**:
- Mọi lần xuất hiện của cùng một ký tự trong `s1` phải ánh xạ sang cùng một ký tự trong `s2`.
- Không có hai ký tự khác nhau nào trong `s1` cùng ánh xạ tới một ký tự trong `s2`.
- **Input:** Hai chuỗi `s1` và `s2`.
- **Output:** Giá trị boolean (`true` nếu đẳng cấu, `false` nếu không).

## 2. Ý tưởng & Cấu trúc dữ liệu
Để đảm bảo tính song ánh (hai chiều), ta sử dụng **hai mảng ánh xạ kích thước cố định 256**:
- `map1To2[c1]`: lưu mã ký tự ở `s2` mà ký tự `c1` ở `s1` ánh xạ tới (khởi tạo `-1` nghĩa là chưa ánh xạ).
- `map2To1[c2]`: lưu mã ký tự ở `s1` đã ánh xạ tới ký tự `c2` ở `s2` (khởi tạo `-1`).
Khi duyệt qua từng cặp `(s1[i], s2[i])`, nếu một trong hai đã có ánh xạ trước đó thì bắt buộc cặp ánh xạ phải khớp chính xác theo cả hai chiều.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `s1.size() != s2.size()`, trả về `false`.
2. **Bước 2:** Khởi tạo hai mảng `map1To2[256]` và `map2To1[256]` với giá trị `-1` bằng `std::fill_n`.
3. **Bước 3:** Duyệt `i` từ `0` đến `s1.size() - 1`, lấy `c1 = (unsigned char)s1[i]` và `c2 = (unsigned char)s2[i]`:
   - Nếu cả `map1To2[c1] == -1` và `map2To1[c2] == -1`: gán `map1To2[c1] = c2` và `map2To1[c2] = c1`.
   - Ngược lại, nếu `map1To2[c1] != c2` hoặc `map2To1[c2] != c1`: trả về `false`.
4. **Bước 4:** Kết thúc vòng lặp mà không có xung đột, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là độ dài của chuỗi, do chỉ cần duyệt một lần qua từng cặp ký tự.
- **Độ phức tạp không gian:** $O(1)$, vì chỉ sử dụng hai mảng kích thước cố định 256 phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (đẳng cấu, ánh xạ chính nó) | `s1 = "ACAB"`, `s2 = "XCXY"` | `true` |
| 2 | Một ký tự ánh xạ tới hai ký tự khác nhau | `s1 = "foo"`, `s2 = "bar"` | `false` |
| 3 | Hai ký tự khác nhau ánh xạ tới cùng một ký tự | `s1 = "ab"`, `s2 = "aa"` | `false` |
| 4 | Trường hợp biên (hai chuỗi rỗng) | `s1 = ""`, `s2 = ""` | `true` |
| 5 | Chuỗi dài hơn đẳng cấu hợp lệ | `s1 = "paper"`, `s2 = "title"` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
