# Bài 086: Find all substrings of a string that are permutation of a given string (Tìm tất cả chuỗi con là hoán vị của một chuỗi cho trước)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_086_find_all_substrings_of_a_string_that_are_permutation_of_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi ký tự `X` (chuỗi văn bản độ dài $n$) và `Y` (chuỗi mẫu độ dài $m$). Hãy tìm tất cả các chuỗi con liên tiếp của `X` có độ dài $m$ là một hoán vị (anagram) của `Y`.

- **Đầu vào (Input):** Chuỗi `X` và chuỗi `Y`.
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa tất cả các chuỗi con của `X` là hoán vị của `Y` theo thứ tự xuất hiện.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Hai chuỗi là hoán vị của nhau khi và chỉ khi chúng có cùng độ dài và bảng tần suất xuất hiện của từng ký tự là giống hệt nhau. Do đó, ta dùng **cửa sổ trượt kích thước cố định $m$** trượt từ đầu đến cuối chuỗi `X`. Ở mỗi bước trượt, ta chỉ cần thêm 1 ký tự mới vào bên phải và loại bỏ 1 ký tự cũ ở bên trái rồi so sánh hai bảng tần suất.
- **Cấu trúc dữ liệu:** Hai mảng tần suất `std::vector<int>` kích thước cố định `256` (`countY` và `countWin`) tương ứng với bảng mã ASCII mở rộng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `Y` rỗng (`m == 0`) hoặc `n < m`, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo hai mảng `countY(256, 0)` và `countWin(256, 0)`. Duyệt `m` ký tự đầu tiên để đếm tần suất cho `Y` và cửa sổ đầu tiên `[0 .. m-1]` của `X`.
3. **Bước 3:** Nếu `countWin == countY`, thêm `X.substr(0, m)` vào danh sách kết quả.
4. **Bước 4:** Duyệt `i` từ `m` đến `n - 1`:
   - Tăng `countWin[X[i]]` (ký tự mới đi vào cửa sổ).
   - Giảm `countWin[X[i - m]]` (ký tự cũ rời khỏi cửa sổ).
   - Nếu `countWin == countY`, thêm `X.substr(i - m + 1, m)` vào kết quả.
5. **Bước 5:** Trả về danh sách kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \cdot |\Sigma|)$ với $|\Sigma| = 256$ là hằng số, tương đương $O(n)$ tuyến tính theo độ dài chuỗi `X` (so sánh mảng 256 phần tử tốn $O(1)$).
- **Độ phức tạp không gian:** $O(|\Sigma|) = O(1)$ không gian phụ (không tính `std::vector<std::string>` chứa kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ví dụ cơ bản nhiều hoán vị | `X = "XYYZXZYZXXYZ"`, `Y = "XYZ"` | `["YZX", "XZY", "YZX", "XYZ"]` |
| 2 | Trường hợp biên: `Y` dài hơn `X` hoặc `Y` rỗng | `("ABC", "ABCD")` và `("ABC", "")` | `[]` và `[]` |
| 3 | Chuỗi có ký tự trùng lặp và cửa sổ chồng lấn | `X = "abaab"`, `Y = "aab"` | `["aba", "baa", "aab"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
