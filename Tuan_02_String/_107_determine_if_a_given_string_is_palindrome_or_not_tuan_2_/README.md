# Bài 107: Determine if a given string is palindrome or not (Kiểm tra chuỗi đối xứng)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_107_determine_if_a_given_string_is_palindrome_or_not_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy xác định xem `s` có phải là một chuỗi đối xứng (palindrome) hay không.
Một chuỗi được gọi là palindrome nếu đọc từ trái sang phải và từ phải sang trái cho kết quả giống hệt nhau.
- **Đầu vào:** Chuỗi `s` (độ dài $n \ge 0$).
- **Đầu ra:** `true` nếu `s` là palindrome, ngược lại là `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Kỹ thuật hai con trỏ (Two Pointers):** Không cần tạo bản sao đảo ngược của chuỗi (tốn $O(n)$ bộ nhớ phụ). Ta đặt một con trỏ `low` ở đầu chuỗi và một con trỏ `high` ở cuối chuỗi, sau đó di chuyển đồng thời vào giữa và so sánh từng cặp ký tự đối xứng.
- **Cấu trúc dữ liệu:** Chỉ sử dụng trực tiếp chuỗi đầu vào `std::string` và hai biến chỉ số nguyên.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo hai con trỏ `low = 0` và `high = s.length() - 1`.
2. **Bước 2:** Lặp khi `low < high`:
   - Nếu `s[low] != s[high]`, chuỗi không đối xứng nên trả về `false` ngay lập tức.
   - Ngược lại, tăng `low` lên 1 và giảm `high` đi 1 để xét cặp tiếp theo.
3. **Bước 3:** Nếu vòng lặp kết thúc mà không phát hiện cặp nào khác nhau, trả về `true` (bao gồm cả trường hợp biên chuỗi rỗng hoặc độ dài 1).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi, do duyệt tối đa $\lfloor n/2 \rfloor$ cặp ký tự.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ dùng hai biến chỉ số cố định, không cấp phát bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi đối xứng độ dài lẻ | `"XYBYBYX"` | `true` |
| 2 | Chuỗi đối xứng độ dài chẵn | `"abba"` | `true` |
| 3 | Chuỗi không đối xứng | `"XYBYBY"` | `false` |
| 4 | Chuỗi rỗng (trường hợp biên) | `""` | `true` |
| 5 | Chuỗi gồm 1 ký tự | `"a"` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
