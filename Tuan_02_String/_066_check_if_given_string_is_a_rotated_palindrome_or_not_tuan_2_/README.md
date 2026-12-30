# Bài 066: Check if given string is a rotated palindrome or not (Kiểm tra chuỗi có phải là phép xoay của chuỗi đối xứng không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_066_check_if_given_string_is_a_rotated_palindrome_or_not_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $n$. Hãy kiểm tra xem `s` có thể thu được bằng cách xoay vòng (circular rotation) một chuỗi đối xứng (palindrome) nào đó hay không — nói cách khác, tồn tại ít nhất một phép xoay vòng của `s` tạo thành một palindrome.

**Đầu vào (Input):** Chuỗi ký tự `s` (độ dài $n \ge 0$).  
**Đầu ra (Output):** `true` nếu tồn tại một phép xoay vòng của `s` là palindrome, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Nhận xét then chốt:** Nếu nhân đôi chuỗi `s` thành `doubled = s + s` (độ dài $2n$), thì **mọi phép xoay vòng** của `s` đều là một chuỗi con liên tiếp độ dài $n$ trong `doubled`.
- Do đó, `s` là một rotated palindrome khi và chỉ khi `doubled` chứa ít nhất một chuỗi con đối xứng có độ dài **đúng bằng $n$**.
- Thay vì kiểm tra từng phép xoay mất $O(n^2)$, ta áp dụng **thuật toán Manacher** trên `doubled` để tìm bán kính đối xứng lớn nhất tại mọi tâm trong thời gian tuyến tính $O(n)$.
- **Lưu ý tính chẵn lẻ:** Khi chèn ký tự phân tách `#` vào giữa các ký tự, giá trị `p[i]` tại tâm `i` chính là độ dài chuỗi đối xứng gốc trong `doubled`. Nếu `p[i] >= n` và `p[i]` cùng tính chẵn lẻ với $n$ (tức là có thể thu gọn hai đầu đối xứng nhau về đúng độ dài $n$), ta kết luận ngay `true`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Xử lý biên):** Nếu độ dài $n \le 1$, trả về `true` ngay lập tức.
2. **Bước 2 (Nhân đôi và chuẩn hóa chuỗi):** Tạo `doubled = s + s`, sau đó biến đổi thành chuỗi `t` dạng `"^#c0#c1#...#$"` (có ký tự lính canh `^` và `$` ở hai đầu để tránh kiểm tra tràn mảng).
3. **Bước 3 (Chạy thuật toán Manacher):** Duyệt `i` từ `1` đến `t.size() - 2`:
   - Tận dụng tính đối xứng quanh `center` nếu `i < right`: `p[i] = min(right - i, p[2 * center - i])`.
   - Tiếp tục mở rộng `p[i]` khi `t[i + p[i] + 1] == t[i - p[i] - 1]`.
   - Cập nhật `center` và `right` nếu `i + p[i] > right`.
4. **Bước 4 (Kiểm tra điều kiện kết thúc):** Ngay khi có `p[i] >= n` và `p[i] % 2 == n % 2`, trả về `true`. Nếu duyệt hết vòng lặp không thỏa mãn, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$. Thuật toán Manacher chỉ mở rộng biên phải `right` tối đa $4n$ lần nên toàn bộ vòng lặp chạy tuyến tính theo độ dài $n$.
- **Độ phức tạp không gian:** $O(n)$ để lưu chuỗi nhân đôi `doubled`, chuỗi biến đổi `t` và mảng bán kính `p` (kích thước xấp xỉ $4n$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Xoay của palindrome độ dài lẻ (`ABCDCBA`) | `"CBAABCD"` | `true` |
| 2 | Chuỗi không có phép xoay đối xứng | `"BAABCA"` | `false` |
| 3 | Chuỗi rỗng và chuỗi 1 ký tự | `""`, `"z"` | `true`, `true` |
| 4 | Chuỗi độ dài chẵn tránh nhầm palindrome lẻ `"aba"` trong `"abab"` | `"ab"` | `false` |
| 5 | Xoay của palindrome độ dài chẵn (`"baaaab"`) | `"aaabba"` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
