# Bài #072: Determine if two strings are anagram or not (Kiểm tra hai chuỗi có phải là hoán vị chữ cái của nhau hay không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_072_determine_if_two_strings_are_anagram_or_not_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi ký tự `s1` và `s2`. Hãy xác định xem `s1` và `s2` có phải là **anagram** (đảo chữ / hoán vị ký tự) của nhau hay không. Hai chuỗi là anagram của nhau nếu chúng chứa cùng tập hợp các ký tự với số lần xuất hiện của mỗi ký tự là hoàn toàn giống nhau (chỉ khác thứ tự sắp xếp).
- **Input:** Hai chuỗi `s1` và `s2`.
- **Output:** Giá trị boolean (`true` nếu là anagram, `false` nếu không).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Điều kiện cần là hai chuỗi phải có độ dài bằng nhau (`s1.size() == s2.size()`).
- Sử dụng một **mảng đếm tần suất kích thước cố định** `freq[256]` (tương ứng bảng mã byte $0..255$).
- Với mỗi vị trí $i$, tăng bộ đếm cho `s1[i]` và giảm bộ đếm cho `s2[i]`. Ép kiểu sang `unsigned char` khi truy cập mảng để tránh chỉ số âm nếu chuỗi có ký tự ngoài ASCII chuẩn.
- Nếu hai chuỗi là anagram, mọi phần tử trong `freq` sau vòng lặp đều phải bằng $0$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** So sánh độ dài của `s1` và `s2`. Nếu khác nhau, trả về `false` ngay lập tức.
2. **Bước 2:** Khởi tạo mảng nguyên `freq[256]` với tất cả phần tử bằng `0`.
3. **Bước 3:** Duyệt chỉ số `i` từ `0` đến `s1.size() - 1`:
   - Tăng `freq[(unsigned char)s1[i]]` lên 1.
   - Giảm `freq[(unsigned char)s2[i]]` đi 1.
4. **Bước 4:** Duyệt toàn bộ mảng `freq` (256 phần tử). Nếu tồn tại phần tử khác `0`, trả về `false`.
5. **Bước 5:** Nếu tất cả đều bằng `0`, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là độ dài của chuỗi (chỉ duyệt tuyến tính một lần qua chuỗi và 256 phần tử cố định).
- **Độ phức tạp không gian:** $O(1)$, vì mảng `freq` có kích thước cố định 256 phần tử không phụ thuộc vào độ dài chuỗi đầu vào.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (anagram hợp lệ) | `s1 = "silent"`, `s2 = "listen"` | `true` |
| 2 | Trường hợp biên (hai chuỗi rỗng) | `s1 = ""`, `s2 = ""` | `true` |
| 3 | Cùng độ dài nhưng khác ký tự | `s1 = "hello"`, `s2 = "world"` | `false` |
| 4 | Ký tự lặp lại khớp tần suất | `s1 = "aab"`, `s2 = "aba"` | `true` |
| 5 | Ký tự lặp lại lệch tần suất | `s1 = "aab"`, `s2 = "abb"` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
