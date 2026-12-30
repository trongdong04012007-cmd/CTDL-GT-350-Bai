# Bài 090: Find Lexicographically minimal string rotation (Tìm phép xoay vòng chuỗi nhỏ nhất theo thứ tự từ điển)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_090_find_lexicographically_minimal_string_rotation_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $n$. Một phép xoay vòng (cyclic rotation) của `s` được tạo bằng cách lấy một hậu tố bất kỳ ở cuối chuỗi chuyển lên đầu chuỗi (tổng cộng có $n$ vị trí bắt đầu khả dĩ từ $0$ đến $n - 1$). Hãy tìm phép xoay vòng có thứ tự từ điển nhỏ nhất.
- **Đầu vào (Input):** Chuỗi ký tự `s`.
- **Đầu ra (Output):** Chuỗi là phép xoay vòng nhỏ nhất theo thứ tự từ điển của `s`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt vét cạn tất cả $n$ phép xoay vòng và so sánh từng cặp sẽ mất $O(n^2)$ thời gian. Để tối ưu về tuyến tính **$O(n)$**, ta sử dụng **thuật toán Booth (Booth's Algorithm)**:
- Nhân đôi chuỗi thành `ss = s + s` (độ dài $2n$): mọi phép xoay vòng của `s` đều là một chuỗi con liên tiếp độ dài $n$ nằm trong `ss`.
- Dùng mảng hàm thất bại `f` (`std::vector<int>` kích thước $2n$, khởi tạo `-1`), tương tự hàm tiền tố (failure function) của thuật toán KMP, kết hợp biến `k` lưu vị trí bắt đầu của phép xoay vòng nhỏ nhất ứng viên hiện tại.
- Khi duyệt `j` từ `1` đến `2n - 1`, nếu ký tự mới `ss[j]` nhỏ hơn ký tự đang khớp tại vị trí ứng viên `k`, ta cập nhật ngay `k` sang vị trí bắt đầu tốt hơn và tiếp tục tận dụng thông tin lùi `f[i]` mà không phải so sánh lại từ đầu.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu độ dài `n <= 1`, trả về ngay `s`.
2. **Bước 2:** Tạo chuỗi nhân đôi `ss = s + s`, khởi tạo mảng `f` kích thước $2n$ với giá trị `-1` và chỉ số ứng viên nhỏ nhất `k = 0`.
3. **Bước 3:** Duyệt `j` từ `1` đến `2n - 1`:
   - Đặt `sj = ss[j]` và lấy độ dài tiền tố khớp trước đó `i = f[j - k - 1]`.
   - Trong khi `i != -1` và `sj != ss[k + i + 1]`:
     - Nếu `sj < ss[k + i + 1]`, phép xoay bắt đầu tại `j - i - 1` nhỏ hơn `k`, nên cập nhật `k = j - i - 1`.
     - Lùi `i = f[i]`.
4. **Bước 4:** Sau vòng `while`:
   - Nếu `sj != ss[k + i + 1]` (lúc này `i == -1` nên `k + i + 1 == k`): nếu `sj < ss[k]`, cập nhật `k = j`; gán `f[j - k] = -1`.
   - Ngược lại (`sj == ss[k + i + 1]`): tăng độ dài khớp `f[j - k] = i + 1`.
5. **Bước 5:** Sau khi duyệt xong, trả về chuỗi con `ss.substr(k, n)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$. Mỗi lần vòng `while` thực hiện một bước lùi `i = f[i]`, giá trị `i` giảm đi ít nhất 1, trong khi `i` chỉ tăng tối đa 1 ở mỗi bước tăng `j` (tối đa $2n$ lần). Do đó tổng số lần lặp của `while` trong toàn bộ thuật toán bị chặn bởi $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ để lưu chuỗi nhân đôi `ss` và mảng `f` có kích thước $2n$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi thông thường có nhiều ký tự lặp | `"bbaaccaadd"` | `"aaccaaddbb"` |
| 2 | Trường hợp biên: chuỗi rỗng | `""` | `""` |
| 3 | Trường hợp biên: chuỗi 1 ký tự | `"z"` | `"z"` |
| 4 | Chuỗi nhỏ hơn khi xoay vào vị trí giữa | `"acab"` | `"abac"` |
| 5 | Trường hợp đặc biệt: mọi ký tự giống nhau | `"aaaa"` | `"aaaa"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
