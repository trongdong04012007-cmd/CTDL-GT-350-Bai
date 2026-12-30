# Bài 068: Check if repeated subsequence is present in the string or not (Kiểm tra chuỗi có chứa dãy con lặp lại hay không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_068_check_if_repeated_subsequence_is_present_in_the_string_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy kiểm tra xem trong `s` có tồn tại một **dãy con lặp lại (repeated subsequence)** có độ dài $\ge 2$ hay không. Hai dãy con $s[i_1]s[i_2]\dots s[i_k]$ và $s[j_1]s[j_2]\dots s[j_k]$ ($k \ge 2$) được gọi là lặp lại nếu chúng giống hệt nhau về ký tự và tại mọi vị trí tương ứng $t$, chỉ số phải khác nhau ($i_t \ne j_t$).

**Đầu vào (Input):** Chuỗi ký tự `s`.  
**Đầu ra (Output):** `true` nếu tồn tại dãy con lặp lại độ dài $\ge 2$, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì dùng Quy hoạch động tìm Longest Repeating Subsequence mất $O(n^2)$, ta dùng tính chất toán học kết hợp bảng băm `std::unordered_map<char, int>`:
1. Nếu có bất kỳ ký tự nào xuất hiện **từ 3 lần trở lên** (ví dụ `"AAA"`), thì chắc chắn có dãy con độ dài 2 lặp lại (ví dụ cặp chỉ số `(0, 1)` và `(1, 2)` đều tạo `"AA"` với $0 \ne 1$ và $1 \ne 2$). Kết luận ngay `true`.
2. Loại bỏ toàn bộ ký tự chỉ xuất hiện đúng 1 lần (vì chúng không thể tham gia vào bất kỳ dãy con lặp lại nào), thu được chuỗi `filtered` mà mọi ký tự đều xuất hiện đúng 2 lần.
3. Chuỗi `s` có dãy con lặp lại độ dài $\ge 2$ khi và chỉ khi `filtered` **không phải là palindrome**:
   - Nếu `filtered` là palindrome (như `"ABBA"`), mọi cặp ký tự giống nhau đều lồng vào nhau hoàn toàn nên không thể chọn hai cặp chỉ số cùng thứ tự trái-phải mà không dùng chung vị trí.
   - Nếu `filtered` không đối xứng, tồn tại ít nhất hai ký tự `x, y` không lồng nhau (dạng `x...y...x...y` hoặc `x...x...y...y`), tạo thành dãy con lặp lại `"xy"`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Đếm tần suất):** Dùng `std::unordered_map<char, int> freq` đếm số lần xuất hiện của từng ký tự trong `s`. Nếu phát hiện ký tự có `freq[c] >= 3`, trả về `true` ngay.
2. **Bước 2 (Lọc chuỗi):** Tạo chuỗi `filtered` chỉ giữ lại những ký tự có `freq[c] >= 2` (giữ nguyên thứ tự gốc).
3. **Bước 3 (Kiểm tra đối xứng):** Dùng hai con trỏ `left` và `right` kiểm tra xem `filtered` có đối xứng hay không.
4. **Bước 4 (Trả kết quả):** Trả về `!isPalindrome(filtered)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, trong đó $n$ là độ dài chuỗi `s`. Việc đếm tần suất, lọc chuỗi và kiểm tra palindrome đều chỉ duyệt qua chuỗi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(n)$ để lưu chuỗi `filtered` và bảng tần suất kích thước tối đa bằng số ký tự phân biệt (tối đa $O(\Sigma)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có dãy con lặp lại `"XB"` | `"XYBAXB"` | `true` |
| 2 | Palindrome với tần suất mỗi ký tự bằng 2 | `"ABBA"` | `false` |
| 3 | Chuỗi rỗng, 1 ký tự, và không trùng ký tự | `""`, `"A"`, `"ABC"` | `false`, `false`, `false` |
| 4 | Phân biệt tần suất 2 và 3 trên cùng 1 ký tự | `"AA"`, `"AAA"` | `false`, `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
