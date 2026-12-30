# Bài 087: Find the longest substring of given string containing all distinct characters (Tìm chuỗi con dài nhất có tất cả các ký tự phân biệt)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_087_find_the_longest_substring_of_given_string_containing_a_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy tìm chuỗi con (substring) liên tiếp dài nhất của `s` sao cho không có bất kỳ ký tự nào xuất hiện quá một lần trong chuỗi con đó (tất cả ký tự đều phân biệt).

- **Đầu vào (Input):** Chuỗi `s`.
- **Đầu ra (Output):** Chuỗi con liên tiếp dài nhất chỉ chứa các ký tự phân biệt (nếu có nhiều kết quả cùng độ dài cực đại, trả về kết quả xuất hiện đầu tiên).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Dùng **cửa sổ trượt (Sliding Window)** kết hợp lưu vị trí xuất hiện gần nhất của mỗi ký tự. Khi con trỏ phải `right` gặp ký tự `ch` đã từng xuất hiện tại vị trí `lastSeen[ch] >= left` (nằm trong cửa sổ `[left, right - 1]`), ta nhảy thẳng con trỏ `left` tới `lastSeen[ch] + 1` thay vì dịch từng bước.
- **Cấu trúc dữ liệu:** Mảng `std::vector<int> lastSeen(256, -1)` ánh xạ trực tiếp mã ASCII sang chỉ số gần nhất của ký tự đó trong $O(1)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi `s` rỗng, trả về `""`.
2. **Bước 2:** Khởi tạo mảng `lastSeen(256, -1)`, `left = 0`, `bestStart = 0`, `bestLen = 0`.
3. **Bước 3:** Duyệt `right` từ `0` đến `n - 1`:
   - Lấy ký tự `ch = s[right]`.
   - Nếu `lastSeen[ch] >= left`, cập nhật `left = lastSeen[ch] + 1` để loại bỏ lần xuất hiện trùng lặp trước đó khỏi cửa sổ.
   - Cập nhật `lastSeen[ch] = right`.
   - Tính `currentLen = right - left + 1`. Nếu `currentLen > bestLen`, cập nhật `bestLen = currentLen` và `bestStart = left`.
4. **Bước 4:** Trả về `s.substr(bestStart, bestLen)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi `s`, do chỉ số `right` duyệt đúng một lượt và mọi thao tác tra cứu `lastSeen` đều tốn $O(1)$.
- **Độ phức tạp không gian:** $O(|\Sigma|) = O(1)$ không gian phụ với bảng ký tự ASCII 256 phần tử.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản có các ký tự lặp xen kẽ | `"abbcdafeegh"` | `"bcdafe"` |
| 2 | Biên: chuỗi rỗng và chuỗi lặp cùng 1 ký tự | `""` và `"aaaaa"` | `""` và `"a"` |
| 3 | Chuỗi có nhiều đoạn dài bằng nhau (lấy đoạn đầu tiên) | `"findlongestsubstring"` | `"dlongest"` |
| 4 | Chuỗi mà toàn bộ ký tự đã phân biệt | `"abcdef"` | `"abcdef"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
