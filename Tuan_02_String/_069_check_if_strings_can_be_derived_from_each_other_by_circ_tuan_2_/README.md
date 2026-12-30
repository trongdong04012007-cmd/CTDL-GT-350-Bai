# Bài 069: Check if strings can be derived from each other by circularly rotating them (Kiểm tra hai chuỗi có thể xoay vòng thành nhau hay không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_069_check_if_strings_can_be_derived_from_each_other_by_circ_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi ký tự `s1` và `s2`. Hãy kiểm tra xem `s2` có thể thu được từ `s1` bằng cách xoay vòng (sang trái hoặc sang phải) một số lần bất kỳ hay không.

**Đầu vào (Input):** Hai chuỗi `s1` và `s2`.  
**Đầu ra (Output):** `true` nếu `s1` và `s2` là phép xoay vòng của nhau, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Điều kiện cần:** Hai chuỗi xoay vòng của nhau bắt buộc phải có **độ dài bằng nhau**. Nếu hai chuỗi đều rỗng thì kết quả là `true`.
- **Biến đổi bài toán:** Nối `s1` với chính nó tạo thành `doubled = s1 + s1`. Chuỗi `doubled` chứa tất cả các phép xoay vòng có thể của `s1` dưới dạng chuỗi con liên tiếp độ dài $n$.
- Vì vậy, `s2` là phép xoay vòng của `s1` khi và chỉ khi `s2` là chuỗi con của `doubled`.
- Để đảm bảo độ phức tạp thời gian $O(n)$ ngay cả trong trường hợp xấu nhất (nhiều ký tự lặp), sử dụng **thuật toán KMP (Knuth-Morris-Pratt)** với mảng tiền tố `lps` (`std::vector<int>`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra độ dài):** Nếu `s1.size() != s2.size()`, trả về `false`. Nếu `s1.empty()`, trả về `true`.
2. **Bước 2 (Nhân đôi chuỗi):** Tạo `doubled = s1 + s1`.
3. **Bước 3 (Tiền xử lý KMP):** Tính mảng `lps` cho `pattern = s2`, trong đó `lps[k]` là độ dài tiền tố thực sự dài nhất đồng thời là hậu tố của `s2[0..k]`.
4. **Bước 4 (Tìm kiếm KMP):** Duyệt `text = doubled` bằng hai chỉ số `i` (trên `doubled`) và `j` (trên `s2`). Nếu khớp hết `j == s2.size()`, trả về `true`. Nếu đi hết `doubled` mà không khớp, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là độ dài mỗi chuỗi. Tạo mảng `lps` tốn $O(n)$ và tìm kiếm trên chuỗi độ dài $2n$ tốn $O(2n) = O(n)$.
- **Độ phức tạp không gian:** $O(n)$ để lưu chuỗi nhân đôi `doubled` (kích thước $2n$) và mảng `lps` (kích thước $n$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi xoay hợp lệ | `"ABACD"`, `"CDABA"` | `true` |
| 2 | Cùng ký tự nhưng không phải phép xoay | `"ABACD"`, `"ACBDA"` | `false` |
| 3 | Khác độ dài, hai chuỗi rỗng, chuỗi 1 ký tự | `("ABC","ABCD")`, `("","")`, `("a","a")` | `false`, `true`, `true` |
| 4 | Chuỗi có nhiều ký tự trùng lặp | `"aaba"`, `"baaa"` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
